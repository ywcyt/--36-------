# Experiment 36: Chinese Character Display (STM32F103)

This repository contains an STM32F103 demo project for LCD text rendering.
The current demo in `User/main.c` draws three built-in 16x16 bitmap glyphs on a TFT LCD and refreshes the screen when `KEY0` is pressed.

## 1. Project Overview

- MCU platform: STM32F103 (ALIENTEK board)
- Display: ALIENTEK TFT LCD module (8080 16-bit bus)
- Toolchain: Keil MDK-ARM project provided
- Core demo behavior:
  - Initialize clock, UART, LCD, LED, and keys
  - Clear LCD to white
  - Draw custom 16x16 glyphs in red
  - Show a label string in blue
  - On `KEY0`, clear and redraw

## 2. Folder Structure (Main Parts)

- `User/`
  - `main.c`: Demo entry and custom glyph rendering logic
- `Drivers/`
  - `BSP/`: Board support drivers (LCD, KEY, LED, SPI, SDIO, NORFLASH)
  - `STM32F1xx_HAL_Driver/`: STM32 HAL driver source
  - `CMSIS/`: ARM and STM32 core headers
  - `SYSTEM/`: system clock, delay, UART helpers
- `Middlewares/`
  - `FATFS/`: FATFS middleware sources
  - `TEXT/`: text and font related helpers
- `Projects/MDK-ARM/`
  - `atk_f103.uvprojx`: Keil project file
- `Output/`
  - Build outputs (`.axf`, `.dep`, `.d`, etc.)

## 3. Build And Flash (Keil MDK)

1. Open `Projects/MDK-ARM/atk_f103.uvprojx` with Keil MDK-ARM.
2. Select the target configuration (default target in project).
3. Build the project (`F7`).
4. Connect the board and download/flash (`Load` button).
5. Reset the board to run.

## 4. Runtime Behavior

- LCD background is set to white.
- Three custom glyphs are centered and drawn in red.
- A title string is shown near the top-left.
- Press `KEY0` to redraw the same content.

## 5. How The Custom Glyph Works

In `User/main.c`:

- `g_chen_16`, `g_yi_16`, `g_tian_16` are 16x16 bitmap arrays.
- Each glyph uses 32 bytes:
  - 16 rows
  - 2 bytes per row
  - `1` bit = foreground color, `0` bit = background color
- `draw_glyph_16(...)` scans each bit and draws each pixel using `lcd_draw_point(...)`.

To add your own Chinese character:

1. Convert your character to a 16x16 monochrome bitmap.
2. Export row-major bit data (2 bytes per row).
3. Add a new `static const uint8_t` array.
4. Call `draw_glyph_16(...)` at the desired position.

## 6. Serial Port (Optional)

The project initializes UART at `115200` baud. You can open a serial assistant for debug output if needed.

## 7. Notes

- This repository also includes legacy text notes in `readme.txt`.
- If Chinese comments in source files appear garbled, check your editor encoding settings.

## 8. Credits

Original framework and board support are based on ALIENTEK STM32F103 training materials.
