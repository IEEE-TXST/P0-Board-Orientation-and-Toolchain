# P0 Demo Code

These are **step-by-step code files**, not answer keys. Each one starts almost empty: the code
is already in the file, but switched off (commented out). You switch it on one step at a time,
run it on the board, and do a small exercise to see what changed. All the explanation is
written inside the file itself, so you do not need the manual open to follow along.

## How to use a demo (same every time)

1. Create a new project with the SDK wizard. The P0 manual, Section 9, Step 1, shows exactly how.
2. Open the demo's main file here, copy everything, and paste it over your project's main
   source file.
3. Replace your project's `pin_mux.c` with the `pin_mux.c` in the same demo folder. It tells the
   chip which pins are the LED, button and so on. If you forget this step the program still
   builds and runs, but the LED does nothing, with no error message.
4. Read the first step in the file, select its grey `//` lines, and press **Cmd + /** (Mac) or
   **Ctrl + /** (Windows) to turn them on. Build, flash, and watch the board. Then do the
   exercise and move to the next step.

Lines inside `/* ... */` boxes are explanation. Leave them alone. Only the `//` code lines are
ever switched on.

## What is here

- `01_led_blink_demo/gpio_led_output.c`: 7 steps. Wake the board, print, turn on an LED, make it
  blink, then change the speed and the color. Uses its own `pin_mux.c` (step 3 needs it).
- `02_uart_hello_world_reference/main.c`: 4 steps. Print your name, then read your chip's own
  unique ID number and print that. The wizard's own `pin_mux.c` is fine for this one.

## For project leaders

These step files have not yet been built and flashed on every step. Please build each step in
order on a real board before the session and report anything that fails to compile or behaves
differently from what its box says.
