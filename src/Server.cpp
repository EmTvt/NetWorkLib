//
// Created by EmTVt on 2026/2/8.
//

#include "Server.h"
#include "EventLoop.h"
#include "Acceptor.h"
#include "Channel.h"
#include <stdio.h>

Server::Server(EventLoop *loop) : Server(loop, "127.0.0.1", 8888) {
}

Server::Server(EventLoop *loop, const char *ip, int port) : loop(loop) {
    acceptor = new Acceptor(loop, ip, port);
    acceptor->setNewConnectionCallback([this](int clnt_fd) {
        handleNewConnection(clnt_fd);
    });
}

Server::~Server() {
    delete acceptor;
}

void Server::handleNewConnection(int clnt_fd) {
    // 在连接完成之后, 如果有需要执行的操作, 可以通过main.cpp来设置回调
    if (onConnectionCallback) {
        onConnectionCallback(clnt_fd);
    }

    Channel *clntChannel = new Channel(loop, clnt_fd);
    std::function<void(int)> cb = onMessageCallback;
    clntChannel->setReadCallback([cb, clnt_fd]() {
        if (cb) {
            cb(clnt_fd);
        }
    });
    clntChannel->enableReading();
    // 注意：clntChannel 这里存在内存泄漏
    // 后续可以用 TcpConnection 类来管理
}

void Server::setOnConnectionCallback(std::function<void(int)> cb) {
    onConnectionCallback = std::move(cb);
}

void Server::setOnMessageCallback(std::function<void(int)> cb) {
    onMessageCallback = std::move(cb);
}
