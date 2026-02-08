//
// Created by EmTVt on 2026/2/7.
//

#include "Socket.h"

#include <unistd.h>
#include "../Util/errorCache.h"
#include <sys/socket.h>

Socket::Socket() : fd(-1) {
    this->fd = socket(AF_INET, SOCK_STREAM, 0);
    errif(this->fd == -1, "Failed to create socket");
}

Socket::Socket(int fd_) {
    this->fd = fd_;
    errif(this->fd == -1, "Failed to create socket");
}

Socket::~Socket() {
    if (this->fd != -1) {
        close(this->fd);
    }
}

void Socket::bind(InetAddress *addr) {
    errif(::bind(this->fd, (sockaddr*)&addr->addr, addr->addr_len) == -1, "socket bind error");

}

 void Socket::listen() {
    errif(::listen(this->fd, SOMAXCONN) == -1, "socket listen error");
}

int Socket::getFd() {
    return this->fd;
}

// 创建通信套接字, 并返回文件描述符
int Socket::accept(InetAddress *addr) {
    int clnt_sockfd = ::accept(fd, (sockaddr*)&addr->addr, &addr->addr_len);
    errif(clnt_sockfd == -1, "socket accept error");
    return clnt_sockfd;
}
