# P0: Setup and Walkthrough

*Part of the P0 manual. Start with `P0_1_Start_Here.md` if you haven't. This is the file to follow during the session. Section numbers match across all 4 files.*

---

## 5. Toolchain Setup

### 5.1 Install MCUXpresso IDE

Download from NXP (free registration required; a `.edu` email works fine, no purchase). Install for your OS (Windows, macOS, and Linux are all supported). This is the IDE used for every project in the series; install it once, correctly, now. Remember from Section 1: this one application bundles the editor, compiler, and linker you need, so you're not assembling a toolchain by hand.

### 5.2 Install the Kinetis SDK for FRDM-KL26Z

This chapter uses **SDK 2.2.0**, already present in this repository at `SDK_2_2_0_FRDM-KL26Z/`. Recall from Section 1: the SDK is NXP's pre-written driver code for this chip's peripherals, so you write `UART_Init(...)` instead of poking raw registers. In MCUXpresso IDE, use the **Installed SDKs** view (bottom-left panel) and drag the SDK zip or folder in, or use **File > Import > General > Existing Projects into Workspace** and point at an example under `SDK_2_2_0_FRDM-KL26Z/boards/frdmkl26z/` to confirm the SDK resolves correctly.

### 5.3 Install a Serial Terminal

**PuTTY** (Windows), **Tera Term** (Windows), or `screen`/`minicom` (macOS/Linux): any terminal that can open a serial port at a fixed baud rate works. This is the window where the UART output described in Section 1 will actually show up. Confirm it's installed before Sep 3; you cannot see any UART output without it, and a member with a working board but no terminal will think their code failed when it actually didn't.

## 6. What OpenSDA Is (in more detail)

Section 1 introduced OpenSDA as a "translator chip." Here's the mechanism: the MK20DX128 runs its own small program that watches for two things.

First, it presents itself to your laptop as an ordinary USB flash drive. When you drag a `.srec` file (a text-based file format that encodes your compiled program plus the addresses it belongs at) onto that drive, OpenSDA reads it and writes the corresponding bytes into the target chip's flash memory over an internal debug connection you never see.

Second, it forwards UART traffic between the target chip's TX/RX pins and a virtual serial port on your laptop, which is how PRINTF output reaches your terminal.

No JTAG/SWD probe (the more traditional, separate hardware debugger used in industry) and no driver install are needed for basic flashing (Windows may prompt for a driver on first plug-in; accept the default).

This drag-and-drop approach is simpler than what you'll see in a real job, which is exactly why it's the right teaching platform for P0: it removes a layer of setup complexity so the session can focus on the concepts in Section 1 rather than debugger configuration.

## 7. Checking and Updating the OpenSDA Bootloader

The **bootloader** is the specific part of OpenSDA's firmware that handles the drag-and-drop flashing described in Section 6. Like any firmware, it has versions, and an older version had a bug (detailed in `SETUP_LOG.md`) that this chapter has already worked around. Most chapter boards should already be updated. **Check this once per board, before flashing anything:**

1. Plug the board into the **SDA** port normally (no reset held).
2. A drive should mount. Look for a file `SDA_INFO.HTM` on it and check the `BOOTVER` field.
3. If `BOOTVER` reads `1.11` or higher, skip to Section 8.
4. If it reads `1.09`, the bootloader needs a one-time update before this board can be used. **Full verified procedure is in `SETUP_LOG.md`** (Steps 1 to 3): hold Reset, plug into SDA port, remount the drive with the `sync` option, copy `BOOTUPDATEAPP_Pemicro_v111.SDA` onto it, unplug and replug (no reset), and confirm `BOOTVER` now reads `1.11`.

> **This is a leader-side task, not a member task.** Do this ahead of WS1 for every board your group will use, so no member burns session time on a bootloader mismatch. `SETUP_LOG.md`'s troubleshooting table covers every failure mode we've hit doing this (wrong device node, un-synced mount, etc.). **On macOS**, flashing an already-updated board also needs a workaround for a `diskutil` mount issue; see `SETUP_LOG.md`'s "macOS Flashing Procedure" section.

## 8. The LED Blink Demo (Step by Step)

This is your first time actually doing what Section 6 described. Watch what happens to the board and the LED as you go; understanding this loop (edit code, build, send to the board, observe) is 80% of embedded development.

The program for this section is `demo_code/01_led_blink_demo/gpio_led_output.c`. It is a **step-by-step file**: all the code is already in it but switched off (commented out), and you turn on one step at a time. Everything about what each step does and why is written inside the file itself, so this section only covers what happens *outside* the file: setting up the project, and getting the result onto the board.

### 8.0 Set up your project (do this once)

1. **Create a new project with the SDK wizard**, exactly as Section 9, Step 1 describes. Read that step now; it is the same project creation, just needed first. Use the Quickstart Panel link, device `MKL26Z128VLH4`, default board files, SDK Debug Console = UART.
2. **Paste the demo into it.** Open `demo_code/01_led_blink_demo/gpio_led_output.c`, copy everything, then open your new project's main source file (inside `source/`), delete everything in it, and paste.
3. **Replace the project's `pin_mux.c`** with the `pin_mux.c` from the same demo folder (leave the `pin_mux.h` the wizard made alone). Why? Section 8.2 explains the mechanism in detail, but the short version: the wizard's `pin_mux.c` only sets up the serial pins. The LED's pin has to be told to act as a plain on/off pin, and that setting lives in `pin_mux.c`. **If you forget this step, the program builds and runs with no error, but the LED does nothing at all.**

> **If the build says `BOARD_InitPins` or `BOARD_BootClockRUN` is undeclared**, your wizard generated the newer function names (`BOARD_InitBootPins`, `BOARD_InitBootClocks`, see Section 9, Step 2). The simplest fix is to change the three setup calls in Step 1 of the demo file to match the names in your generated files. Tell a project leader if this happens, so the manual can be updated.

### Follow the file, one step at a time

Read the box at the top of the file, then work through the steps in order. In each one you select the grey `//` lines, press **Cmd + /** (Mac) or **Ctrl + /** (Windows) to switch them on, build, send the program to the board, and watch. The file ends with exercises.

What you should see along the way (the file says the same):

- Step 1: nothing. You proved the toolchain works.
- Step 2: text in the terminal.
- Step 3: the LED lights up and stays on.
- Step 4: the LED blinks.
- Steps 5 and 6: you change the speed and the color.

**Getting a build onto the board.** Two ways. Use whichever works for you; the drag-and-drop route is the one Section 6 described.

- **IDE debugger (recommended, see Section 8.1 below):** one click once it is set up. It also lets you step through the code.
- **Drag-and-drop:** a wizard project's default post-build steps often skip creating a `.srec`. Check your build console for a commented-out `objcopy` line. If there isn't one, make the `.srec` yourself (see Section 9, Step 4), then plug the board into the **SDA** port (a drive named `FRDM-KL26Z` should mount, not `MBED`; P&E Micro firmware names the drive after the board), copy the `.srec` onto it, wait for the copy to finish (`sync` if on macOS/Linux and the copy seems to hang; see Section 13, or SETUP_LOG.md if the drive won't mount at all on macOS), and unplug and replug the board. The firmware runs immediately; no reset needed, because (per Section 1) the chip always runs whatever is currently in flash the moment power returns.

### 8.1 Optional: Flashing and Debugging Straight From MCUXpresso IDE

The drag-and-drop method above is the default for a reason: it needs no extra setup and is what most members should use for a normal flash-and-run. This subsection is for when you specifically want the IDE's debugger (breakpoints, stepping through code line by line, inspecting variables while the program runs), since drag-and-drop alone can't do that.

**This setup has three real pitfalls that all look like the flash silently failing, worked out through actual hardware testing. Follow this exact path to skip them:**

1. **Be wary of the toolbar's plain "Run" button.** For a wizard-created project (the kind you made in Section 8.0), MCUXpresso may auto-generate a working launch config, so the toolbar Debug button might just work the first time. But if clicking "Run" says **"Program not specified"**, or launches a `C/C++ Application` config that tries to run your ARM binary directly on your own laptop and instantly fails with **`exit value: 127`**, then nothing was flashed to the board. Use the steps below instead.
2. **Don't pick the LinkServer probe type.** This board's OpenSDA chip runs **P&E Micro's** firmware (Section 6, Section 7), not the CMSIS-DAP protocol LinkServer expects. Choosing LinkServer connects to a debug server, but its `ProbeList` command reports **"No probes found"** even with the board correctly plugged in, because it's speaking the wrong protocol to it entirely.
3. **The PEmicro launch config needs its Device field set explicitly, or it fails with `Illegal Device Type ()`.** MCUXpresso doesn't infer this from your project.

**Correct steps:**

1. **Run > Debug Configurations…**
2. Right-click **GDB PEMicro Interface Debugging**, choose **New Configuration**.
3. On the **Main** tab: set **Project** to your project, and **C/C++ Application** to the `.axf` the build produced (browse to it, usually under your project's `Debug/` folder; it's the full compiled program, not yet converted to `.srec`).
4. Click the **PEmicro Debugger** tab. Find the **Device** field (it starts blank) and set it explicitly: for this board's chip (MKL26Z128VLH4), select **`KL26Z128M4`** from the device list (P&E's device database drops the leading "M" and package suffix from NXP's part number).
5. Click **Apply**, then **Debug**.
6. Watch the Console: a working flash shows `Erasing.` -> `Programmed.` -> `Checksum Verification Successful.` -> `Target has been RESET and is active.` (If the chip's flash already matches what you're about to load, it'll instead say `Application verified in memory. No need to reprogram.` and just reset, which is equally correct.)

Once this configuration exists, reuse it (select it by name in the Debug Configurations list and click Debug) instead of the toolbar buttons, which can spawn fresh blank configs that hit pitfall 1 or 3 again.

### 8.2 Exercise: Change the LED Color

Section 8's demo blinks the **blue** LED by default, and Step 6 of the code file asks you to change the color. Red is a two-line edit and just works. **Green is the interesting one: changing the same two lines does nothing at all**, and finding out why is the point of this exercise. Before moving to Section 9, try it. It's a small change, but doing it yourself is worth more than reading about it: it's the fastest way to actually feel a rule that governs every GPIO pin on this chip, not just this LED.

**Four things to know before you touch anything, so nothing here feels like it's happening to you instead of because of you:**

- This exercise only touches the project you made in Section 8.0 (your pasted main file and your copy of `pin_mux.c`). It's your own disposable copy. You cannot break Section 9 or any later project by editing it, and the original files in `demo_code/` are untouched, so there's nothing to undo afterward unless you want to.
- You will not be calling any new function yourself. `BOARD_InitPins()` already runs automatically, once, before your blink loop ever starts (Section 9 will show you exactly where that call happens). You're only adding lines *inside* a function that's already being called, not wiring up something new.
- If, partway through, you get a compiler error naming something like `PIN31_IDX` as undefined, that is not a sign you did something wrong. It means the constant for that pin number doesn't exist in this file yet, you'll need to add a one-line `#define` for it, matching the style of the one already there for pin 29. This is expected, not a mistake to be anxious about.
- You do **not** need to worry about "on" versus "off" logic changing between colors. `board.h` defines all three colors the same way (driving the pin low turns that color on), and the loop code just flips whatever pin it's given, so the on/off behavior you already saw with red carries over automatically.

**How this actually works, so you're not just guessing at file names:**

A microcontroller pin is a shared, reusable piece of physical hardware, this is what the Glossary (Section 15) calls a **pin mux**: short for "multiplexer," a hardware switch that decides which one job a shared pin is doing right now. The same physical leg labeled "PTE29" on this chip could carry a GPIO signal, a UART signal, an ADC reading, or a timer output, one at a time, depending on what you tell it to be. Three separate things all have to line up before writing code that toggles an LED actually moves voltage on that pin:

1. **The port's clock must be on.** Every GPIO port (A through E) has its own clock, and most start **off** at power-up to save energy. A peripheral with no clock is electrically asleep, no matter what your code writes to it. This is `CLOCK_EnableClock(...)`, and it happens once, near the top of `BOARD_InitPins()` in `pin_mux.c`.
2. **The pin's mux must be set to GPIO.** This is the multiplexer switch from above, being set specifically to "GPIO." This chip defaults every pin to a specific function at reset, and it is usually *not* GPIO. This is `PORT_SetPinMux(..., kPORT_MuxAsGpio)`, also in `pin_mux.c`.
3. **The GPIO peripheral itself must be told "output," and your loop toggles it.** This is `GPIO_PinInit()` and `GPIO_TogglePinsOutput()`, both already written for you in `gpio_led_output.c`. This part doesn't change between colors, the same generic code drives whichever pin the `#define`s at the top point at.

Section 8's blue and red LEDs already had steps 1 and 2 done for you, quietly, in the `pin_mux.c` you copied in Section 8.0, before you ever looked at the code. This exercise asks you to do them yourself for the green LED, which doesn't have them yet, which is the only way to actually notice they exist.

**Hints, in order.** Open the next one only if the previous one didn't get you moving. Each hint tells you where to look, not what to type, you're always the one making the edit.

<details>
<summary>Hint 1: where does "red" get chosen?</summary>

Open your project's main file and find Step 3's block. Two `#define` lines near the top of it name which LED the rest of the program drives. Those names come from somewhere else, open `board.h` and search for the word `RED` to find where they're actually defined, then look just below it for what's defined for the other two colors.

</details>

<details>
<summary>Hint 2: changing that alone won't be enough</summary>

Go ahead and swap the two `#define`s to the green (or blue) equivalents from `board.h`, then rebuild and reflash exactly as you did in Section 8 (drag-and-drop) or Section 8.1 (IDE debugger). Watch closely: does anything happen at all? If not, that's expected, not a mistake. Step 3 above (`GPIO_TogglePinsOutput`) is running fine, on a pin that steps 1 and 2 were never done for. Your code has nothing wrong with it; the pin just isn't listening yet.

</details>

<details>
<summary>Hint 3: find where red's pin was told to listen</summary>

Open `pin_mux.c` and look inside `BOARD_InitPins()`. Find the line mentioning `PTE29` (that's red). It calls a function that sets that pin's mux to GPIO, step 2 from above. There is a line for red's pin (`PTE29`) and one for blue's pin (`PTD5`), but none yet for green's pin (`PTE31`). That's the missing piece. Add one, following the exact same pattern, same function, just a different pin number. Look near the top of the file for how `PTE29`'s pin number was turned into a named constant (something ending in `_IDX`); you'll need one of those for your new pin too, since none exists yet for pin 31.

</details>

<details>
<summary>Hint 4: what about step 1, the port clock? (optional experiment)</summary>

Look at the very top of `BOARD_InitPins()`, at the `CLOCK_EnableClock(...)` lines, step 1 from above. Three of the chip's five ports are turned on there: A (the serial pins), D (the blue LED) and E (the red and green LEDs). That's why blue works out of the box, and why green only needed the one mux line from Hint 3, since port E was already awake.

If you want to *see* step 1 for yourself, try this: go back to blue, comment out the `CLOCK_EnableClock(kCLOCK_PortD);` line, rebuild and reflash. **Predict first**: will blue still blink, with its mux line still in place? Then test it. The mux setting needs the port's clock to take effect, so a sleeping port should leave the LED dead. Tell a project leader what you actually see.

</details>

If you've worked through the hints and still aren't sure, or just want to check your answer, expand below. This isn't required reading, try it yourself first.

<details>
<summary>Full answer: switching to green (click to expand)</summary>

In your main file, in Step 3's block, change the two `#define` lines (they start out pointing at blue):

```c
#define BOARD_LED_GPIO BOARD_LED_GREEN_GPIO
#define BOARD_LED_GPIO_PIN BOARD_LED_GREEN_GPIO_PIN
```

In `pin_mux.c`, inside `BOARD_InitPins()` (PORTE's clock is already enabled for the red LED, so only the mux line is new, this is step 2 only, no step 1 needed):

```c
#define PIN31_IDX 31u   /*!< Pin number for pin 31 in a port */
...
PORT_SetPinMux(PORTE, PIN29_IDX, kPORT_MuxAsGpio);   /* PORTE29 (pin 17) is configured as PTE29 */
PORT_SetPinMux(PORTE, PIN31_IDX, kPORT_MuxAsGpio);   /* PORTE31 is configured as PTE31 */
```

**Heads up:** on the board this manual was tested on, green flashed and verified correctly (checksum matched, chip reset cleanly) but was hard to see under normal room light, see Section 17's Developer Notes. Don't assume it failed if nothing seems to happen; check in a dimmer spot before concluding something's wrong.

</details>

<details>
<summary>Full answer: how blue and red already work (click to expand)</summary>

Blue (`PTD5`) is on a different port from red and green (`PTE`), so it needs *both* steps, a clock for port D and a mux line. The `pin_mux.c` you copied in Section 8.0 already has both, which is why blue works the moment you turn Step 3 on:

```c
#define PIN5_IDX 5u   /*!< Pin number for pin 5 in a port */
...
CLOCK_EnableClock(kCLOCK_PortD);   /* Port D Clock Gate Control: Clock enabled (step 1) */
...
PORT_SetPinMux(PORTD, PIN5_IDX, kPORT_MuxAsGpio);   /* PORTD5 is configured as PTD5 (step 2) */
```

Red (`PTE29`) has its own mux line right next to it, and shares port E's clock with green. Blue was confirmed clearly visible on the board this manual was tested on.

</details>

Once you've made your change, rebuild and reflash the same way as before (Section 8, or Section 8.1 if you're using the IDE's debugger).

## 9. Writing and Flashing a UART "Hello World" From Scratch

This is the session's real deliverable: a program that prints your name and your board's own unique ID number to a terminal. You build it the same step-by-step way as Section 8, using `demo_code/02_uart_hello_world_reference/main.c` (4 steps). That file explains each idea as you switch it on, and the numbered steps below cover the parts outside the file (creating the project, getting it onto the board) plus extra detail on each idea. **Project creation (Step 1 below) is also what Section 8.0 sent you here for.** The demo's own `pin_mux.c` is not needed for this one, since it only uses the serial pins the wizard already set up.

**Step-by-step:**

1. In MCUXpresso IDE, create a **new project** using the SDK wizard.

   **The safest way in is the Quickstart Panel's "Create a new C/C++ project..." link**, not the generic **File > New > C/C++ Project** menu. That menu opens a wizard-selection tree with several similarly-named entries under a plain **C/C++** category (`C Project`, `Makefile Project with Existing Code`, etc.), and picking one of those instead of the actual SDK wizard silently gives you a bare Eclipse project with no board support, no device selection, and nothing usable, no error message telling you it's the wrong choice.

   The correct wizard shows **Device Packages / Board / Project Type / Project Options** screens; if you don't see those, cancel and start over via the Quickstart Panel link instead. In that wizard: device = `MKL26Z128VLH4` (this board's actual chip, see Section 4.3), board files = **Default board files**, project type = **C Project**, SDK Debug Console = **UART**. Leave the Components list at its defaults.

   This auto-generates `board.h`, `board.c`, `pin_mux.c`, and `clock_config.c`, the same board-support files every SDK example uses. You do not write these by hand; they're the "which physical pin does what" and "how fast does the chip run" configuration, generated once per board type.
2. Open the generated `main.c` (named after your project, inside `source/`). Depending on your MCUXpresso version, it may already call the three standard init functions every SDK example needs, just possibly under newer names:
   ```c
   BOARD_InitBootPins();         // configures pins per pin_mux.c (Section 4.3's mapping)
   BOARD_InitBootClocks();       // starts the chip running at its normal 48 MHz speed
   BOARD_InitBootPeripherals();
   BOARD_InitDebugConsole();     // sets up UART0 at 115200-8-N-1 and connects it to PRINTF
   ```
   (Older SDK versions, and the step-by-step demo files in `demo_code/`, use `BOARD_InitPins()` / `BOARD_BootClockRUN()` instead. Same job, different generator version. If your `main.c` doesn't have these calls at all, add them yourself, in this order, before anything else in `main()`.) Every project this semester starts main() with some version of these calls. Once you've written this once, you'll recognize the pattern everywhere.
3. Read a real per-chip identifier to use as the "board ID."

   Every MKL26Z128 chip has an 80-bit number burned in at the factory that's unique to that specific physical chip (like a serial number), exposed as three read-only registers: `SIM->UIDMH`, `SIM->UIDML`, `SIM->UIDL` (there's no `UIDH` field on this smaller Kinetis part; that only exists on larger chips in the family). Print the low 32 bits as the board ID:
   ```c
   PRINTF("Member: <your name>\r\n");
   PRINTF("Board ID: %08X\r\n", SIM->UIDL);
   ```
   The point of using this instead of a made-up number: it proves the output is really coming from your specific board and not a copy-pasted screenshot.

   **Use `%08X`, not `%08lX`.** This matters more than it looks. A wizard-created project links against **Redlib** (NXP's own minimal C library), and Redlib's default `PRINTF` has `PRINTF_ADVANCED_ENABLE` off, which silently drops support for the `l` length modifier.

   With `%08lX`, the `l` doesn't get consumed as part of the format specifier, so it's treated as an unrecognized conversion character and `X` leaks out as a plain letter, printing something like `Board ID: lX` with no digits at all, no error, no warning. `SIM->UIDL` is already a 32-bit value and `unsigned long` is the same size as `unsigned int` on this chip anyway, so `%08X` alone prints the exact same result correctly. (Row 13 of Section 14 covers this too.)
4. Build. The output is a `.axf` file (a full executable with debug info, the wizard's name for what other toolchains call an `.elf`), typically under `Debug/`. Two ways to get it onto the board:
   - **IDE debugger (recommended here):** set up a Debug Configuration the same way as Section 8.1, pointing **C/C++ Application** at the `.axf`. Since this is a normal managed-build project, MCUXpresso may auto-generate a working launch config for you, try Debug before manually creating one.
   - **Drag-and-drop:** a wizard project's default post-build steps often skip generating a `.bin`/`.srec`, check your build console for a commented-out `objcopy`/`checksum` line. If so, convert it yourself first: `arm-none-eabi-objcopy -O srec your_project.axf your_project.srec`, then flash that by drag-and-drop, as described in Section 8.
5. Open the serial terminal at 115200-8-N-1 on the board's COM/tty port (macOS/Linux: `ls /dev/tty.usb*` or `/dev/cu.usb*` to find it) **before** resetting the board, not after. `main()` typically prints this once near the top and never again, so if the terminal connects after the last reset, that message already went out unheard and won't repeat until the next reset. Once connected, trigger a fresh reset (the board's physical Reset button is cleanest, since it doesn't disturb the USB/debug connection at all) and confirm the message appears.

**Deliverable:** UART output on the member's own laptop terminal showing their name and their board's unique ID.

---

**Next:** `P0_4_Reference.md` for code structure, sample output, debugging, and the glossary.

---
*IEEE Texas State University Student Branch. Connect. Build. Inspire.*
