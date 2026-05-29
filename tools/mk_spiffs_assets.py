#!/usr/bin/env python3
"""Generate 16 kHz / 16-bit / mono PCM WAV placeholders for SPIFFS."""
import struct
import wave
from pathlib import Path

NAMES = [
    "aud_hug.wav",
    "aud_dizzy.wav",
    "aud_wait_20.wav",
    "aud_wait_40.wav",
    "aud_wait_60.wav",
    "aud_env_good.wav",
    "aud_env_bad.wav",
    "aud_env_hot.wav",
    "aud_env_dry.wav",
    "aud_fan_on.wav",
    "aud_fan_off.wav",
    "aud_wakeup.wav",
    "aud_thinking.wav",
    "aud_error.wav",
    "aud_persona_done.wav",
]

RATE = 16000
DURATION_S = 0.25
OUT = Path(__file__).resolve().parent.parent / "spiffs"


def write_wav(path: Path) -> None:
    nframes = int(RATE * DURATION_S)
    with wave.open(str(path), "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes(struct.pack("<" + "h" * nframes, *([0] * nframes)))


def main() -> None:
    OUT.mkdir(parents=True, exist_ok=True)
    for name in NAMES:
        p = OUT / name
        write_wav(p)
        print("wrote", p)


if __name__ == "__main__":
    main()
