#pragma once
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

int create_tcp_socket(int port);
int create_udp_socket(int port);
void set_nonblocking(int fd);
void set_reuseaddr(int fd);