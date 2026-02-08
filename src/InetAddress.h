//
// Created by EmTVt on 2026/2/7.
//

#ifndef INETADDRESS_H
#define INETADDRESS_H
#include <arpa/inet.h>


class InetAddress
{
public:
    struct sockaddr_in addr;
    socklen_t addr_len;
    InetAddress();
    InetAddress(const char *ip, int port);
    ~InetAddress();
};



#endif //INETADDRESS_H
