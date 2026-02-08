//
// Created by EmTVt on 2026/2/8.
//

#include "TcpConnection.h"
#include "EventLoop.h"
#include "Socket.h"
#include "Channel.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define READ_BUFFER 1024

TcpConnection::TcpConnection(EventLoop *loop, int fd) : loop(loop) {
    sock = new Socket(fd);
    channel = new Channel(loop, fd);
    channel->setReadCallback([this]() {
        handleRead();
    });
    channel->enableReading();
}

TcpConnection::~TcpConnection() {
    delete channel;
    delete sock;
}

int TcpConnection::getFd() const {
    return sock->getFd();
}

void TcpConnection::handleRead() {
    char buf[READ_BUFFER];
    while (true) {
        bzero(&buf, sizeof(buf));
        ssize_t bytes_read = read(sock->getFd(), buf, sizeof(buf));
        if (bytes_read > 0) {
            if (onMessageCallback) {
                onMessageCallback(sock->getFd());
            }
            // echo 回去
            write(sock->getFd(), buf, bytes_read);
        } else if (bytes_read == -1 && errno == EINTR) {
            // 被信号中断，继续读取
            continue;
        } else if (bytes_read == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
            // 非阻塞 IO，数据读取完毕
            break;
        } else if (bytes_read == 0) {
            // 客户端断开连接, 调用handleClose释放对应的TcpConnection内存空间.
            printf("client fd %d disconnected\n", sock->getFd());
            handleClose();
            break;
        }
    }
}

void TcpConnection::handleClose() {
    if (onCloseCallback) {
        onCloseCallback(sock->getFd());
    }
}

void TcpConnection::setOnMessageCallback(std::function<void(int)> cb) {
    onMessageCallback = std::move(cb);
}

void TcpConnection::setOnCloseCallback(std::function<void(int)> cb) {
    onCloseCallback = std::move(cb);
}
