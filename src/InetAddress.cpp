//
// Created by EmTVt on 2026/2/7.
//

#include "InetAddress.h"

#include <string>

InetAddress::InetAddress() : addr_len(sizeof(this->addr)) {
    memset(&addr, 0, sizeof(addr));
}
InetAddress::InetAddress(const char *ip, int port) : addr_len(sizeof(this->addr)){
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);
    addr_len = sizeof(this->addr);
}
InetAddress::~InetAddress() {}
