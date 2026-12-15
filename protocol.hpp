// Файл 1 glebon
#pragma once

#include <string>

namespace proto {

// Общий файл-канал (по умолчанию)
inline const char* DEFAULT_FILE = "channel.txt";

// Содержимое файла = текущее сообщение
inline const std::string EMPTY = "";     // канал свободен
inline const std::string PING = "PING";  // запрос клиента
inline const std::string PONG = "PONG";  // ответ сервера
inline const std::string EXIT = "EXIT";  // клиент просит завершить сервер

// Пауза между опросами файла, мкс
constexpr int POLL_US = 100 * 1000;

// Состояния сервера (диаграмма)
enum class State { WAIT_PING, SEND_PONG, STOP };

} // namespace proto
