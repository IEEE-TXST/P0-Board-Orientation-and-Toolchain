/*
 * Copyright (c) 2015, Freescale Semiconductor, Inc.
 * Copyright 2016-2017 NXP
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * o Redistributions of source code must retain the above copyright notice, this list
 *   of conditions and the following disclaimer.
 *
 * o Redistributions in binary form must reproduce the above copyright notice, this
 *   list of conditions and the following disclaimer in the documentation and/or
 *   other materials provided with the distribution.
 *
 * o Neither the name of the copyright holder nor the names of its
 *   contributors may be used to endorse or promote products derived from this
 *   software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */


/* ==========================================================================
 *  P0: LED BLINK, A STEP-BY-STEP LADDER
 * ==========================================================================
 *
 *  This file starts almost empty on purpose. The code for each step is
 *  already here, but turned OFF (commented out). You switch it on one step
 *  at a time, run it on the board, and see what changed.
 *
 *  BEFORE YOU START: SET UP YOUR PROJECT (3 quick steps)
 *
 *    1. Create a new project with the SDK wizard. The P0 manual, Section 9,
 *       Step 1, shows exactly how.
 *    2. Paste this whole file over the contents of your project's main
 *       source file.
 *    3. Replace your project's pin_mux.c with the pin_mux.c that sits next
 *       to this file. It tells the chip which pins are the LED, the button
 *       and so on. Forget it and the program still builds and runs, but
 *       the LED or button does nothing, with no error message at all.
 *
 *  HOW TO USE THIS FILE
 *
 *    1. Read the STEP 1 box below. It explains the idea in plain words.
 *    2. Select ALL the grey "//" code lines under it (the whole block).
 *    3. Press  Cmd + /  (Mac)  or  Ctrl + /  (Windows)  to turn them ON.
 *    4. Build, flash, and watch the board and the terminal.
 *    5. Do the "TRY IT" exercise, then move on to the next STEP.
 *
 *  Do the steps IN ORDER, 1, 2, 3, 4. Each step is one self-contained
 *  block, so after you turn on a step the program always builds and runs
 *  with no errors. Each box has a "NEEDS" line telling you which earlier
 *  steps must already be on.
 *
 *  THE ONE RULE
 *
 *    Text inside  / * ... * /  boxes is explanation. Leave it alone.
 *    Lines starting with  //  are code that is switched off. Those are the
 *    only lines you ever turn on.
 *
 *  If you get stuck, the manual (docs/P0_3_Setup_and_Walkthrough.md) has the
 *  long version. You should not need it for this file.
 * ========================================================================== */


/* --------------------------------------------------------------------------
 *  INCLUDES (already on, nothing to do)
 *
 *  An "include" pulls in a header file so this program knows the names of
 *  the functions it is about to use. Think of it as importing a library.
 *
 *    board.h             : the board itself (which pin is the red LED, etc.)
 *    fsl_debug_console.h : PRINTF(), so we can send text to your computer
 *    fsl_gpio.h          : GPIO_PinInit(), GPIO_TogglePinsOutput(), etc.
 *    clock_config.h      : setting up the chip's clock
 *    pin_mux.h           : choosing what each physical pin does
 * -------------------------------------------------------------------------- */

#include "board.h"
#include "fsl_debug_console.h"
#include "fsl_gpio.h"

#include "clock_config.h"
#include "pin_mux.h"





int main(void)
{

    /* ======================================================================
     *  STEP 1: WAKE UP THE BOARD
     *
     *  CONCEPT
     *    When a chip powers on, it is in a plain default state. Before you
     *    can use anything, three setup calls must run once, in this order:
     *
     *      BOARD_InitPins()          decide what each pin does
     *      BOARD_BootClockRUN()      start the clock (the chip's heartbeat)
     *      BOARD_InitDebugConsole()  open the serial line to your computer
     *
     *    The order is not random. The serial line needs the clock to be
     *    running first. Almost every program in this whole series begins
     *    with exactly these three lines.
     *
     *  TRY IT
     *    Turn the three lines on, build, and flash. Nothing visible will
     *    happen yet, and that is correct. You only proved that your whole
     *    toolchain works: write, build, flash, run.
     *
     *  TRY THIS TOO
     *    Swap the order of BOARD_BootClockRUN() and
     *    BOARD_InitDebugConsole(). Do you still get a clean build? We will
     *    find out in STEP 2 whether the terminal still works.
     *    (Put them back in the right order afterward.)
     *
     *  NEXT: go to STEP 2.
     * ==================================================================== */

    //BOARD_InitPins();
    //BOARD_BootClockRUN();
    //BOARD_InitDebugConsole();





    /* ======================================================================
     *  STEP 2: SAY HELLO TO YOUR COMPUTER
     *
     *  CONCEPT
     *    PRINTF() sends text from the chip, down the USB cable, to a
     *    terminal program on your computer. It is how a chip with no screen
     *    can talk to you. You will use it constantly to see what your code
     *    is doing.
     *
     *    The "\r\n" at the end of a line means "return to the start, then go
     *    down a line", like pressing Enter on a typewriter.
     *
     *    This also gives you a handy way to debug. If the text appears but
     *    the LED does not blink, your toolchain is fine and the bug is in
     *    the LED code. If nothing appears, check STEP 1 and your terminal
     *    settings first.
     *
     *  NEEDS: STEP 1 already turned on (PRINTF only works after the console
     *  is set up). Safe to flash right away.
     *
     *  TRY IT
     *    Turn these two lines on, then build, flash, and open the terminal.
     *    Change the words inside the quotes to your own message and run it
     *    again. Seeing your own text arrive proves you control the chip.
     *
     *  NEXT: go to STEP 3.
     * ==================================================================== */

    //PRINTF("\r\n GPIO Driver example\r\n");
    //PRINTF("\r\n The LED is taking turns to shine.\r\n");





    /* ======================================================================
     *  STEP 3: TURN THE LED PIN INTO AN OUTPUT
     *
     *  CONCEPT
     *    A GPIO pin ("general purpose input/output") can either READ a
     *    voltage (input, like a button) or DRIVE a voltage (output, like an
     *    LED). We have to say which one we want.
     *
     *    The first block below only DESCRIBES what we want, in a small
     *    structure called led_config:
     *
     *      kGPIO_DigitalOutput   this pin drives a voltage out
     *      0                     and starts at 0 volts (low)
     *
     *    That description is just sitting in memory and has done nothing to
     *    the chip yet. The second line, GPIO_PinInit(), is the one that
     *    actually writes it into the chip's hardware. Only after that call
     *    is the pin really an output.
     *
     *    Fun fact: on this board the LED lights up when the pin goes LOW.
     *    So starting at 0 means the LED turns on as soon as this runs.
     *
     *    The two #define lines at the top of the block give a short nickname
     *    to the LED color we want (the board has one RGB LED, and each color
     *    has its own pin). The rest of the program only uses the nickname, so
     *    changing color later is a two-line edit in one place.
     *
     *  NEEDS: STEP 1 and STEP 2 already turned on. Safe to flash right away.
     *
     *  TRY IT
     *    Turn this whole block on, build, and flash. The LED should light up
     *    and stay solid. It is not blinking yet. Now change that 0 to a 1,
     *    flash again, and see what happens. What does that tell you about how
     *    the LED is wired?
     *
     *  NEXT: go to STEP 4.
     * ==================================================================== */

    //#define BOARD_LED_GPIO BOARD_LED_BLUE_GPIO
    //#define BOARD_LED_GPIO_PIN BOARD_LED_BLUE_GPIO_PIN

    //gpio_pin_config_t led_config = {
    //    kGPIO_DigitalOutput, 0,
    //};

    //GPIO_PinInit(BOARD_LED_GPIO, BOARD_LED_GPIO_PIN, &led_config);





    /* ======================================================================
     *  STEP 4: MAKE IT BLINK
     *
     *  CONCEPT
     *    while (1) means "repeat forever". Embedded programs never finish
     *    the way a program on your laptop does. There is no operating
     *    system waiting to take control back, so the chip simply keeps
     *    running whatever is in its memory until you remove power.
     *
     *    Inside the loop we do two things over and over:
     *
     *      the "for" loop            wait a moment (a "busy-wait")
     *      GPIO_TogglePinsOutput()   flip the pin: high becomes low, and
     *                                low becomes high
     *
     *    Why wait? The chip runs millions of instructions per second. Flip
     *    the LED with nothing in between and it flickers far too fast to
     *    see, so it just looks dim. The "for" loop wastes time by counting
     *    to a big number and doing nothing (NOP means "no operation").
     *
     *    The word "volatile" matters. It tells the compiler "do not be
     *    clever, this variable really is used". Without it, the compiler may
     *    notice the loop does nothing useful and delete it, and then there
     *    is no delay. Wasting time like this is fine for a first demo. In P1
     *    you will learn the proper way, using a hardware timer.
     *
     *    "1u << BOARD_LED_GPIO_PIN" builds a number where only our pin's
     *    bit is a 1. The chip's registers are groups of 32 switches, one
     *    per pin, and this picks out just the one we want.
     *
     *    This shape, "set up once, then loop forever", is called a
     *    superloop. Nearly every program in P1 to P4 is built this way.
     *
     *  NEEDS: STEPS 1, 2 and 3 already turned on. Safe to flash right away.
     *
     *  TRY IT
     *    Turn this whole block on, build, and flash. The LED should now
     *    blink.
     *
     *  NEXT: go to STEP 5.
     * ==================================================================== */

    //while (1)
    //{
    //    volatile uint32_t i = 0;
    //
    //    for (i = 0; i < 800000; ++i)
    //    {
    //        __asm("NOP");
    //    }
    //
    //    GPIO_TogglePinsOutput(BOARD_LED_GPIO, 1u << BOARD_LED_GPIO_PIN);
    //}

}





/* ==========================================================================
 *  STEP 5: CHANGE THE SPEED
 *
 *  CONCEPT
 *    The blink speed comes from one number: the 800000 in the "for" loop
 *    from STEP 4. That is how many times it counts before the LED flips.
 *    A bigger number means a longer wait, so a slower blink.
 *
 *  TRY IT
 *    1. Change 800000 to 200000. Flash. Is it faster or slower?
 *    2. Change it to 3000000. Flash. Now what?
 *    3. Keep making it smaller. At some point the LED stops looking like it
 *       blinks and just looks dim and steady. That happens because your eye
 *       cannot follow flicker faster than roughly 30 to 60 times a second.
 *       Find roughly where that happens on your board.
 *
 *  NEXT: go to STEP 6.
 * ========================================================================== */





/* ==========================================================================
 *  STEP 6: CHANGE THE COLOR
 *
 *  CONCEPT
 *    Remember the two #define lines from STEP 3? They are the only place
 *    that names the color. Change them and the whole program changes color,
 *    without touching any other line.
 *
 *  TRY IT
 *    1. Change BOARD_LED_BLUE_GPIO to BOARD_LED_RED_GPIO, and
 *       BOARD_LED_BLUE_GPIO_PIN to BOARD_LED_RED_GPIO_PIN. Flash. Red works
 *       straight away, because the pin_mux.c you copied already sets up
 *       the red LED's pin.
 *    2. Challenge: can you make the LED blink twice as fast on red than it
 *       did on blue, by changing just one number?
 *    3. Harder: try GREEN (BOARD_LED_GREEN_GPIO and ..._PIN). Flash. Nothing
 *       happens, and that is NOT a mistake in your code. The green LED's
 *       pin (PTE31) has not been told to act as a plain on/off pin yet.
 *       The pin_mux.c file only sets that up for red and blue. Open
 *       pin_mux.c, find the line for PTE29 (red), and add the matching
 *       line for PTE31. The P0 manual, Section 8.2, has hints if you get
 *       stuck.
 *
 *  NEXT: go to STEP 7.
 * ========================================================================== */





/* ==========================================================================
 *  STEP 7: WHERE TO GO NEXT
 *
 *  You just did the same loop every embedded engineer does on a new board:
 *  set up, configure a pin, loop forever. You now know what each piece is
 *  for and what happens when you change it.
 *
 *  FOR EXTRA PRACTICE
 *    Look up GPIO_SetPinsOutput() and GPIO_ClearPinsOutput() in fsl_gpio.h
 *    (remember: on this board, LOW means the LED is ON). Can you rewrite the
 *    loop to turn the LED on, delay, turn it off, delay, using those two
 *    instead of toggle? Try making it stay on longer than it stays off, so
 *    it blinks like a heartbeat.
 *
 *  NEXT PROJECT STEP
 *    Open 02_uart_hello_world_reference. It uses the same STEP 1 setup, but
 *    instead of writing to a pin it READS something from the chip itself:
 *    that chip's own unique serial number.
 * ========================================================================== */
