## 4 Application hints

Figure 5. LIS3MDL electrical connections

![Image](datasheet/LIS3MDLTR_artifacts/image_000020_863710eef6c9058faa1b1f417d67372ed16dc0554f7b2f036e4a850f527108b0.png)

## 4.1 External capacitors

The LIS3MDL requires one external capacitor (C 1  = 100 nF) connected between pin 4 and GND.

The device core power supply line (Vdd) needs one high-frequency decoupling capacitor (C 3  = 100 nF, ceramic) as near as possible to the supply pin, and a low-frequency electrolytic capacitor (C 2  = 1 μ F) . All the voltage and ground supplies must be present at the same time to have proper behavior of the IC (refer to Figure 5 ).

The functionality of the device and the measured magnetic field data is selectable and accessible through the I 2 C / SPI interfaces.

The functions, the threshold and the timing of the interrupt pin (INT) can be completely programmed by the user through the I 2 C / SPI interfaces.

When I 2 C or 3-wire SPI is used, the SDO/SA1 pin must be connected to Vdd\_IO or GND.

## 4.2 Soldering information

The LGA package is compliant with the ECOPACK ® , RoHS and 'Green' standard. It is qualified for soldering heat resistance according to JEDEC J-STD-020.

Land pattern and soldering recommendations are available at www.st.com.

![Image](datasheet/LIS3MDLTR_artifacts/image_000021_80c79a47b0b4507ff9d4fdf3fc76971e80257ec08ce6c4f302c803034db9e360.png)

## 4.3 High-current wiring effects

High current in wiring and printed circuit traces can cause errors in magnetic field measurements for compassing.

Conductor-generated magnetic fields will add to the Earth's magnetic field, causing errors in compass heading computation.

Keep currents higher than 10 mA a few millimeters away from the sensor IC.

![Image](datasheet/LIS3MDLTR_artifacts/image_000022_3b47d4433e8db385a9755a1d0fb485a63e9aca249151d19cf6c3d792292d3a92.png)

