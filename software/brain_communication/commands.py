from main import (esp32_communication, stm32_communication)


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

def calculateLastByte(buffer):
    if len(buffer) == 4:
        return hex((buffer[0] + buffer[1] + buffer[2]) & 0xFF)
    else:
        print("Unable to calculate last byte of buffer: incorrect length")
        return None

def req_temperature():
    buffer = [device_addresses.get("RP5"), commands.get("temperature"), 0x00, 0x00]
    buffer[3] = calculateLastByte(buffer)
    esp32_communication.send_buffer(buffer)

def req_skullstate():
    buffer = [device_addresses.get("RP5"), commands.get("skull_state"), 0x00, 0x00]
    buffer[3] = calculateLastByte(buffer)
    esp32_communication.send_buffer(buffer)

def req_surrounding_ap():
    buffer = [device_addresses.get("RPS"), commands.get("surrounding_ap"), 0x00, 0x00]
    buffer[3] = calculateLastByte(buffer)
    esp32_communication.send_buffer(buffer)    

def move_jaw(amplitude):
    buffer = [device_addresses.get("RPS"), commands.get("servo_control"), hex((amplitude) & 0xFF), 0x00]
    buffer[3] = calculateLastByte(buffer)
    esp32_communication.send_buffer(buffer)      

def system_diagnosis():
    #send 4 bytes buffer system diagnosis to STM32 and ESP32 and get response
    #format response
    #get raspberry py useful data like CPu temperature etc
    #format everything in 1 data strucure
    #return it and it will be used for AI
    pass