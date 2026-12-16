import socket
import random

IP = "127.0.0.1"
PORT = 8080

MESSAGE_TO_SEND = 100


def read_all(s):
    data = b""

    while True:
        try:
            chunk = s.recv(4096)
        except socket.timeout:
            break

        if chunk == b"":
            print("!! connexion coupée par le serveur")
            break

        data += chunk



if __name__ == "__main__":

    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.settimeout(1.0)
    s.connect((IP, PORT))

    n = random.randint(0, 10000)
    s.sendall(f"connect EXTREME_FLOODER{n}\n".encode())

    print(read_all(s))

    for i in range(MESSAGE_TO_SEND + 1):
        s.sendall(f"chat global salut {i}\n".encode())

    answers = read_all(s)
    print(answers)

    s.close()
