#!/usr/bin/env python3
"""End-to-end test for cpp_join_server.

Starts the server binary on a free port, talks to it over TCP and checks the
responses of every command. Uses only the Python standard library.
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

    def command(self, line: str) -> list:
        """Send one command and collect the full response."""
        self.stream.write((line + "\n").encode())
        response = []
        while True:
            raw = self.stream.readline()
            if not raw:
                raise RuntimeError(f"connection closed while waiting for a reply to {line!r}")
            text = raw.decode().rstrip("\n")
            response.append(text)
            if text == "OK" or text.startswith("ERR") or text.endswith("."):
                return response


def expect(actual, expected, label: str) -> None:
    if actual != expected:
        raise AssertionError(f"{label}\n  expected: {expected!r}\n  actual:   {actual!r}")
    print(f"[ OK ] {label}")


def run_checks(port: int) -> None:
    alice = Client(port)
    bob = Client(port)
    try:
        expect(alice.command("CREATE A"), ["Table A added."], "CREATE A")
        expect(alice.command("CREATE A"), ["Table A already exists."], "CREATE A twice")
        expect(alice.command("CREATE B"), ["Table B added."], "CREATE B")

        expect(alice.command("INSERT A 1 apple"), ["OK."], "INSERT A 1")
        expect(alice.command("INSERT A 2 orange"), ["OK."], "INSERT A 2")
        expect(alice.command("INSERT B 1 green"), ["OK."], "INSERT B 1")
        expect(alice.command("INSERT B 3 pineapple"), ["OK."], "INSERT B 3")

        expect(alice.command("INSERT Missing 1 x"), ["No such table: Missing."], "INSERT into a missing table")
        expect(alice.command("INSERT A 1"), ["ERR invalid arguments"], "INSERT with missing arguments")
        expect(alice.command("HELLO"), ["ERR unknown command"], "unknown command")

        expect(
            alice.command("INTERSECTION A B"),
            ["1,apple,green", "OK"],
            "INTERSECTION A B",
        )
        expect(
            alice.command("SYMMETRIC_DIFFERENCE A B"),
            ["2|orange|\t|", "3|\t|pineapple|", "OK"],
            "SYMMETRIC_DIFFERENCE A B",
        )
        expect(alice.command("INTERSECTION A Missing"), ["ERR no such table: Missing"], "INTERSECTION with a missing table")

        # A second connection must see the same database.
        expect(bob.command("INTERSECTION A B"), ["1,apple,green", "OK"], "second connection sees shared data")

        expect(alice.command("TRUNCATE A"), ["Table A truncated."], "TRUNCATE A")
        expect(alice.command("INTERSECTION A B"), ["OK"], "INTERSECTION after TRUNCATE")
        expect(alice.command("TRUNCATE Missing"), ["Table Missing does not exist."], "TRUNCATE a missing table")
    finally:
        alice.close()
        bob.close()


def main() -> int:
    binary = sys.argv[1] if len(sys.argv) > 1 else "./build/cpp_join_server"
    port = free_port()
    process = subprocess.Popen([binary, str(port)])
    try:
        wait_for_port(port)
        run_checks(port)
    finally:
        process.terminate()
        try:
            process.wait(timeout=5)
        except subprocess.TimeoutExpired:
            process.kill()
    print("integration tests passed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
