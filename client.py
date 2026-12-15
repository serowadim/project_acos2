"""Файл 5 gor
"""
import sys
import time

from channel import DEFAULT_FILE, EMPTY, EXIT, PING, PONG, POLL_S, Channel


def main() -> None:
    path = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_FILE
    rounds = int(sys.argv[2]) if len(sys.argv) > 2 else 5

    ch = Channel(path)
    state, done = "SEND_PING", 0
    print(f"[client] started, file={path}")

    while state != "DONE":
        ch.lock()
        try:
            msg = ch.read()
            if state == "SEND_PING":
                if msg == EMPTY:  # писать только в свободный канал
                    ch.write(PING)
                    print("[client] sent PING")
                    state = "WAIT_PONG"
            elif state == "WAIT_PONG":
                if msg == PONG:
                    print("[client] got PONG")
                    ch.write(EMPTY)  # освободить канал
                    done += 1
                    state = "SEND_EXIT" if done >= rounds else "SEND_PING"
            elif state == "SEND_EXIT":
                if msg == EMPTY:
                    ch.write(EXIT)
                    state = "DONE"
        finally:
            ch.unlock()
        time.sleep(POLL_S)

    ch.close()
    print("[client] finished")


if __name__ == "__main__":
    main()
