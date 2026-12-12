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
        buffer[3] = buffer[0] + buffer[1] + buffer[2]
    else:
        print("Unable to calculate last byte of buffer: incorrect length")

def system_diagnosis():
    #send 4 bytes buffer system diagnosis to STM32 and ESP32 and get response
    #format response
    #get raspberry py useful data like CPu temperature etc
    #format everything in 1 data strucure
    #return it and it will be used for AI
    pass