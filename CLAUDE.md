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
- [ ] Get frequency function (rda5807_get_freq) - optional

### Stage 6: Buttons & Main App
- [ ] buttons.h / buttons.c
- [ ] main.c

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
