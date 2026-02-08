//
// Created by EmTVt on 2026/2/8.
//

#include "EventLoop.h"
#include "Epoll.h"
#include "Channel.h"
#include <vector>

EventLoop::EventLoop() : quit(false) {
    ep = new Epoll();
}

EventLoop::~EventLoop() {
    delete ep;
}

void EventLoop::loop() {
    while (!quit) {
        std::vector<Channel*> activeChannels = ep->poll();
        for (Channel *ch : activeChannels) {
            ch->handleEvent();
        }
    }
}

void EventLoop::stop() {
    quit = true;
}

void EventLoop::updateChannel(Channel *channel) {
    ep->updateChannel(channel);
}

void EventLoop::deleteChannel(Channel *channel) {
    ep->deleteChannel(channel);
}
