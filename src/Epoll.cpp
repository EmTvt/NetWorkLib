//
// Created by EmTVt on 2026/2/7.
//

#include "Epoll.h"
#include "Channel.h"

#include <cstring>
#include <unistd.h>
#include <fcntl.h>
#include <sys/epoll.h>

#include "../Util/errorCache.h"

Epoll::Epoll() : epoll_fd(-1) {
    int epoll_fd = epoll_create1(0);
    errif(epoll_fd == -1, "epoll_create1 Failed");
    this->epoll_fd = epoll_fd;
    events = new epoll_event[MAX_EVENTS];
}

Epoll::~Epoll() {
    if (this->epoll_fd != -1) {
        close(this->epoll_fd);
    }
    delete[] this->events;
}

void setnonblocking(int fd) {
    fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
}

// 往红黑树中添加文件描述符(添加事件)
void Epoll::addFd(int fd, int event, bool non_block) {
    epoll_event ev;
    memset(&ev, 0, sizeof(ev));
    ev.data.fd = fd;
    ev.events = event;
    if (non_block) {
        setnonblocking(fd);
    }
    epoll_ctl(this->epoll_fd, EPOLL_CTL_ADD, fd, &ev);
}

// 更新 Channel（添加或修改）
void Epoll::updateChannel(Channel *channel) {
    epoll_event ev;
    memset(&ev, 0, sizeof(ev));
    ev.data.ptr = channel;
    ev.events = channel->getEvents();

    if (channel->isInEpoll()) {
        errif(epoll_ctl(epoll_fd, EPOLL_CTL_MOD, channel->getFd(), &ev) == -1,
              "epoll_ctl mod error");
    } else {
        setnonblocking(channel->getFd());
        errif(epoll_ctl(epoll_fd, EPOLL_CTL_ADD, channel->getFd(), &ev) == -1,
              "epoll_ctl add error");
        channel->setInEpoll(true);
    }
}

// 从 epoll 中删除 Channel
void Epoll::deleteChannel(Channel *channel) {
    if (channel->isInEpoll()) {
        errif(epoll_ctl(epoll_fd, EPOLL_CTL_DEL, channel->getFd(), nullptr) == -1,
              "epoll_ctl del error");
        channel->setInEpoll(false);
    }
}

// 返回活跃的 Channel 列表
std::vector<Channel*> Epoll::poll(int timeout) {
    std::vector<Channel*> activeChannels;
    int nfds = epoll_wait(epoll_fd, events, MAX_EVENTS, timeout);
    errif(nfds == -1, "epoll wait error");
    for (int i = 0; i < nfds; ++i) {
        Channel *ch = static_cast<Channel*>(events[i].data.ptr);
        ch->setRevents(events[i].events);
        activeChannels.push_back(ch);
    }
    return activeChannels;
}
