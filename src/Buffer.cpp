//
// Created by EmTVt on 2026/2/8.
//

#include "Buffer.h"
#include <unistd.h>
#include <sys/uio.h>
#include <string.h>

Buffer::Buffer(size_t initialSize)
    : buf(initialSize), readIndex(0), writeIndex(0) {
}

Buffer::~Buffer() {
}

size_t Buffer::readableBytes() const {
    return writeIndex - readIndex;
}

size_t Buffer::writableBytes() const {
    return buf.size() - writeIndex;
}

std::string Buffer::readAll() {
    std::string result(peek(), readableBytes());
    clear();
    return result;
}

std::string Buffer::read(size_t len) {
    size_t readLen = std::min(len, readableBytes());
    std::string result(peek(), readLen);
    readIndex += readLen;
    // 如果读完了，重置位置
    if (readIndex == writeIndex) {
        clear();
    }
    return result;
}

char* Buffer::peek() {
    return &buf[readIndex];
}

void Buffer::append(const char *data, size_t len) {
    ensureWritable(len);
    memcpy(beginWrite(), data, len);
    writeIndex += len;
}

void Buffer::append(const std::string &str) {
    append(str.data(), str.size());
}

ssize_t Buffer::readFd(int fd, int *savedErrno) {
    // 栈上额外缓冲区，用于一次性读取大量数据
    char extrabuf[65536];
    struct iovec vec[2];

    size_t writable = writableBytes();

    // 第一块：buffer 的可写区域
    vec[0].iov_base = beginWrite();
    vec[0].iov_len = writable;

    // 第二块：栈上的额外缓冲区
    vec[1].iov_base = extrabuf;
    vec[1].iov_len = sizeof(extrabuf);

    // 如果 buffer 空间足够大，就不使用 extrabuf
    int iovcnt = (writable < sizeof(extrabuf)) ? 2 : 1;

    ssize_t n = readv(fd, vec, iovcnt);
    if (n < 0) {
        *savedErrno = errno;
    } else if (static_cast<size_t>(n) <= writable) {
        // 数据全部读入 buffer
        writeIndex += n;
    } else {
        // buffer 装不下，部分数据在 extrabuf 中
        writeIndex = buf.size();
        append(extrabuf, n - writable);
    }
    return n;
}

void Buffer::clear() {
    readIndex = 0;
    writeIndex = 0;
}

void Buffer::ensureWritable(size_t len) {
    if (writableBytes() < len) {
        // 空间不够，扩容
        if (writableBytes() + readIndex < len) {
            // 即使把前面的空闲空间算上也不够，需要扩容
            buf.resize(writeIndex + len);
        } else {
            // 把数据移到开头，腾出空间
            size_t readable = readableBytes();
            memmove(&buf[0], peek(), readable);
            readIndex = 0;
            writeIndex = readable;
        }
    }
}

char* Buffer::beginWrite() {
    return &buf[writeIndex];
}
