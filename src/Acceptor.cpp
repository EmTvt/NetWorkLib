//
// Created by EmTVt on 2026/2/8.
//

#include "Acceptor.h"
#include "EventLoop.h"
#include "Socket.h"
#include "InetAddress.h"
#include "Channel.h"
#include <stdio.h>

Acceptor::Acceptor(EventLoop *loop, const char *ip, int port) : loop(loop) {
    sock = new Socket();
    InetAddress *addr = new InetAddress(ip, port);
    sock->bind(addr);
    sock->listen();
    delete addr;

    channel = new Channel(loop, sock->getFd());
    channel->setReadCallback([this]() {
        handleAccept();
    });
    channel->enableReading();
}

Acceptor::~Acceptor() {
    delete channel;
    delete sock;
}

void Acceptor::handleAccept() {
    InetAddress *clnt_addr = new InetAddress();
    int clnt_fd = sock->accept(clnt_addr);
    printf("new client fd %d! IP: %s Port: %d\n",
           clnt_fd,
           inet_ntoa(clnt_addr->addr.sin_addr),
           ntohs(clnt_addr->addr.sin_port));
    delete clnt_addr;

    if (newConnectionCallback) {
        newConnectionCallback(clnt_fd);
    }
}

void Acceptor::setNewConnectionCallback(std::function<void(int)> cb) {
    newConnectionCallback = std::move(cb);
}
