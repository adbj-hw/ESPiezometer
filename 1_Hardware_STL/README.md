# ESPiezometer – 3D Printed Parts Package (STL Files)

This directory contains the **3D model files** used to fabricate the enclosure components and labeling elements for the ESPiezometer device.  

---

## Included STL Files

| File | Purpose |
|------|--------|
| `ESPiezometer_case_bottom_part.stl` | Bottom section of the enclosure |
| `ESPiezometer_case_top_part.stl` | Top section of the enclosure |
| `ESPiezometer_speaker_clip_label.stl` | Identification tags for RS485/sensor terminal |
| `ESPiezometer_sw_labels.stl` | Identification tags for BLE and Power switches |

---

## Printing Recommendations

| Parameter | Recommended Value |
|----------|------------------|
| **Printing Material** | PLA (preferred for dimensional stability and ease of use) |
| **Layer Height** | 0.2 mm (standard) |
| **Perimeter Walls (as tested)** | 2 wall loops (~0.8 mm shell thickness with 0.4 mm nozzle) |
| **Optional Reinforcement** | Increase to 3 walls (~1.2 mm shell thickness) for greater rigidity |
| Infill | 20–30% |
|**Supports – Case Top** |  Required only around cutout edges |
| **Supports – Case Bottom & Labels** |  Not required when printed flat on the bed |
| Thread Inserts | M2 × 5 mm for top enclosure / M2 × 4 mm for bottom enclosure |

Before full print production, verify threaded insert fit and adjust temperature or scaling tolerance as required by printer calibration.

---

## License

All STL files in this package are released under the **CERN Open Hardware License – Permissive (CERN-OHL-P v2)**.  
See `LICENSE.txt` included in this folder for full license terms and usage conditions.

---

## Assembly Reference

Mechanical positioning, switch alignment, and label orientation are documented in the **Build Guide** located in `5_Documentation/`.  
These STL files correspond to the enclosure shown in the field test validation photographs and PCB alignment drawings.

---

End of documentation entry for `/1_Hardware_STL/`.
