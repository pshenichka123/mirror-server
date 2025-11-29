#include "setup_socket.hpp"
#include "client_handler.hpp"
#include "handle_message.hpp"
#include <vector>
#include <cstdio>

const int PORT = 23232;
const int MAX_EVENTS = 1000;
const int BUF_SIZE = 4096;

size_t total_clients = 0;
size_t current_tcp_clients = 0;
bool running = true;

int main()
{
    EpollHandler epoll;
    int tcp_listen = create_tcp_socket(PORT);
    int udp_fd = create_udp_socket(PORT);

    epoll.add(tcp_listen);
    epoll.add(udp_fd);

    printf("Сервер запущен на порту %d\n", PORT);

    std::vector<epoll_event> events(MAX_EVENTS);
    char buffer[BUF_SIZE];

    while (running) {
        int n = epoll.wait(events.data(), events.size());

        for (int i = 0; i < n; ++i) {
            int fd = events[i].data.fd;

            if (fd == tcp_listen) {
                int client = accept4(tcp_listen, nullptr, nullptr, SOCK_NONBLOCK | SOCK_CLOEXEC);
                if (client == -1)
                {
                    perror("accept:");
                    continue;
                }
                ++total_clients;
                ++current_tcp_clients;
                epoll.add(client);
                printf("TCP клиент подключился (fd=%d)\n", client);
                continue;
            }

            if (fd == udp_fd) {
                sockaddr_in client_addr{};
                socklen_t len = sizeof(client_addr);
                ssize_t count = recvfrom(udp_fd, buffer, sizeof(buffer) - 1, 0, (sockaddr*)&client_addr, &len);
                if (count < 0)
                {
                    perror("recvfrom:");
                    continue;
                }
                ++total_clients;
                std::string resp = process_message(buffer);
                sendto(udp_fd, resp.c_str(), resp.size(), 0, (sockaddr*)&client_addr, len);
                continue;
            }



            std::string message;

            ssize_t count = read(fd, buffer, sizeof(buffer));
            if (count <= 0) {
                epoll.del(fd);
                close(fd);
                --current_tcp_clients;
                printf("TCP клиент отключился (fd=%d)\n", fd);
                break;
            }
            message.append(buffer, count);

            if (!message.empty()) {
                std::string resp = process_message(message);
                ssize_t written = write(fd, resp.data(), resp.size());
                if (written < 0)
                    perror("write:");

            }
        }
    }


    printf("Сервер остановлен\n");
    return 0;
}