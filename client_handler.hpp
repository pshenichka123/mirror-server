#pragma once
#include <sys/epoll.h>

class EpollHandler
{
    int epfd;
public:
    explicit EpollHandler();
    ~EpollHandler();

    void add(int fd, uint32_t events = EPOLLIN | EPOLLET);
    void mod(int fd, uint32_t events);
    void del(int fd);

    int wait(epoll_event* events, int maxevents, int timeout = -1);
};