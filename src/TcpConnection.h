//
// Created by EmTVt on 2026/2/8.
//

#ifndef TCPCONNECTION_H
#define TCPCONNECTION_H

#include <functional>

class EventLoop;
class Socket;
class Channel;

class TcpConnection {
private:
    EventLoop *loop;
    Socket *sock;
    Channel *channel;

    std::function<void(int)> onMessageCallback;
    std::function<void(int)> onCloseCallback;

    void handleRead();
    void handleClose();

public:
    TcpConnection(EventLoop *loop, int fd);
    ~TcpConnection();

    int getFd() const;

    void setOnMessageCallback(std::function<void(int)> cb);
    void setOnCloseCallback(std::function<void(int)> cb);
};

#endif //TCPCONNECTION_H
