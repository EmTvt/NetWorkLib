//
// Created by EmTVt on 2026/2/8.
//

#include "TcpConnection.h"
#include "EventLoop.h"
#include "Socket.h"
#include "Channel.h"
#include "Buffer.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

TcpConnection::TcpConnection(EventLoop *loop, int fd) : loop(loop) {
    sock = new Socket(fd);
    channel = new Channel(loop, fd);
    readBuffer = new Buffer();
    writeBuffer = new Buffer();

    channel->setReadCallback([this]() {
        handleRead();
    });
    channel->setWriteCallback([this]() {
        handleWrite();
    });
    channel->enableReading();
}

TcpConnection::~TcpConnection() {
    delete channel;
    delete sock;
    delete readBuffer;
    delete writeBuffer;
}

int TcpConnection::getFd() const {
    return sock->getFd();
}

std::string TcpConnection::readAll() {
    return readBuffer->readAll();
}

std::string TcpConnection::read(size_t len) {
    return readBuffer->read(len);
}

void TcpConnection::send(const std::string &msg) {
    send(msg.data(), msg.size());
}

void TcpConnection::send(const char *data, size_t len) {
    // 如果写缓冲区有数据，直接追加到缓冲区
    if (writeBuffer->readableBytes() > 0) {
        writeBuffer->append(data, len);
        return;
    }

    // 尝试直接写入
    ssize_t n = write(sock->getFd(), data, len);
    if (n < 0) {
        if (errno == EAGAIN || errno == EWOULDBLOCK) {
            // 写缓冲区满，放入 writeBuffer，等待可写事件
            n = 0;
        } else {
            perror("TcpConnection::send");
            return;
        }
    }

    // 如果没有写完，剩余数据放入缓冲区
    if (static_cast<size_t>(n) < len) {
        writeBuffer->append(data + n, len - n);
        channel->enableWriting();  // 关注可写事件
    }
}

void TcpConnection::handleRead() {
    int savedErrno = 0;
    ssize_t n = readBuffer->readFd(sock->getFd(), &savedErrno);

    if (n > 0) {
        // 有数据可读，调用回调
        if (onMessageCallback) {
            onMessageCallback(this);
        }
    } else if (n == 0) {
        // 客户端断开连接
        printf("client fd %d disconnected\n", sock->getFd());
        handleClose();
    } else {
        // 读取错误
        if (savedErrno != EAGAIN && savedErrno != EWOULDBLOCK) {
            printf("TcpConnection::handleRead error, errno: %d\n", savedErrno);
            handleClose();
        }
    }
}

void TcpConnection::handleWrite() {
    if (writeBuffer->readableBytes() > 0) {
        ssize_t n = write(sock->getFd(), writeBuffer->peek(), writeBuffer->readableBytes());
        if (n > 0) {
            writeBuffer->read(n);  // 移动读指针
            if (writeBuffer->readableBytes() == 0) {
                // 写完了，取消关注可写事件
                channel->disableWriting();
            }
        }
    }
}

void TcpConnection::handleClose() {
    if (onCloseCallback) {
        onCloseCallback(this);
    }
}

void TcpConnection::setOnMessageCallback(std::function<void(TcpConnection*)> cb) {
    onMessageCallback = std::move(cb);
}

void TcpConnection::setOnCloseCallback(std::function<void(TcpConnection*)> cb) {
    onCloseCallback = std::move(cb);
}
