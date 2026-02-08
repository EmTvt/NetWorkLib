//
// Created by EmTVt on 2026/2/8.
//

#ifndef CHANNEL_H
#define CHANNEL_H

#include <functional>
#include <sys/epoll.h>

class EventLoop;

class Channel {
private:
    int fd;
    EventLoop *loop;
    uint32_t events;      // 关注的事件
    uint32_t revents;     // 实际发生的事件
    bool inEpoll;

    std::function<void()> readCallback;
    std::function<void()> writeCallback;

public:
    Channel(EventLoop *loop, int fd);
    ~Channel();

    void enableReading();
    void enableWriting();
    void disableWriting();
    void disableAll();

    int getFd() const;
    uint32_t getEvents() const;
    uint32_t getRevents() const;
    bool isInEpoll() const;

    void setInEpoll(bool in);
    void setRevents(uint32_t ev);

    void setReadCallback(std::function<void()> cb);
    void setWriteCallback(std::function<void()> cb);

    void handleEvent();
};

#endif //CHANNEL_H
