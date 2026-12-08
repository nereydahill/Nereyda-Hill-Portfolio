# Battle Blast – Multiplayer IR Shooting Game

ECE 445L final project, Nov–Dec 2026. Team: Jose Ramirez, Roy Monsivais, Noe Pena, and me.

Players shoot handheld blasters at a board of IR targets. The blaster sends a coded 38 kHz IR burst, the targets figure out which player hit them, and the main board keeps score and plays sound. Everything runs on TI MSPM0G3507 microcontrollers.

## My part

**IR receiver firmware** ([`firmware/IRReceiver.c`](firmware/IRReceiver.c))
- Times every edge from the TSOP38238 receiver with a hardware timer (80 MHz bus clock)
- Decodes a leader burst, 2 player-ID bits, and a parity bit with a small state machine
- When the signal is weak, the TSOP shortens the burst and the gap after it gets longer by the same amount. So I decode each bit from burst + gap, which stays nearly constant, instead of from the gap alone. This made hits register a lot more reliably at distance.
- Counts good and bad packets and keeps a debug buffer of pulse widths for tuning in the debugger

**Enclosures** ([`cad/`](cad/))
- Measured the finished boards and designed everything to fit them
- Two-piece blaster shell and trigger slider (SolidWorks, plus STEP and STL)
- Controller case lid and bottom, and the targets
- All 3D-printed

**Integration and testing**
- Put the system together, ran the firmware on the hardware, and tested and debugged it until the blasters, targets, and scoreboard worked together

## Team hardware

The blaster PCB and main game board were designed by my teammates in KiCad (schematics in [`../../assets/schematics/`](../../assets/schematics/)): 16 MHz crystal, LDO regulator, MOSFET-driven TSAL6100 IR LED, LM4890 speaker amp, and 8 TSOP38238 targets multiplexed through CD74HC4067 analog muxes.
