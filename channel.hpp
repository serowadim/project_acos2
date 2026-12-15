// Файл 4 alena
#pragma once

#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>

#include <cstdio>
#include <stdexcept>
#include <string>

class Channel {
public:
    explicit Channel(const char* path) {
        fd_ = open(path, O_RDWR | O_CREAT, 0666);  // файловый дескриптор
        if (fd_ < 0) {
            perror("open");
            throw std::runtime_error("cannot open channel file");
        }
    }
    ~Channel() { if (fd_ >= 0) close(fd_); }
    Channel(const Channel&) = delete;
    Channel& operator=(const Channel&) = delete;

    // Эксклюзивная блокировка: пока держим, второй процесс ждёт
    void lock() { flock(fd_, LOCK_EX); }
    void unlock() { flock(fd_, LOCK_UN); }

    // Читать и писать можно только под блокировкой
    std::string read() {
        char buf[64] = {0};
        ssize_t n = pread(fd_, buf, sizeof(buf) - 1, 0);
        return n > 0 ? std::string(buf, n) : std::string();
    }
    void write(const std::string& msg) {
        if (ftruncate(fd_, 0) != 0) perror("ftruncate");
        if (pwrite(fd_, msg.c_str(), msg.size(), 0) < 0) perror("pwrite");
    }

private:
    int fd_ = -1;
};
