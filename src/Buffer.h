//
// Created by EmTVt on 2026/2/8.
//

#ifndef BUFFER_H
#define BUFFER_H

#include <string>
#include <vector>

class Buffer {
private:
    std::vector<char> buf;
    size_t readIndex;   // 读位置
    size_t writeIndex;  // 写位置

public:
    Buffer(size_t initialSize = 1024);
    ~Buffer();

    // 可读字节数
    size_t readableBytes() const;
    // 可写字节数
    size_t writableBytes() const;

    // 读取数据
    std::string readAll();
    std::string read(size_t len);
    char* peek();  // 返回可读数据的起始位置

    // 写入数据
    void append(const char *data, size_t len);
    void append(const std::string &str);

    // 从 fd 读取数据到 buffer
    ssize_t readFd(int fd, int *savedErrno);

    // 清空 buffer
    void clear();

private:
    // 确保有足够的写空间
    void ensureWritable(size_t len);
    // 返回写位置指针
    char* beginWrite();
};

#endif //BUFFER_H
