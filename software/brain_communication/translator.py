from system.config import *
from commands import (device_addresses, commands)

def translate(buffer):

    formatted_data = ""

    match buffer[0]: #get the message author following brain_protocol.md
        case device_addresses.get("ESP"):
            formatted_data += "ESP32 sent you "

        case device_addresses.get("STM32"):
            formatted_data += "STM32 sent you "

        case _:
            formatted_data += "Unknown source sent you "

    match buffer[1]: #get the command following brain_protocol.md
        case commands.get("status"):
            formatted_data += "status: "

            match buffer[2]:
                case 0x00:
                    formatted_data += "initialized"
                case 0x01:
                    formatted_data += "ok"
                case 0x02:
                    formatted_data += "SPI error"
                case 0x03:
                    formatted_data += "I2C error"
                case 0x04:
                    formatted_data += "internal error"
                case 0x05:
                    formatted_data += "invalid command"
                case 0x42:
                    formatted_data += "unknown error"

        case commands.get("temperature"):
            formatted_data += "skull temperature: " + str(int(buffer[2])) + "degrees celius"


        case commands.get("skull_state"):
            formatted_data += "skull is: "

            match buffer[2]:
                case 0x00:
                    formatted_data += "unknown"
                case 0x01:
                    formatted_data += "closed"
                case 0x02:
                    formatted_data += "not stable"
                case 0x03:
                    formatted_data += "opened"

        case commands.get("surrounding_ap"):
            formatted_data += "there are " + str(int(buffer[2])) + " Wifi APs around you"

    packet = {"role": INTERNAL_SYSTEM, "content":formatted_data}


    return packet