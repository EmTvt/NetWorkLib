//
// Created by EmTVt on 2026/2/8.
//

#ifndef EVENTLOOP_H
#define EVENTLOOP_H

#include <functional>

class Epoll;
class Channel;

// 对Epoll进行封装, 可以实现服务的开启和关闭.
class EventLoop {
private:
    Epoll *ep;
    bool quit;

public:
    EventLoop();
    ~EventLoop();

    void loop();                          // 启动事件循环
    void stop();                          // 停止事件循环

    void updateChannel(Channel *channel); // 更新 Channel
    void deleteChannel(Channel *channel); // 删除 Channel
};

#endif //EVENTLOOP_H
