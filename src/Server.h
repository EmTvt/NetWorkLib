//
// Created by EmTVt on 2026/2/8.
//

#ifndef SERVER_H
#define SERVER_H

#include <functional>
#include <map>

class EventLoop;
class Acceptor;
class TcpConnection;

class Server {
private:
    EventLoop *loop;
    Acceptor *acceptor;
    std::map<int, TcpConnection*> connections;  // 管理所有连接

    std::function<void(TcpConnection*)> onConnectionCallback;  // 新连接回调
    std::function<void(TcpConnection*)> onMessageCallback;     // 消息回调

    void handleNewConnection(int clnt_fd);
    void handleClose(int fd);

public:
    Server(EventLoop *loop);
    Server(EventLoop *loop, const char *ip, int port);
    ~Server();

    void setOnConnectionCallback(std::function<void(TcpConnection*)> cb);
    void setOnMessageCallback(std::function<void(TcpConnection*)> cb);
};

#endif //SERVER_H
