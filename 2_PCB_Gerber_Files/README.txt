# ESPiezometer – PCB Design and Gerber Files

**Version:** 1.0  
**Author:** Armando Blanco (2025)  
**License:** CERN Open Hardware License – Weakly Reciprocal Variant **CERN-OHL-W v2**

This directory contains the **KiCad design source** and **Gerber fabrication outputs** for the ESPiezometer PCB.  
These files allow users to **manufacture, modify, or audit the PCB design**, complying with open hardware documentation standards.

---

## Included Files

| File / Directory | Purpose |
|-----------------|--------|
| `ESPiezometer.kicad_sch` | KiCad schematic — full reference for wiring and debugging |
| `ESPiezometer.kicad_pcb` | KiCad PCB layout — editable design source |
| `/Gerber/` | Generated Gerber files, ready for direct PCB fabrication |
| Drill files | Included within Gerber output set |

The Gerber files are formatted for compatibility with common PCB manufacturers such as **JLCPCB, PCBWay, OSHPark**, or similar fabrication services.

---

## License Notice

The PCB design files in this directory are released under the **CERN-OHL-W v2** hardware license.  
You are permitted to **fabricate, modify, and redistribute** this PCB, provided that:

- Any distributed **modified versions must clearly indicate changes made**.
- **Source files must remain available** to future users (weak reciprocity requirement).
- Attribution to the original project (**ESPiezometer**) must be preserved.

The full license text is included in `LICENSE.txt`.

---

## Reference

- The **3D enclosure STL files** are located in `/1_Hardware_STL/` under **CERN-OHL-P v2**.
- The **firmware** is located in `/3_Firmware/` under **GPLv3**.
- For connector orientation, switch labeling, and peripheral alignment, refer to the **Build Instructions PDF** in `/5_Documentation/`.

---

End of documentation entry for `/2_PCB_Gerber_Files/`.
