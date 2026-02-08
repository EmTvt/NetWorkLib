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
        printf("message from fd %d\n", conn->getFd());
    });

    loop->loop();

    delete server;
    delete loop;
    return 0;
}
