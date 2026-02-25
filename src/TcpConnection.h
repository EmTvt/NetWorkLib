//
// Created by EmTVt on 2026/2/8.
//

#ifndef TCPCONNECTION_H
#define TCPCONNECTION_H

#include <functional>
#include <string>

class EventLoop;
class Socket;
class Channel;
class Buffer;

class TcpConnection {
private:
    EventLoop *loop;
    Socket *sock;
    Channel *channel;
    Buffer *readBuffer;   // 读缓冲区
    Buffer *writeBuffer;  // 写缓冲区

    std::function<void(TcpConnection*)> onMessageCallback;
    std::function<void(TcpConnection*)> onCloseCallback;

    void handleRead();
    void handleWrite();
    void handleClose();

public:
    TcpConnection(EventLoop *loop, int fd);
    ~TcpConnection();

    int getFd() const;

    // 读取缓冲区数据
    std::string readAll();
    std::string read(size_t len);

    // 发送数据
    void send(const std::string &msg);
    void send(const char *data, size_t len);

    void setOnMessageCallback(std::function<void(TcpConnection*)> cb);
    void setOnCloseCallback(std::function<void(TcpConnection*)> cb);
};

#endif //TCPCONNECTION_H
