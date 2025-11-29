#include "setup_socket.hpp"
#include <fcntl.h>

void set_nonblocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void set_reuseaddr(int fd)
{
    int opt = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
}

int create_tcp_socket(int port)
{
    int fd = socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    set_reuseaddr(fd);

    sockaddr_in addr{ AF_INET, htons(port), {INADDR_ANY} };
    bind(fd, (sockaddr*)&addr, sizeof(addr));
    listen(fd, SOMAXCONN);
    return fd;
}

int create_udp_socket(int port)
{
    int fd = socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    set_reuseaddr(fd);

    sockaddr_in addr{ AF_INET, htons(port), {INADDR_ANY} };
    bind(fd, (sockaddr*)&addr, sizeof(addr));
    return fd;
}