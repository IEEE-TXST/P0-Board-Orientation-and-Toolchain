# P0: Board Orientation and Toolchain Setup

*Everyone gets the board running and understands what they are working with.*

IEEE TXST Student Branch, Fall 2026 FRDM-KL26Z project series. Entry point for every member, including those with zero prior embedded experience.

**Platform:** NXP FRDM-KL26Z (ARM Cortex-M0+, 48 MHz, 128 KB Flash), MCUXpresso IDE, Kinetis SDK v2.

## What this project is

Members set up MCUXpresso IDE and the Kinetis SDK, build and flash an LED blink from a step-by-step code file, and find the RGB LED, accelerometer, capacitive touch slider, and push button on the board. They finish by customizing the supplied UART example and checking the message on their computer. One session, no prior embedded background required.

## Exit criteria

Every member's board powers on, blinks, and prints a UART message they wrote themselves to a terminal on their laptop.

## Repo layout

- [`P0_Project_Manual.pdf`](P0_Project_Manual.pdf): the whole Project Manual in one file, for reading or printing.
- [`docs/`](docs/): the same manual as four Markdown files, `P0_1_Start_Here.md` through `P0_4_Reference.md`. Start with file 1. The code files in `demo_code/` are your main guide now, with the explanation written inside them; the manual is background and a fallback if you get stuck. It also holds `P0_5_Screenshot_Setup_Guide.md`, the project setup shown in screenshots.
- `demo_code/01_led_blink_demo/`: a step-by-step code file for the LED blink in Section 8. The code is in the file but switched off; you turn on one step at a time and do a small exercise at each. Paste it into a new wizard project, along with this folder's `pin_mux.c`.
- `demo_code/02_uart_hello_world_reference/`: a step-by-step code file for the UART hello world in Section 9.
- `demo_code/README.md`: how to use any of the step-by-step files.
- `docs/SETUP_LOG.md`: verified OpenSDA bootloader update and firmware flashing procedure (Linux and macOS).

## Getting started

**Manual:** [open the PDF](P0_Project_Manual.pdf), or [read it here on GitHub](docs/P0_1_Start_Here.md).

Read [`P0_1_Start_Here.md`](docs/P0_1_Start_Here.md) first, then follow [`P0_3_Setup_and_Walkthrough.md`](docs/P0_3_Setup_and_Walkthrough.md) step by step.

## Watch and build

Watch in order. See [the walkthrough notes](walkthroughs/README.md) before you start.

| Order | Video | Length | Code used |
| ---: | --- | ---: | --- |
| 1 | [From code to board](walkthroughs/P0-00a_From_Code_to_Board.mp4) | 5:15 |  |
| 2 | [Set up your computer](walkthroughs/P0-00_Set_Up_MCUXpresso.mp4) | 4:16 |  |
| 3 | [Make your first light blink](walkthroughs/P0-01_Flash_the_Blink_Demo.mp4) | 13:48 | [01_led_blink_demo](demo_code/01_led_blink_demo) |
| 4 | [How a chip sends words](walkthroughs/P0-02_How_UART_Sends_Text.mp4) | 3:34 |  |
| 5 | [Your board says your name](walkthroughs/P0-D1_Name_Line_by_Line.mp4) | 2:37 | [02_uart_hello_world_reference](demo_code/02_uart_hello_world_reference) |

## Resume line

Not applicable. P0 is toolchain orientation, not itself a resume-worthy technical deliverable; the first resume line in this series appears in [P1](https://github.com/IEEE-TXST/P1-Sensor-Dashboard).
