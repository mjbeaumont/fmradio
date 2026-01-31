# FM Radio Firmware Project

8051-based FM radio using RDA5807 tuner and LCD1602 display.

## Full Plan
See: `~/.claude/plans/ancient-gliding-hamster.md`

## Current Progress

### Stage 1: UART & Debug - COMPLETE
- [x] uart.h / uart.c (copied from stcboard)
- [x] debug.h / debug.c (hex and decimal print helpers)
- [x] test_uart.c - verified working
- [x] Flashed and tested on hardware - working!

### Stage 2: LCD Display - COMPLETE
- [x] lcd.h
- [x] lcd.c (HD44780 4-bit mode driver)
- [x] util.c / util.h (delay helpers)
- [x] test_lcd.c - verified working on hardware
- [x] Fixed contrast issue (replaced 10K resistors with 1K for R13)

### Stage 3: I2C & RDA5807 - COMPLETE
- [x] i2c.h / i2c.c (copied from stcboard, pins changed to P2.6/P2.7)
- [x] rda5807.h / rda5807.c (init, set_freq, seek_up, seek_down, read_status)
- [x] test_radio.c - verified working on hardware
- [x] Fixed white noise issue: LNA_PORT_SEL must be set to 2 (LNAP) in reg 0x05

### Stage 4-5: Seek & Volume - COMPLETE
- [x] Seek functions (rda5807_seek_up, rda5807_seek_down)
- [x] Volume functions (rda5807_set_volume, rda5807_get_volume)
- [x] Get frequency function (rda5807_get_freq)

### Stage 6: Buttons & Main App - COMPLETE
- [x] Button polling with debounce (S3/S5 for seek, S1/S2 for volume)
- [x] radio.c - main application with LCD display
- Note: S1/S2 share pins with UART, so debug output disabled when using volume buttons

### Stage 7: RDS Decoding - FUTURE
- [ ] Enable RDS in register 0x02 (bit 3 = RDS_EN)
- [ ] Poll RDSR bit in status register to detect RDS data ready
- [ ] Read RDS registers (0x0C-0x0F) - 4 blocks of 16 bits each
- [ ] Decode RDS groups - Group 0A/0B contains station name (PS), Group 2A contains radio text (RT)
- [ ] Handle error correction and block sync
- [ ] Display station name on LCD (8 characters, built up 2 chars at a time)
- [ ] Optional: display radio text (scrolling 64-char message)

**RDS Resources:**
- RDA5807M datasheet sections on registers 0x0C-0x0F
- RDS protocol: each group = 4 blocks (A, B, C, D), 16 bits each
- Block A = PI code (station ID), Block B = group type + flags, Blocks C/D = data
- Station name (PS) comes in Group 0A/0B, 2 characters per group, 4 groups to build full 8-char name

## Hardware Notes

**FTDI Connection (for flashing/debug):**
- FTDI TX → S1 top pin (P3.0/RXD)
- FTDI RX → S2 top pin (P3.1/TXD)
- FTDI GND → S1/S2 bottom pin or power jack negative

**LCD Pinout (verified):**
- RS=P1.0, RW=P1.1, E=P1.2
- D4-D7 = P0.4-P0.7

**Buttons:**
- S3 (P3.6) → Seek Up
- S5 (P3.7) → Seek Down
- S1/S2 conflict with UART - add last

## Build Commands

```bash
# Compile (SDCC requires separate steps)
sdcc -mmcs51 -c file.c      # compile to .rel
sdcc -mmcs51 *.rel -o out.ihx   # link

# Flash
stcgal -p /dev/tty.usbserial-* program.ihx
```
