// Файл 2 vadim
#include <unistd.h>

#include <iostream>

#include "channel.hpp"
#include "protocol.hpp"

int main(int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : proto::DEFAULT_FILE;
    Channel ch(path);

    proto::State state = proto::State::WAIT_PING;
    std::cout << "[server] started, file=" << path << std::endl;

    while (state != proto::State::STOP) {
        ch.lock();
        std::string msg = ch.read();

        switch (state) {
            case proto::State::WAIT_PING:
                if (msg == proto::PING) {
                    std::cout << "[server] got PING" << std::endl;
                    state = proto::State::SEND_PONG;
                } else if (msg == proto::EXIT) {
                    ch.write(proto::EMPTY);
                    state = proto::State::STOP;
                }
                break;
            case proto::State::SEND_PONG:
                ch.write(proto::PONG);
                std::cout << "[server] sent PONG" << std::endl;
                state = proto::State::WAIT_PING;
                break;
            default:
                break;
        }
        ch.unlock();
        if (state != proto::State::SEND_PONG) usleep(proto::POLL_US);
    }

    std::cout << "[server] stopped" << std::endl;
    return 0;
}
