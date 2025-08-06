import socket
import time

class Esp32UdpServer:
    def __init__(self, ip="10.83.168.199", port=4210, timeout=0.1):
        self.udp_ip = ip
        self.udp_port = port
        self.sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        self.sock.settimeout(timeout)  # Set timeout for send/receive

    def connect(self):
        self.sock.connect((self.udp_ip, self.udp_port))
    
    def send_and_receive(self, msg_cmd):
        try:
            self.sock.send(msg_cmd.encode())
            # time.sleep(0.01)  # optional: small delay
            data = self.sock.recv(256)
            return data.decode()
        except socket.timeout:
            return "[Timeout] No response from ESP32"
        
    # def send_and_receive(self, cmd_route, val1=0, val2=0, val3=0):
    #     msg_cmd = f"{cmd_route},{val1},{val2},{val3}"
    #     try:
    #         self.sock.send(msg_cmd.encode())
    #         # time.sleep(0.01)  # optional: small delay
    #         data = self.sock.recv(256)
    #         return data.decode()
    #     except socket.timeout:
    #         return "[Timeout] No response from ESP32"

if __name__ == "__main__":
    client = Esp32UdpServer("10.83.168.199", 4210, timeout=0.1)
    client.connect()

    comm_freq = 15.0 # Hz
    comm_period = 1.0 / comm_freq

    while True:
        start_time = time.time()

        msg = client.send_and_receive("/sensor")
        print(msg)

        elapsed = time.time() - start_time
        sleep_time = max(0, comm_period - elapsed)
        time.sleep(sleep_time)

# UDP_IP = "10.83.168.199" # The IP that is printed in the serial monitor from the ESP32
# SHARED_UDP_PORT = 4210
# sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)  # Internet  # UDP
# sock.connect((UDP_IP, SHARED_UDP_PORT))
# def loop():
#     while True:
#         data = sock.recv(2048)
#         print(data.decode())
# if __name__ == "__main__":
    # sock.send('Hello ESP32'.encode())
    # loop()