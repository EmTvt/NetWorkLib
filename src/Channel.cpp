//
// Created by EmTVt on 2026/2/8.
//

#include "Channel.h"
#include "EventLoop.h"

Channel::Channel(EventLoop *loop, int fd)
    : fd(fd), loop(loop), events(0), revents(0), inEpoll(false) {
}

Channel::~Channel() {
}

void Channel::enableReading() {
    events |= EPOLLIN | EPOLLET;
    loop->updateChannel(this);
}

void Channel::enableWriting() {
    events |= EPOLLOUT | EPOLLET;
    loop->updateChannel(this);
}

void Channel::disableWriting() {
    events &= ~EPOLLOUT;
    loop->updateChannel(this);
}

void Channel::disableAll() {
    events = 0;
    loop->updateChannel(this);
}

int Channel::getFd() const {
    return fd;
}

uint32_t Channel::getEvents() const {
    return events;
}

uint32_t Channel::getRevents() const {
    return revents;
}

bool Channel::isInEpoll() const {
    return inEpoll;
}

void Channel::setInEpoll(bool in) {
    inEpoll = in;
}

void Channel::setRevents(uint32_t ev) {
    revents = ev;
}

void Channel::setReadCallback(std::function<void()> cb) {
    readCallback = std::move(cb);
}

void Channel::setWriteCallback(std::function<void()> cb) {
    writeCallback = std::move(cb);
}

void Channel::handleEvent() {
    if (revents & EPOLLIN) {
        if (readCallback) {
            readCallback();
        }
    }
    if (revents & EPOLLOUT) {
        if (writeCallback) {
            writeCallback();
        }
    }
}
