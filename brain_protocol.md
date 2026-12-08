# MY CUSTOM 4 BYTES PROTOCOL

0xAA Starting byte
0xBB Command byte
0xCC Value byte
0xDD Verification byte

## Starting byte:
0x16 for ESP transmission
0x15 for STM32 transmission
0x14 for Raspberry pi transmission 


## Theme bytes & values
0x00 Status code: 
    0x00 0x00 Initialized
    0x00 0x01 OK
    0x00 0x02 SPI error
    0x00 0x03 I2C error  
    0x00 0x04 internal error
    0x00 0x05 Invalid command
    0x00 0x42 unknown error

0x01 Temperature:
    0x01 0x{value}

0x02 Skull State: 3 values
    0x02 0x00 Can't be found
    0x02 0x01 closed
    0x02 0x02 non fixed
    0x02 0x03 opened

0x03 Surrounding WiFi AP
    0x03 0x{value}

0x04 Servo control
    0x04 0x00
    0x04 0x01 Talk
    0x04 0x02 Scream
    0x04 0x03 Close eyes
    0x04 0x04 Open eyes

0x05 diagnosis request
    0x05 

## Ending byte (verification byte)
    The emitter sends an ending byte corresponding to the sum of every byte (base ).
    Then the receiver remakes the sum and if it corresponds to this ending byte everything is okay.

    for example

    THe ESP32 sending a temperature of 20 degrees celsius would be:

    0x16 0x01 0x20 0x37

    because: 16(b:16) is 22(b:10), 1 is 1, and 22(b:16) is 32(b:16) and 22 + 32 + 1 = 55  and 55(b:10) is 37(b:16)


## Test byte

0x42 042 0x042 0x42