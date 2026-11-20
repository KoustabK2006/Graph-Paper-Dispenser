# Graph Paper Dispenser

An Arduino UNO R4 vending machine that dispenses **one sheet of graph paper** when it detects a coin, or when an authorised faculty RFID card is tapped (free print). A stepper-driven friction roller feeds the paper, and an IR sensor confirms the full page has exited before the motor stops. A 1.3" OLED shows a live log of what the machine is doing.

## Features

- Coin detection using `INPUT_PULLUP` and an interrupt with software debounce
- Credit counter, so coins inserted during a dispense are not lost
- RFID (RC522) faculty card access with hard-coded UIDs for free prints
- Stepper-driven rubber roller with a retard pad for single-sheet separation
- IR sensor detects page entry and exit; the motor stops only after the page has fully left
- 1.3" OLED live status log (coin or card event, page entry, page length in steps, done)
- Non-blocking design: coins are caught even while the motor runs or the screen redraws

## Hardware

| Component | Notes |
|---|---|
| Arduino UNO R4 | Main controller (5V logic) |
| Stepper motor + STEP/DIR driver | A4988 or DRV8825 |
| MFRC522 RFID reader + cards/tags | Powered from **3.3V** |
| IR obstacle sensor | Mounted at the paper exit |
| Coin switch | Lever microswitch or two contacts bridged by the coin |
| 1.3" I2C OLED | SH1106 (or SSD1306) |
| Rubber roller, retard pad, tilted paper tray | Mechanical feed and separation |
| Separate motor supply | Common GND with the Arduino |

## Wiring

| Part | Arduino pin |
|---|---|
| Coin switch | D2 to GND (no resistor, `INPUT_PULLUP`) |
| IR sensor OUT | D3 |
| Driver STEP / DIR / EN | D4 / D5 / D6 |
| RC522 RST / SDA(SS) | D9 / D10 |
| RC522 MOSI / MISO / SCK | D11 / D12 / D13 |
| OLED SDA / SCL | I2C header (A4 / A5) |

Set the driver current limit before connecting the motor, and power the motor from its own supply.

## Libraries

- **MFRC522**
- **U8g2**

Install both from the Arduino Library Manager. Update the UNO R4 board package if you hit compile errors.

## How It Works

```
IDLE -> WAIT_ENTRY -> WAIT_EXIT -> PUSH_OUT -> IDLE
```

1. **IDLE:** waits for a coin credit or an authorised card tap (coins take priority).
2. **WAIT_ENTRY:** steps the motor until the page's leading edge reaches the IR sensor.
3. **WAIT_EXIT:** keeps feeding until the page's tail clears the sensor.
4. **PUSH_OUT:** a few extra steps so the sheet sticks out, then the motor is disabled.

## Setup

1. Wire the parts as shown above.
2. In the sketch, set `AUTH_UIDS` to your faculty card UIDs. Tap each card with the Serial Monitor open (9600 baud) to read its UID.
3. If the roller turns backwards, flip `DIR_FWD`. If the sensor logic is inverted, flip `IR_ACTIVE_LOW`.
4. If the OLED is garbled, switch to the `U8G2_SSD1306_128X64_NONAME_F_HW_I2C` constructor.
5. Upload the sketch. Use the "Page length" reading on the OLED to tune `EXTRA_STEPS`, and adjust `STEP_GAP_US` for speed.

## Mechanical Notes

- Keep light, constant pressure on the top sheet (a weighted roller arm works well).
- Use a narrow throat gap plus a retard pad so only one sheet passes: friction of roller-paper > pad-paper > paper-paper.
- Fan the paper before loading and keep it dry to avoid sheets sticking together.
- Make the exit slot long enough for the sheet to stick out so it can be grabbed.

## Known Limitations

- No jam or empty-tray detection: the motor keeps stepping until power is cut or the board is reset.
- No physical coin refund; the machine does not validate coins.
- Card check is UID-only, and MIFARE UIDs can be cloned.

## Future Work

- Jam timeout, empty-tray detection and out-of-order state
- Authenticated card checks (secret block or rolling code) instead of UID matching
- Coin-return gate for a real refund
- Usage logging and a paper counter

## License

MIT (add a `LICENSE` file to the repository).
