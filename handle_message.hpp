#pragma once
#include <string>

extern size_t total_clients;
extern size_t current_tcp_clients;
extern bool running;

std::string get_current_time();
std::string handle_command(const std::string& cmd);
std::string process_message(const std::string& input);