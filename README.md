# 📄 Graph Paper Dispenser

**An Arduino UNO R4 vending machine that dispenses one sheet of graph paper per coin or faculty RFID tap.**

A stepper-driven friction roller feeds the paper, an IR sensor confirms the full page has exited before the motor stops, and a 1.3" OLED shows a live log of every step.

---

## ✨ Features

- 🪙 Coin detection using `INPUT_PULLUP` and an interrupt with software debounce
- 🧮 Credit counter, so coins inserted during a dispense are never lost
- 💳 RFID (RC522) faculty card access with hard-coded UIDs for free prints
- ⚙️ Stepper-driven rubber roller with a retard pad for single-sheet separation
- 👁️ IR sensor detects page entry and exit; the motor stops only after the page has fully left
- 🖥️ 1.3" OLED live status log (coin or card event, page entry, page length in steps, done)
- ⚡ Non-blocking design: coins are caught even while the motor runs or the screen redraws

---

## 🚀 Getting Started

### Prerequisites

- Arduino IDE (or Arduino CLI) with the **Arduino UNO R4** board package
- Libraries: **MFRC522** and **U8g2** (install from the Library Manager)

### Hardware

| Component                                    | Notes                                                 |
| -------------------------------------------- | ----------------------------------------------------- |
| Arduino UNO R4                               | Main controller (5V logic)                            |
| Stepper motor + STEP/DIR driver              | A4988 or DRV8825                                      |
| MFRC522 RFID reader + cards/tags             | Powered from **3.3V**                                 |
| IR obstacle sensor                           | Mounted at the paper exit                             |
| Coin switch                                  | Lever microswitch or two contacts bridged by the coin |
| 1.3" I2C OLED                                | SH1106 (or SSD1306)                                   |
| Rubber roller, retard pad, tilted paper tray | Mechanical feed and separation                        |
| Separate motor supply                        | Common GND with the Arduino                           |

### Wiring

| Part                    | Arduino pin                             |
| ----------------------- | --------------------------------------- |
| Coin switch             | D2 to GND (no resistor, `INPUT_PULLUP`) |
| IR sensor OUT           | D3                                      |
| Driver STEP / DIR / EN  | D4 / D5 / D6                            |
| RC522 RST / SDA(SS)     | D9 / D10                                |
| RC522 MOSI / MISO / SCK | D11 / D12 / D13                         |
| OLED SDA / SCL          | I2C header (A4 / A5)                    |

> Set the driver current limit before connecting the motor, and power the motor from its own supply.

### Setup

1. Clone the repository:
    ```bash
    git clone https://github.com/KoustabK2006/graph-paper-dispenser.git
    ```
2. Open `GraphPaperDispenser/GraphPaperDispenser.ino` in the Arduino IDE.
3. Wire the parts as shown above.
4. Open the Serial Monitor at 9600 baud, tap each faculty card and note its UID. Then replace the placeholder values in the sketch:
    ```cpp
    const byte AUTH_UIDS[NUM_CARDS][4] = {
      {0xDE, 0xAD, 0xBE, 0xEF},
      {0x12, 0x34, 0x56, 0x78}
    };
    ```
5. Select the **Arduino UNO R4** board and port, then upload the sketch.

---

## 🧩 Usage

- 🪙 **Insert a coin:** the machine feeds one sheet.
- 💳 **Tap an authorised faculty card:** the machine feeds one sheet for free.
- 🖥️ Watch the OLED log: `Coin detected` → `Feeding page...` → `Page entry` → `Page length` → `Page dispensed`.

**State flow**

```
IDLE -> WAIT_ENTRY -> WAIT_EXIT -> PUSH_OUT -> IDLE
```

| State        | What happens                                                            |
| ------------ | ----------------------------------------------------------------------- |
| `IDLE`       | Waits for a coin credit or an authorised card tap (coins take priority) |
| `WAIT_ENTRY` | Steps the motor until the page's leading edge reaches the IR sensor     |
| `WAIT_EXIT`  | Keeps feeding until the page's tail clears the sensor                   |
| `PUSH_OUT`   | A few extra steps so the sheet sticks out, then the motor is disabled   |

---

## 🎨 Customization

| Setting           | Default          | What it does                                         |
| ----------------- | ---------------- | ---------------------------------------------------- |
| `AUTH_UIDS`       | placeholder UIDs | Faculty cards allowed to print for free              |
| `DIR_FWD`         | `HIGH`           | Flip if the roller turns backwards                   |
| `IR_ACTIVE_LOW`   | `true`           | Flip if your IR module's output is inverted          |
| `STEP_GAP_US`     | `1500`           | Delay between steps (lower = faster)                 |
| `EXTRA_STEPS`     | `300`            | Push-out steps after the page tail clears the sensor |
| `DEBOUNCE_MS`     | `50`             | Coin switch debounce time                            |
| `CARD_LOCKOUT_MS` | `2000`           | Ignore card taps right after a free print            |

> If the OLED is garbled, switch to the `U8G2_SSD1306_128X64_NONAME_F_HW_I2C` constructor. Use the "Page length" reading on the OLED to tune `EXTRA_STEPS`.

---

## 📁 Project Structure

```
graph-paper-dispenser/
├── GraphPaperDispenser/
│   └── GraphPaperDispenser.ino   # Main sketch
├── .gitignore
├── LICENSE
└── README.md
```

---

## 🛠️ Built With

- 🔌 Arduino UNO R4
- 💻 C++ (Arduino framework)
- 📚 [MFRC522](https://github.com/miguelbalboa/rfid) for the RFID reader
- 📚 [U8g2](https://github.com/olikraus/u8g2) for the OLED display

---

## ⚠️ Known Limitations

- No jam or empty-tray detection: the motor keeps stepping until power is cut or the board is reset
- No physical coin refund, and coins are not validated
- Card check is UID-only, and MIFARE UIDs can be cloned

**Future work:** jam timeout and out-of-order state, authenticated card checks, a coin-return gate, usage logging and a paper counter.

---

## 📄 License

This project is licensed under the **MIT License**. See the [LICENSE](LICENSE) file for details.

---

## 👤 Author

Designed by **Koustab Koley**, 2026.
