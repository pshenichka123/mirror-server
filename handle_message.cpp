#include "handle_message.hpp"
#include <chrono>
#include <sstream>
#include <iomanip>

std::string get_current_time()
{
    auto now = std::chrono::system_clock::now();
    auto t = std::chrono::system_clock::to_time_t(now);
    std::ostringstream oss;
    oss << std::put_time(std::localtime(&t), "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string handle_command(const std::string& cmd)
{
    if (cmd == "time")     return get_current_time();
    if (cmd == "stats")    return "Всего подключалось: " + std::to_string(total_clients)
        + ", сейчас активно (TCP): " + std::to_string(current_tcp_clients);
    if (cmd == "shutdown") { running = false; return "Сервер выключается..."; }
    return "Неизвестная команда";
}

std::string process_message(const std::string& input)
{
    if (input.empty()) return "";

    std::string word, result;
    std::istringstream iss(input);

    bool first = true;
    while (iss >> word) {
        if (!first) result += '\n';
        if (!word.empty() && word[0] == '/') {
            result += handle_command(word.substr(1));
        }
        else {
            result += word;
        }
        first = false;
    }
    if (!result.empty()) result += "\r\n";
    return result;
}