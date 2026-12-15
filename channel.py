import fcntl
import os

EMPTY = ""
REQ = "REQ "
RES = "RES "
EXIT = "EXIT"
DEFAULT_FILE = "channel.txt"
POLL_S = 0.1


class Channel:

    def __init__(self, path: str):
        self.fd = os.open(path, os.O_RDWR | os.O_CREAT, 0o666)  # дескриптор

    def lock(self) -> None:
        fcntl.flock(self.fd, fcntl.LOCK_EX)  # эксклюзивный доступ

    def unlock(self) -> None:
        fcntl.flock(self.fd, fcntl.LOCK_UN)

    def read(self) -> str:
        return os.pread(self.fd, 255, 0).decode(errors="replace")

    def write(self, msg: str) -> None:
        os.ftruncate(self.fd, 0)
        os.pwrite(self.fd, msg.encode(), 0)

    def close(self) -> None:
        os.close(self.fd)
