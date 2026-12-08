# Analog Signal Generator PCB

ECE 445L, Oct 2026. KiCad schematic and board for an MSPM0G3507 mixed-signal board.

- AD5541 16-bit SPI DAC → AD823 op-amp buffer for the analog output
- LM4041 voltage reference
- LP2950-3.3 LDO, runs from 5 V USB or a 3.7 V battery
- ST7735 LCD, mode buttons, status LEDs, and a test-point header for a logic analyzer

Open `kicad/Lab6.kicad_pro` in KiCad 9 or newer. Schematic PDF: [`assets/schematics/siggen-schematic.pdf`](../../assets/schematics/siggen-schematic.pdf).
