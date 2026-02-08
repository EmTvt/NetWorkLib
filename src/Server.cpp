//
// Created by EmTVt on 2026/2/8.
//

#include "Server.h"
#include "EventLoop.h"
#include "Acceptor.h"
#include "TcpConnection.h"
#include <iostream>

Server::Server(EventLoop *loop) : Server(loop, "127.0.0.1", 8888) {
}

Server::Server(EventLoop *loop, const char *ip, int port) : loop(loop) {
    acceptor = new Acceptor(loop, ip, port);
    acceptor->setNewConnectionCallback([this](int clnt_fd) {
        handleNewConnection(clnt_fd);
    });
}

Server::~Server() {
    // 释放所有连接
    for (auto &pair : connections) {
        delete pair.second;
    }
    connections.clear();
    delete acceptor;
}

void Server::handleNewConnection(int clnt_fd) {
    TcpConnection *conn = new TcpConnection(loop, clnt_fd);
    connections[clnt_fd] = conn;  // 保存连接，防止内存泄漏

    // 设置连接的回调
    conn->setOnMessageCallback([this](int fd) {
        TcpConnection *c = connections[fd];
        if (onMessageCallback) {
            onMessageCallback(c);
        }
    });

    conn->setOnCloseCallback([this](int fd) {
        handleClose(fd);
    });

    // 通知用户有新连接
    if (onConnectionCallback) {
        onConnectionCallback(conn);
    }
}

void Server::handleClose(int fd) {
    auto it = connections.find(fd);
    if (it != connections.end()) {
        delete it->second;      // 释放 TcpConnection
        connections.erase(it);  // 从 map 中移除
        std::cout << "Closing connection " << fd << std::endl;
    }
}

void Server::setOnConnectionCallback(std::function<void(TcpConnection*)> cb) {
    onConnectionCallback = std::move(cb);
}

void Server::setOnMessageCallback(std::function<void(TcpConnection*)> cb) {
    onMessageCallback = std::move(cb);
}
