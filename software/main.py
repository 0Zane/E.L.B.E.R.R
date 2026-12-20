#E.L.B.E.R.R. voice loop: mic -> text -> local LLM -> espeak-ng.

from __future__ import annotations
import os
import time
from threading import Thread
import ollama
import random as ra
from system.boot import bootsound
from intelligence.llm import stream_sentences, warmup
from intelligence.stt import Listener, load_whisper
from intelligence.tts import speak
from brain_communication.commands import move_jaw
from brain_communication.uart import UartDevice

MODEL = os.environ.get("ELBERR_MODEL", "ELBERR")
HISTORY_TURNS = 4


def _load_whisper_into(holder: dict) -> None:
    holder["model"] = load_whisper()


def main() -> None:
    started = time.perf_counter()
    holder: dict = {}

    #Launching thread to not stop the RP5 working knowing that the voice recognition model takes time to load
    stt_thread = Thread(target=_load_whisper_into, args=(holder,), daemon=True)
    stt_thread.start()

    #Playing melody on speakers
    bootsound()

    #STARTING UART COMMUNICATIONS BY CREATING UartDevice instances
    stm32_communication = UartDevice(
        BAUDRATE=115200,
        SOURCE_ADDRESS_BYTE=0x14,
        TARGET_ADDRESS_BYTE=0x15,
        PORT="/dev/ttyAMA2",
        TIMEOUT=8.0,
    )
    esp32_communication = UartDevice(
        BAUDRATE=115200,
        SOURCE_ADDRESS_BYTE=0x14,
        TARGET_ADDRESS_BYTE=0x16,
        PORT="/dev/ttyAMA2",
        TIMEOUT=8.0,
    )
    stm32_communication.start_communication()

    #creating Model API
    client = ollama.Client()
    print("Loading mind...", flush=True)
    warmup(client, MODEL)

    stt_thread.join() #wait for thread to finish before continuing
    listener = Listener(model=holder["model"])
    listener.prime()

    print(f"Online in {time.perf_counter() - started:.1f}s", flush=True)

    history: list[dict] = [] #user / 

    while True:

        #Formatting STT into conversation history
        text = listener.listen()
        print(f"> {text}", flush=True)
        history.append({"role": "user", "content": text})

        #preparing message for LLM
        messages = history[:-1] + [
            {
                "role": "user",
                "content": f"User said: {text}",
            }
        ]

        reply_parts: list[str] = []
        t0 = time.perf_counter()
        first = True
        try:
            for sentence in stream_sentences(client, MODEL, messages):
                if first:
                    print(f"[llm] first audio {time.perf_counter() - t0:.2f}s", flush=True)
                    first = False
                print(f"< {sentence}", flush=True)
                move_jaw(stm32_communication, ra.randint(0,4) * 10)
                
                buffer_tx = bytes([
                    0x14,
                    0x04,
                    0x01,
                    0x19
                ])

                stm32_communication.write(buffer_tx)
                print(f"TX: {buffer_tx.hex(' ').upper()}")


                speak(sentence)
                reply_parts.append(sentence)
        except Exception as exc:
            print(f"[llm] {exc}", flush=True)
            history.pop()
            continue

        if reply_parts:
            history.append({"role": "me", "content": " ".join(reply_parts)})
            history = history[-(HISTORY_TURNS * 2) :] #reducing conversation size when sending to LLM


if __name__ == "__main__":
    main()
