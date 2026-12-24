import socket
import time

SERVER = ("127.0.0.1", 6969)

for i in range(2):
    client = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

    filename = f"test{i}.txt".encode()

    packet = (
        b"\x00\x01" +
        filename + b"\x00" +
        b"octet\x00"
    )

    client.sendto(packet, SERVER)

    print(f"Request {i + 1} sent")

    client.close()
    time.sleep(1)