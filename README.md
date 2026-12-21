A flight controller for a drone, with support for 2 servo motors, based on the Hack Club blueprint guide found here:
https://blueprint.hackclub.com/starter-projects/flightcontroller

I used KiCad, from which I used easyeda2kicad in order to get the footprints and schematic symbols, credited here:

https://github.com/uPesy/easyeda2kicad.py

It uses the STM32F722RET6 as the main brains. Other components include the ICM-45686 as the IMU, the BQ25883RGER as the battery charger, and the BMP 580 as the pressure sensor. Other chips are used for voltage control.


Use orca.kicad, not orca_backup. That is the old version of this commit with large amounts of errors and a non-functioning board.

Schematics:
<img width="389" height="260" alt="Screenshot 2026-11-08 155603" src="https://github.com/user-attachments/assets/ecfa9dda-d11c-454f-a556-0ccd3f4a67ee" />

PCB:
<img width="529" height="516" alt="Screenshot 2026-11-08 155536" src="https://github.com/user-attachments/assets/2982ffb6-047f-40fd-915a-0346d879a6a5" />

3D Board render:
<img width="763" height="565" alt="Screenshot 2026-11-08 155528" src="https://github.com/user-attachments/assets/902bca88-2737-4773-ac59-074b62667fde" />

BOM:
|Item                    |Qty|Supplier|Cost/item|Total Cost|link                                                                              |
|------------------------|---|--------|---------|----------|----------------------------------------------------------------------------------|
|USB-C 16 pin            |1  |LCSC    |$1.44    |$1.44     |https://www.lcsc.com/product-detail/C2765186.html?s_z=n_q_C2765186%2520USB-C      |
|C49441431 MicroSD       |1  |LCSC    |$0.44    |$0.44     |https://www.lcsc.com/product-detail/C49441431.html?s_z=n_q_C49441431%2520MicroSD  |
|C109322 TPS63070        |1  |LCSC    |$1.24    |$1.24     |https://www.lcsc.com/product-detail/C109322.html?s_z=n_q_C109322%2520TPS63070     |
|C5185863 LMR51430       |1  |LCSC    |$0.79    |$0.79     |https://www.lcsc.com/product-detail/C5185863.html?s_z=n_q_C5185863%2520LMR51430   |
|C544362 BQ25883         |1  |LCSC    |$4.26    |$4.26     |https://www.lcsc.com/product-detail/C544362.html?s_z=n_q_C544362%2520BQ25883      |
|C118207 STM32F722RET6   |1  |LCSC    |$11.29   |$11.29    |https://www.lcsc.com/product-detail/C118207.html?s_z=n_q_C118207%2520STM32F722RET6|
|C22459454 ICM-45686     |1  |LCSC    |$10.31   |$10.31    |https://www.lcsc.com/product-detail/C22459454.html?s_z=n_q_C22459454%2520ICM-45686|
|C22391138 BMP580        |1  |LCSC    |$1.21    |$1.21     |https://www.lcsc.com/product-detail/C22391138.html?s_z=n_q_C22391138%2520BMP580   |
|C2681587 5.8-ZSGT       |2  |LCSC    |$0.48    |$0.96     |https://www.lcsc.com/product-detail/C2681587.html?s_z=n_q_p_C2681587%25205.8-ZSGT |
|C7417180 1.5uH          |1  |LCSC    |$5.50    |$5.50     |https://www.lcsc.com/product-detail/C7417180.html?s_z=n_q_C7417180%25201.5uH      |
|C380178 5.6uH           |1  |LCSC    |$0.57    |$0.57     |https://www.lcsc.com/product-detail/C380178.html?s_z=n_q_C380178%25205.6uH        |
|C1857257 KC2520Z        |1  |LCSC    |$3.00    |$3.00     |https://www.lcsc.com/product-detail/C1857257.html?s_z=n_q_p_C1857257%2520KC2520Z  |
|PCB                     |1  |JLCPCB  |$9.20    |$9.20     |https://jlcpcb.com/                                                               |
|Estimated total shipping|1  |        |         |$9.45     |                                                                                  |
