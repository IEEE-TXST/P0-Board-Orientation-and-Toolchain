/* ==========================================================================
 *  P0: UART "HELLO WORLD", A STEP-BY-STEP LADDER
 * ==========================================================================
 *
 *  This file starts almost empty on purpose. The code for each step is
 *  already here, but turned OFF (commented out). You switch it on one step
 *  at a time, run it on the board, and see what changed.
 *
 *  BEFORE YOU START: SET UP YOUR PROJECT (2 quick steps)
 *
 *    1. Create a new project with the SDK wizard. The P0 manual, Section 9,
 *       Step 1, shows exactly how.
 *    2. Paste this whole file over the contents of your project's main
 *       source file.
 *
 *    Keep the pin_mux.c the wizard made. This demo only uses the serial
 *    pins, which it already sets up.
 *
 *  HOW TO USE THIS FILE
 *
 *    1. Read the STEP 1 box below. It explains the idea in plain words.
 *    2. Select ALL the grey "//" code lines under it (the whole block).
 *    3. Press  Cmd + /  (Mac)  or  Ctrl + /  (Windows)  to turn them ON.
 *    4. Build, flash, and watch the terminal.
 *    5. Do the "TRY IT" exercise, then move on to the next STEP.
 *
 *  Do the steps IN ORDER. Each step is one self-contained block, so after
 *  you turn on a step the program always builds and runs with no errors.
 *  Each box has a "NEEDS" line telling you which earlier steps must be on.
 *
 *  THE ONE RULE
 *
 *    Text inside  / * ... * /  boxes is explanation. Leave it alone.
 *    Lines starting with  //  are code that is switched off. Those are the
 *    only lines you ever turn on.
 * ========================================================================== */


/* --------------------------------------------------------------------------
 *  INCLUDES (already on, nothing to do)
 *
 *  An "include" pulls in a header file so this program knows the names of
 *  the functions it is about to use. Think of it as importing a library.
 *
 *    board.h                 : the board itself
 *    pin_mux.h               : choosing what each physical pin does
 *    clock_config.h          : setting up the chip's clock
 *    fsl_debug_console.h     : PRINTF(), to send text to your computer
 *    fsl_device_registers.h  : the names of the chip's own registers, like
 *                              SIM, which we read in STEP 3
 * -------------------------------------------------------------------------- */

#include "board.h"
#include "pin_mux.h"
#include "clock_config.h"
#include "fsl_debug_console.h"
#include "fsl_device_registers.h"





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
     *    running first. If the console is not set up, PRINTF() below
     *    produces nothing at all.
     *
     *  NEEDS: nothing. Safe to flash right away.
     *
     *  TRY IT
     *    Turn the three lines on, build, and flash. Nothing visible happens
     *    yet, and that is correct. You only proved the toolchain works.
     *
     *  NEXT: go to STEP 2.
     * ==================================================================== */

    //BOARD_InitPins();
    //BOARD_BootClockRUN();
    //BOARD_InitDebugConsole();





    /* ======================================================================
     *  STEP 2: PRINT YOUR NAME
     *
     *  CONCEPT
     *    PRINTF() sends text from the chip, down the USB cable, to a
     *    terminal on your computer. Putting your name in the output is
     *    useful once several boards sit side by side: you can tell whose
     *    board is talking.
     *
     *    "\r\n" at the end means "return to the start, then go down a
     *    line", like pressing Enter on a typewriter.
     *
     *  NEEDS: STEP 1 already turned on. Safe to flash right away.
     *
     *  TRY IT
     *    Turn this line on. Replace  <your name here>  with your real
     *    name, build, flash, and open the terminal. You should see your
     *    name appear.
     *
     *  NEXT: go to STEP 3.
     * ==================================================================== */

    //PRINTF("Member: <your name here>\r\n");





    /* ======================================================================
     *  STEP 3: READ SOMETHING FROM THE CHIP ITSELF
     *
     *  CONCEPT
     *    So far you have only WRITTEN things out. Here you READ. Every
     *    KL26Z chip has a unique serial number burned in at the factory,
     *    like a fingerprint. No two chips share one. It is stored in
     *    registers (small memory locations built into the chip) inside a
     *    block called SIM.
     *
     *    SIM->UIDL means "the register called UIDL, inside SIM". The arrow
     *    "->" is how C reaches a field inside something. UIDL holds 32 bits
     *    of the ID.
     *
     *    The "%08X" inside the quotes is a placeholder: "print the value
     *    that follows as 8 hex digits, padded with zeros". The value goes
     *    in after the comma.
     *
     *    Careful: write %08X, NOT %08lX. In this project's setup, the "l"
     *    gets silently dropped and you see garbage like "lX" with no
     *    warning at all. On this chip, plain %08X prints the right value.
     *
     *  NEEDS: STEPS 1 and 2 already turned on. Safe to flash right away.
     *
     *  TRY IT
     *    Turn this line on, build, flash. You should see an 8 digit hex
     *    number. Now unplug the board, plug in a different team's board,
     *    and flash the same code. Is the number different?
     *
     *  NEXT: go to STEP 4.
     * ==================================================================== */

    //PRINTF("Board ID: %08X\r\n", SIM->UIDL);





    /* ======================================================================
     *  STEP 4: MAKE THE PROGRAM STOP CLEANLY
     *
     *  CONCEPT
     *    A program on your laptop ends and hands control back to the
     *    operating system. A chip has no operating system. If main()
     *    simply ended, the chip could run into whatever happens to sit
     *    next in memory. So we park it in a loop that does nothing,
     *    forever. An empty  while (1) { }  is the simplest correct way to
     *    stop.
     *
     *  NEEDS: STEPS 1 to 3 already turned on. Safe to flash right away.
     *
     *  TRY IT
     *    Turn this on, build, flash. The output looks the same as before,
     *    and that is the point: the program is now parked safely.
     *
     *  NEXT: go to the exercises below.
     * ==================================================================== */

    //while (1)
    //{
    //}

}





/* ==========================================================================
 *  EXERCISES
 *
 *  1. Print the other two ID registers too. The full ID is 96 bits wide
 *     (three registers). Add these two lines after the "Board ID" line in
 *     STEP 3, using the same %08X pattern:
 *
 *       SIM->UIDMH    (top part)
 *       SIM->UIDML    (middle part)
 *
 *     Now you have the chip's complete fingerprint.
 *
 *  2. Print the ID in decimal instead of hex. Change %08X to %u. Which is
 *     easier to compare against the other boards?
 *
 *  3. Challenge: print your name and ID on ONE line, like
 *       Member: Sam  ID: 1A2B3C4D
 *     by combining the two PRINTF calls into one.
 *
 *  WHERE TO GO NEXT
 *    P1, Sensor Dashboard. You will take the same START-UP pattern from
 *    STEP 1 and add real hardware: buttons, a PWM-dimmed LED, an ADC, and
 *    an accelerometer.
 * ========================================================================== */
