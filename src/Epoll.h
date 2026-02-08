//
// Created by EmTVt on 2026/2/7.
//

#ifndef EPOLL_H
#define EPOLL_H

#include <vector>
#include <sys/epoll.h>

#define MAX_EVENTS 1024

class Channel;

class Epoll {
private:
    int epoll_fd;
    epoll_event *events;
public:
    Epoll();
    ~Epoll();
    void addFd(int, int, bool);
    void updateChannel(Channel *channel);
    void deleteChannel(Channel *channel);
    std::vector<Channel*> poll(int timeout = -1);
};

#endif //EPOLL_H
