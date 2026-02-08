#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include "./src/EventLoop.h"
#include "./src/Server.h"

#define READ_BUFFER 1024

void handleReadEvent(int sockfd) {
    char buf[READ_BUFFER];
    while (true) {
        bzero(&buf, sizeof(buf));
        ssize_t bytes_read = read(sockfd, buf, sizeof(buf));
        if (bytes_read > 0) {
            printf("message from client fd %d: %s\n", sockfd, buf);
            write(sockfd, buf, sizeof(buf));
        } else if (bytes_read == -1 && errno == EINTR) {
            printf("continue reading");
            continue;
        } else if (bytes_read == -1 && ((errno == EAGAIN) || (errno == EWOULDBLOCK))) {
            printf("finish reading once, errno: %d\n", errno);
            break;
        } else if (bytes_read == 0) {
            printf("EOF, client fd %d disconnected\n", sockfd);
            close(sockfd);
            break;
        }
    }
}

int main() {
    EventLoop *loop = new EventLoop();
    Server *server = new Server(loop);

    server->setOnConnectionCallback([](int fd) {
        printf("connection established: fd %d\n", fd);
    });

    server->setOnMessageCallback([](int fd) {
        handleReadEvent(fd);
    });

    loop->loop();

    delete server;
    delete loop;
    return 0;
}
