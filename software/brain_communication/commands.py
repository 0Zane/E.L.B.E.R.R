from __future__ import annotations

from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from .uart import UartDevice


device_addresses = {
    "RP5" : 0x14,
    "ESP32" : 0x16,
    "STM32" : 0x15 
}

commands = {
    "status" : 0x00,
    "temperature" : 0x01,
    "skull_state" : 0x02,
    "surrounding_ap" : 0x03,
    "servo_control" : 0x04,
    "diagnosis" : 0x05, #diagnosis are always ASKED FROM RP5, DONE IN STM32/ESP32 and RETURNED TO RP5
    }

def calculateLastByte(buffer: list[int]) -> int:
    if len(buffer) != 4:
        raise ValueError("Expected a four-byte command buffer")
    return sum(buffer[:3]) & 0xFF

def req_temperature(communication: UartDevice) -> bool:
    buffer = [device_addresses["RP5"], commands["temperature"], 0x00, 0x00]
    buffer[3] = calculateLastByte(buffer)
    return communication.send_buffer(buffer)

def req_skullstate(communication: UartDevice) -> bool:
    buffer = [device_addresses["RP5"], commands["skull_state"], 0x00, 0x00]
    buffer[3] = calculateLastByte(buffer)
    return communication.send_buffer(buffer)

def req_surrounding_ap(communication: UartDevice) -> bool:
    buffer = [device_addresses["RP5"], commands["surrounding_ap"], 0x00, 0x00]
    buffer[3] = calculateLastByte(buffer)
    return communication.send_buffer(buffer)

def move_jaw(communication: UartDevice, amplitude: int) -> None:
    buffer = [device_addresses["RP5"], commands["servo_control"], amplitude & 0xFF, 0x00]
    buffer[3] = calculateLastByte(buffer)
    communication.send_buffer(buffer)

def servo_action(communication: UartDevice, action: int) -> bool:
    buffer = [device_addresses["RP5"], commands["servo_control"], action & 0xFF, 0x00]
    buffer[3] = calculateLastByte(buffer)
    return communication.send_buffer(buffer)
def system_diagnosis():
    #send 4 bytes buffer system diagnosis to STM32 and ESP32 and get response
    #format response
    #get raspberry py useful data like CPu temperature etc
    #format everything in 1 data strucure
    #return it and it will be used for AI
    pass