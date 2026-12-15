// Файл 3: сервер
#include <unistd.h>

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>

#include "channel.hpp"
#include "protocol.hpp"

static std::string upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return s;
}

int main(int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : proto::DEFAULT_FILE;
    Channel ch(path);
    proto::State state = proto::State::WAIT_REQUEST;
    std::cout << "[server] started, file=" << path << std::endl;

    while (state != proto::State::STOP) {
        ch.lock();
        std::string msg = ch.read();

        switch (state) {
            case proto::State::WAIT_REQUEST:
                // реагируем только на запросы клиента (начинаются с "REQ ")
                if (msg.rfind(proto::REQ, 0) == 0) {
                    std::string cmd = upper(msg.substr(proto::REQ.size()));
                    std::cout << "[server] got: " << cmd << std::endl;
                    if (cmd == proto::PING) {
                        state = proto::State::SEND_PONG;
                    } else if (cmd == proto::EXIT) {
                        ch.write(proto::EMPTY);
                        state = proto::State::STOP;
                    } else {
                        state = proto::State::SEND_ERROR;
                    }
                }
                break;
            case proto::State::SEND_PONG:
                ch.write(proto::RES + proto::PONG);
                std::cout << "[server] sent PONG" << std::endl;
                state = proto::State::WAIT_REQUEST;
                break;
            case proto::State::SEND_ERROR:
                ch.write(proto::RES + proto::ERR);
                std::cout << "[server] sent ERROR" << std::endl;
                state = proto::State::WAIT_REQUEST;
                break;
            default:
                break;
        }
        ch.unlock();
        usleep(proto::POLL_US);
    }

    std::cout << "[server] stopped" << std::endl;
    return 0;
}
