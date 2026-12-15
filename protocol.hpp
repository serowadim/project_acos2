
#pragma once

#include <string>

namespace proto {

inline const char* DEFAULT_FILE = "channel.txt";

inline const std::string EMPTY = "";   
inline const std::string REQ = "REQ "; 
inline const std::string RES = "RES "; 

inline const std::string PING = "PING";
inline const std::string EXIT = "EXIT";
inline const std::string PONG = "PONG";
inline const std::string ERR = "ERROR";

constexpr int POLL_US = 100 * 1000;

enum class State { WAIT_REQUEST, SEND_PONG, SEND_ERROR, STOP };

}  // namespace proto
