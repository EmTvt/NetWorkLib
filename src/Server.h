//
// Created by EmTVt on 2026/2/8.
//

#ifndef SERVER_H
#define SERVER_H

#include <functional>

class EventLoop;
class Acceptor;
class Channel;

class Server {
private:
    EventLoop *loop;
    Acceptor *acceptor;

    std::function<void(int)> onConnectionCallback;  // 新连接回调
    std::function<void(int)> onMessageCallback;     // 消息回调

    void handleNewConnection(int clnt_fd);

public:
    Server(EventLoop *loop);
    Server(EventLoop *loop, const char *ip, int port);
    ~Server();

    void setOnConnectionCallback(std::function<void(int)> cb);
    void setOnMessageCallback(std::function<void(int)> cb);
};

#endif //SERVER_H
