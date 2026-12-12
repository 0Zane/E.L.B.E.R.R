import serial
import serial.tools.list_ports as prtlst
import RPi.GPIO as GPIO
import time

from commands import *


class UartDevice:
    def __init__(self, BAUDRATE, SOURCE_ADDRESS_BYTE, TARGET_ADDRESS_BYTE, PORT, TIMEOUT) -> None:
        self.baudrate = BAUDRATE
        self.source_address_byte = SOURCE_ADDRESS_BYTE
        self.target_address_byte = TARGET_ADDRESS_BYTE
        self.port = PORT
        self.timeout = TIMEOUT
        self.initialized = False

    def start_communication(self) -> None:
        if self.initialized == True:
            print(f"UART communication has already started between {self.source_address_byte} and {self.target_address_byte}")

        else:
            #Creating the initialization buffer
            buffer = [self.source_address_byte, commands.get("status"), 0x00, 0x00]
            calculateLastByte(buffer)

            #Starting the UART communication
            self.ser = serial.Serial(
                port= self.port,
                baudrate= self.baudrate,
                timeout= self.timeout
            )

            self.initialized = True
            print(f"UART communication just started between {self.source_address_byte} and {self.target_address_byte}")

    def send_buffer(self, buffer):

        if not self.initialized:
            print("Can't send UART buffer: communication not initialized")
            return False

        if len(buffer) != 4:
            print("Invalid UART buffer: expected 4 bytes")
            return False

        try:
            self.ser.write(bytes(buffer))
            print(f"Successfully sent: {bytes(buffer).hex(' ').upper()}")
            return True

        except serial.SerialException as e:
            print(f"UART send error: {e}")
            return False

    def read_buffer(self):

        if not self.initialized:
            return None

        try:
            if self.ser.in_waiting >= 4:

                buffer = self.ser.read(4)

                if len(buffer) == 4:
                    return list(buffer)

        except serial.SerialException as e:
            print(f"UART receive error: {e}")

        return None
