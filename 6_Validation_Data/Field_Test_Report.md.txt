# ESPiezometer – Field Test and Validation Report  
**Version:** 1.0  
**Author:** Armando Blanco (2025)  
**License:** Documentation released under CC BY 4.0

---

## 1. Objective of the Field Test

The objective of this validation was to confirm correct operation of the ESPiezometer in a **real field deployment scenario**, including:

- RS485 communication stability with a commercial piezometric probe.
- BLE telemetry reliability under outdoor conditions.
- OLED readability in field lighting conditions.
- Verification and validation of **raw vs. temperature-compensated water level values**.
- Detection of potential installation errors before permanent probe deployment.

---

## 2. Test Location and Environmental Conditions

| Parameter | Description |
|----------|------------|
| Test site | *Groundwater observation well 32, operated by the Comisión Nacional del Agua (National Water Commission, CONAGUA), in Durango, Mexico * |
| Date of test | *September 23, 2025* |
| Start time | *08:51:01 a.m.* |
| End time | *09:57:49 a.m.* |
| Field notes | *Static water level measured at 20.52 m with the Equipozo™ Model SEP150 level probe* |

---

## 3. Hardware Configuration Used

- ESPiezometer device, firmware version **v1.0.0**
- RS485 piezometric probe model: *WNK805/8010-T*
- Cable length between device and sensor: *200 m*
- Android mobile with ESPiezometer App installed for BLE data logging

Reference photo: 5_Documentation/ESPiezometer_Assembled_Device_Front_View

---

## 4. Procedure

1. The probe was connected to the ESPiezometer and then turned on. 
2. RS485 communication between both devices was confirmed via the OLED screen.
3. BLE was enabled and paired with Android App.
4. Real-time readings were observed on OLED and cross-checked via mobile application.
5. The static water level was measured for reference with the Equipozo™ water probe.
6. The sensor was submerged in the well and measurements were taken every 10 m between 30 and 90 m with the ESPiezometer App.
7. This procedure was repeated three times.
8. CSV log was exported from the mobile device.

---

## 5. Observations and Results

| Parameter | Observed Behavior |
|----------|------------------|
| RS485 response time | Stable |
| BLE notification stability | Continuous |
| OLED visibility in field | Sunlight readable / reflective issues, may require some hand shading |
| Power performance | 3.7v 2000 mA, supply stable under test time |

`Validation_Data_Raw.csv` included in this repository.

---

## 6. Video / Media Reference


| Media | Link or File Reference |
|------|-----------------------|
| ESPiezometer_Field_Test_1_Static_Level | *https://doi.org/10.5281/zenodo.17380768* |
| ESPiezometer_Field_Test_2_Sensor_Deployment | *https://doi.org/10.5281/zenodo.17380768* |
| Field setup | `ESPiezometer_Field_Setup_Schematic.pdf` |


---

## 7. Conclusion

This field test confirms that the **ESPiezometer successfully performed live diagnostic reading and BLE transmission**, validating its use as a **pre-deployment verification and validation tool** for groundwater sensors.


---

End of `Field_Test_Report.md`
