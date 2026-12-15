#!/usr/bin/env python3
import sys
import time

from channel import DEFAULT_FILE, EMPTY, EXIT, POLL_S, REQ, RES, Channel


def main() -> None:
    path = sys.argv[1] if len(sys.argv) > 1 else DEFAULT_FILE
    ch = Channel(path)
    state, text = "WAIT_INPUT", ""
    print(f"[client] started, file={path}. Команды: ping, exit")

    while state != "DONE":
        if state == "WAIT_INPUT":
            try:
                text = input("> ").strip()[:100]
            except EOFError:
                text = EXIT
            if text:
                state = "SEND_REQUEST"
            continue

        ch.lock()
        try:
            msg = ch.read()
            if state == "SEND_REQUEST":
                if msg == EMPTY:
                    ch.write(REQ + text)
                    if text.upper() == EXIT:
                        state = "DONE"
                    else:
                        state = "WAIT_RESPONSE"
            elif state == "WAIT_RESPONSE":
                if msg.startswith(RES):
                    print("[client] answer:", msg[len(RES):])
                    ch.write(EMPTY)
                    state = "WAIT_INPUT"
        finally:
            ch.unlock()
        time.sleep(POLL_S)

    ch.close()
    print("[client] finished")


if __name__ == "__main__":
    main()
