//
// Created by EmTVt on 2026/2/7.
//

#ifndef SOCKET_H
#define SOCKET_H
#include "./InetAddress.h"


class Socket
{
private:
    int fd;
public:
    Socket();
    Socket(int);
    ~Socket();
    void listen();
    int accept(InetAddress *);
    void bind(InetAddress*);
    int getFd();
};



#endif //SOCKET_H
