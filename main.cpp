#include <stdio.h>
#include "./src/EventLoop.h"
#include "./src/Server.h"
#include "./src/TcpConnection.h"

int main() {
    EventLoop *loop = new EventLoop();
    Server *server = new Server(loop);

    server->setOnConnectionCallback([](TcpConnection *conn) {
        printf("new connection: fd %d\n", conn->getFd());
    });

    server->setOnMessageCallback([](TcpConnection *conn) {
        // 从缓冲区读取数据
        std::string msg = conn->readAll();
        printf("message from fd %d: %s\n", conn->getFd(), msg.c_str());
        // echo 回去
        conn->send(msg);
    });

    loop->loop();

    delete server;
    delete loop;
    return 0;
}
