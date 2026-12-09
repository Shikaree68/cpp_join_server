#!/usr/bin/env python3
"""Run a scripted cpp_join_server session and print the transcript.

Starts the server binary on a free port, sends a small set of commands and
prints both the commands and the server responses. Uses only the standard
library, so it can run in CI on every platform.
"""

import socket
import subprocess
import sys
import time


def free_port() -> int:
    with socket.socket() as sock:
        sock.bind(("127.0.0.1", 0))
        return sock.getsockname()[1]


def wait_for_port(port: int, timeout: float = 10.0) -> None:
    deadline = time.time() + timeout
    while time.time() < deadline:
        try:
            with socket.create_connection(("127.0.0.1", port), timeout=0.2):
                return
        except OSError:
            time.sleep(0.05)
    raise RuntimeError("server did not start listening in time")


class Client:
    def __init__(self, port: int) -> None:
        self.sock = socket.create_connection(("127.0.0.1", port), timeout=5)
        self.stream = self.sock.makefile("rwb", buffering=0)

    def close(self) -> None:
        self.stream.close()
        self.sock.close()

    def command(self, line: str) -> list[str]:
        self.stream.write((line + "\n").encode())
        response: list[str] = []
        while True:
            raw = self.stream.readline()
            if not raw:
                raise RuntimeError(f"connection closed while waiting for a reply to {line!r}")
            text = raw.decode().rstrip("\n")
            response.append(text)
            if text == "OK" or text.startswith("ERR") or text.endswith("."):
                return response


COMMANDS = [
    "CREATE passengers",
    "CREATE seats",
    "INSERT passengers 1 Anna",
    "INSERT passengers 2 Boris",
    "INSERT seats 1 12A",
    "INSERT seats 3 14C",
    "INTERSECTION passengers seats",
    "SYMMETRIC_DIFFERENCE passengers seats",
]


def main() -> int:
    binary = sys.argv[1] if len(sys.argv) > 1 else "./build/cpp_join_server"
    port = free_port()
    process = subprocess.Popen([binary, str(port)])
    try:
        wait_for_port(port)
        client = Client(port)
        try:
            print(f"$ {binary} {port}")
            print(f"$ nc localhost {port}")
            for command in COMMANDS:
                print(f"> {command}")
                for line in client.command(command):
                    print(line.replace("\t", "\\t"))
        finally:
            client.close()
    finally:
        process.terminate()
        try:
            process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            process.kill()
    return 0


if __name__ == "__main__":
    sys.exit(main())
