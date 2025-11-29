#include "client_handler.hpp"
#include <unistd.h>

EpollHandler::EpollHandler() { epfd = epoll_create1(EPOLL_CLOEXEC); }
EpollHandler::~EpollHandler() { if (epfd != -1) close(epfd); }

void EpollHandler::add(int fd, uint32_t events)
{
    epoll_event ev{ events, {.fd = fd} };
    epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev);
}

void EpollHandler::mod(int fd, uint32_t events)
{
    epoll_event ev{ events, {.fd = fd} };
    epoll_ctl(epfd, EPOLL_CTL_MOD, fd, &ev);
}

void EpollHandler::del(int fd)
{
    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr);
}

int EpollHandler::wait(epoll_event* events, int maxevents, int timeout)
{
    return epoll_wait(epfd, events, maxevents, timeout);
}