import socket

sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

server_ip = "127.0.0.1"
server_port = 6969

# Construct RRQ packet
opcode = b'\x00\x01'
filename = b'test.txt\x00'
mode = b'octet\x00'

packet = opcode + filename + mode

print("Packet:", packet)
print("Hexadecimal:", packet.hex(' '))

sock.sendto(packet, (server_ip, server_port))

sock.close()