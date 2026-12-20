from __future__ import annotations

from typing import TYPE_CHECKING

from brain_communication.commands import (
    req_skullstate,
    req_surrounding_ap,
    req_temperature,
    servo_action,
    system_diagnosis,
)

if TYPE_CHECKING:
    from brain_communication.uart import UartDevice


def _extract_command(response: str) -> tuple[str, str] | None:
    response = response.lstrip()
    if not response.startswith("/"):
        return None

    command_end = response.find("/", 1)
    if command_end == -1:
        return None

    command_name = response[1:command_end]
    allowed_characters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"
    if not command_name or any(character not in allowed_characters for character in command_name):
        return None

    command = response[: command_end + 1]
    text = response[command_end + 1 :].lstrip()
    if text.startswith(","):
        text = text[1:].lstrip()

    return command, text.strip()


def handle_decision(
    response: str,
    stm32: UartDevice | None = None,
    esp32: UartDevice | None = None,
) -> dict:
    if not isinstance(response, str):
        return {"status": "no_command", "command": None, "text": "", "result": None}

    parsed_command = _extract_command(response)
    if parsed_command is None:
        return {"status": "no_command", "command": None, "text": response.strip(), "result": None}

    command, text = parsed_command
    print(f"[decision] recognized {command}", flush=True)

    match command:
        case "/get_temperature/":
            if esp32 is None:
                print("[decision] cannot send temperature request: ESP32 is unavailable", flush=True)
                return {"status": "no_connection", "command": command, "text": text, "result": None}
            return {"status": "executed", "command": command, "text": text, "result": req_temperature(esp32)}
        case "/get_skull_state/":
            if esp32 is None:
                print("[decision] cannot send skull-state request: ESP32 is unavailable", flush=True)
                return {"status": "no_connection", "command": command, "text": text, "result": None}
            return {"status": "executed", "command": command, "text": text, "result": req_skullstate(esp32)}
        case "/get_wifi_ap_count/":
            if esp32 is None:
                print("[decision] cannot send Wi-Fi request: ESP32 is unavailable", flush=True)
                return {"status": "no_connection", "command": command, "text": text, "result": None}
            return {"status": "executed", "command": command, "text": text, "result": req_surrounding_ap(esp32)}
        case "/servo_talk/" | "/servo_scream/" | "/servo_close_eyes/" | "/servo_open_eyes/":
            if stm32 is None:
                print("[decision] cannot send servo command: STM32 is unavailable", flush=True)
                return {"status": "no_connection", "command": command, "text": text, "result": None}
            action = {
                "/servo_talk/": 0x01,
                "/servo_scream/": 0x02,
                "/servo_close_eyes/": 0x03,
                "/servo_open_eyes/": 0x04,
            }[command]
            print(f"[decision] sending servo action 0x{action:02X} to STM32", flush=True)
            result = servo_action(stm32, action)
            print(f"[decision] servo command send {'succeeded' if result else 'failed'}", flush=True)
            return {"status": "executed", "command": command, "text": text, "result": result}
        case "/request_diagnosis/":
            return {"status": "executed", "command": command, "text": text, "result": system_diagnosis()}
        case _:
            print(f"[decision] unknown command: {command}", flush=True)
            return {"status": "unknown_command", "command": command, "text": text, "result": None}
    