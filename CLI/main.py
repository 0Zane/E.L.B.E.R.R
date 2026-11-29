import serial.tools.list_ports
import time

def find_port():
    for port in serial.tools.list_ports.comports():
        if "CH340" in port.description:
            return port.device
    return None

port = find_port()
if port:
    print(f"Found device on {port}")
else:
    print("Device not found")


if port != None:

    ser = serial.Serial(
        port=port,
        baudrate=9600,
        bytesize=serial.EIGHTBITS,
        parity=serial.PARITY_NONE,
        stopbits=serial.STOPBITS_ONE,
        timeout=1,
        xonxoff=False,
        rtscts=False,
        write_timeout=None,
        dsrdtr=False,
        inter_byte_timeout=None,
        exclusive=None,
    )

while True:
    # Send bytes directly
    bytes_written = ser.write(b'Hello World')
    print(f"Sent {bytes_written} bytes")

    time.sleep(1)

    # Read 10 bytes (blocks up to 1 second)
    data = ser.read(10)
    print(f"Read {len(data)} bytes: {data}")

