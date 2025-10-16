import socket
import csv

# Set the IP address and port for listening
UDP_IP = "0.0.0.0"
UDP_PORT = 12345  # The port where you will receive data

# Create the UDP socket
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock.bind((UDP_IP, UDP_PORT))
sock.setblocking(True)

# CSV file to save the received data
csv_file = "lidar_data.csv"

print(f"Listening for UDP packets on {UDP_IP}:{UDP_PORT}...")

with open(csv_file, mode='w', newline='') as file:
    writer = csv.writer(file)

    buffer = ""  # store partial packets

    while True:
        data, addr = sock.recvfrom(5000)  # receive UDP packet
        data_str = data.decode('utf-8', errors='ignore')

        # Append to buffer
        buffer += data_str

        # Split by frame delimiter ">"
        while ">" in buffer:
            frame, buffer = buffer.split(">", 1)  # take one frame, leave the rest
            frame = frame.strip().lstrip("<")     # remove leading "<"

            if not frame:
                continue

            try:
                values = [int(val) for val in frame.split(",") if val.strip()]
                # Save directly to CSV
                writer.writerow(values)
                file.flush()  # make sure it's written immediately
                print("✅ Received frame with", len(values), "integers")
            except ValueError:
                print("⚠ Invalid frame skipped:", frame[:50], "...")