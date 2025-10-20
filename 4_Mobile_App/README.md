# ESPiezometer Mobile Application Package

This directory contains the mobile application developed for use with the ESPiezometer device.  
It enables **BLE data reception**, **live visualization**, and **CSV export with timestamp and GPS tagging** for field documentation purposes.

---

## Included Files

| File | Purpose |
|------|--------|
| `ESPiezometer_APP.apk` | Compiled Android application, ready for installation on any compatible device |
| `ESPiezometer_MITAI_Project.aia` | Source file for MIT App Inventor (for modification or translation) |
| `LICENSE.txt` | GNU GPLv3 — License governing the app and its source |
| `README.md` | This documentation file |

---

## Installation

1. Transfer `ESPiezometer_APP.apk` to an Android device.
2. Enable installation from external sources (if prompted).
3. Install by opening the APK file.
4. Pair with the ESPiezometer via BLE using the app's device scan function.

No Google Play Store installation is required.

---

## Development and Modification

The application is developed using **MIT App Inventor**.  
To modify or extend the app:

1. Go to **https://appinventor.mit.edu/**
2. Import the file `ESPiezometer_MITAI_Project.aia`
3. Edit interface, language, or data processing logic as needed.
4. Rebuild APK through the App Inventor build system.

This workflow allows **non-Android developers** to audit and modify the application with minimal tooling.

---

## License

This application (both APK and `.aia` source) is released under the **GNU GPLv3 license**.  
Any redistribution or modified versions must remain under the **same open-source license** to maintain software transparency and reproducibility.

---

End of documentation entry for `/4_Mobile_App/ESPiezometer App Package`
