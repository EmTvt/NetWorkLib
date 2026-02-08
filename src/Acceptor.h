//
// Created by EmTVt on 2026/2/8.
//

#ifndef ACCEPTOR_H
#define ACCEPTOR_H

#include <functional>

class EventLoop;
class Socket;
class InetAddress;
class Channel;

class Acceptor {
private:
    EventLoop *loop;
    Socket *sock;
    Channel *channel;
    std::function<void(int)> newConnectionCallback;

    void handleAccept();

public:
    Acceptor(EventLoop *loop, const char *ip, int port);
    ~Acceptor();

    void setNewConnectionCallback(std::function<void(int)> cb);
};

#endif //ACCEPTOR_H
