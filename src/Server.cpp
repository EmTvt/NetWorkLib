//
// Created by EmTVt on 2026/2/8.
//

#include "Server.h"
#include "EventLoop.h"
#include "Socket.h"
#include "InetAddress.h"
#include "Channel.h"
#include <stdio.h>

Server::Server(EventLoop *loop) : Server(loop, "127.0.0.1", 8888) {
}

Server::Server(EventLoop *loop, const char *ip, int port) : loop(loop) {
    serv_sock = new Socket();
    InetAddress *serv_addr = new InetAddress(ip, port);
    serv_sock->bind(serv_addr);
    serv_sock->listen();
    delete serv_addr;

    servChannel = new Channel(loop, serv_sock->getFd());
    servChannel->setReadCallback([this]() {
        handleNewConnection();
    });
    servChannel->enableReading();
}

Server::~Server() {
    delete servChannel;
    delete serv_sock;
}

void Server::handleNewConnection() {
    InetAddress *clnt_addr = new InetAddress();
    Socket *clnt_sock = new Socket(serv_sock->accept(clnt_addr));
    printf("new client fd %d! IP: %s Port: %d\n",
           clnt_sock->getFd(),
           inet_ntoa(clnt_addr->addr.sin_addr),
           ntohs(clnt_addr->addr.sin_port));

    // 在连接完成之后, 如果有需要执行的操作, 可以通过main.cpp来设置回调.
    if (onConnectionCallback) {
        onConnectionCallback(clnt_sock->getFd());
    }

    Channel *clntChannel = new Channel(loop, clnt_sock->getFd());
    std::function<void(int)> cb = onMessageCallback;
    int fd = clnt_sock->getFd();
    clntChannel->setReadCallback([cb, fd]() {
        if (cb) {
            cb(fd);
        }
    });
    clntChannel->enableReading();

    delete clnt_addr;
    // 注意：clnt_sock 和 clntChannel 这里存在内存泄漏
    // 后续可以用 TcpConnection 类来管理
}

void Server::setOnConnectionCallback(std::function<void(int)> cb) {
    onConnectionCallback = std::move(cb);
}

void Server::setOnMessageCallback(std::function<void(int)> cb) {
    onMessageCallback = std::move(cb);
}
