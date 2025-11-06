# NXP Application Code Hub
[<img src="https://mcuxpresso.nxp.com/static/icon/nxp-logo-color.svg" width="100"/>](https://www.nxp.com)

## BLE Throughput measurement using RT1170 EVKB+ IW612
This application demonstrates BLE Throughput measurement on RT1170 using wireless module IW612.<br />

#### Boards: MIMXRT1170-EVKB
#### Categories: Wireless Connectivity
#### Peripherals: UART
#### Toolchains: MCUXpresso IDE

## Table of Contents
1. [Software](#step1)
2. [Hardware](#step2)
3. [Setup](#step3)
4. [Results](#step4)
5. [FAQs](#step5) 
6. [Support](#step6)
7. [Release Notes](#step7)

## 1. Software<a name="step1"></a>
- [MCUXpresso 11.10.0 or newer.](https://nxp.com/mcuxpresso)
- [MCUXpresso for VScode 1.5.61 or newer](https://www.nxp.com/products/processors-and-microcontrollers/arm-microcontrollers/general-purpose-mcus/lpc800-arm-cortex-m0-plus-/mcuxpresso-for-visual-studio-code:MCUXPRESSO-VSC?cid=wechat_iot_303216)
- [SDK Version 2.16.100 for MIMXRT1170-EVKB.](https://mcuxpresso.nxp.com/en/select)

## 2. Hardware<a name="step2"></a>
- [MIMXRT1170-EVKB](https://www.nxp.com/design/design-center/development-boards-and-designs/i-mx-evaluation-and-development-boards/i-mx-rt1170-evaluation-kit:MIMXRT1170-EVKB)   
![](images/MIMXRT1170-EVKB-TOP-IMG.png)
- [WIFI IW612 BOARD MURATA 2EL M2](https://www.nxp.com/products/IW612)   

![](images/iw612_m2_2el.png)

## 3. Setup<a name="step3"></a>

### 3.1 Import Example
1. Open MCUXpresso IDE, in the Quick Start Panel, choose Import from Application Code Hub   

![](images/import_project_1.png)

2. Enter the demo name in the search bar.

![](images/import_project_2.png)

3. Click Copy GitHub link, MCUXpresso IDE will automatically retrieve project attributes, then click Next>.

![](images/import_project_3.png)

4. Select main branch and then click Next>, Select the MCUXpresso project, click Finish button to complete import.

![](images/import_project_4.png)

### 3.2 Build and flash
1. Connect the WIFI IW612 BOARD MURATA 2EL M2 module.  
2. Connect a USB cable between the PC host and the Debug USB port on the target board.

![](images/RT1170_USB_debug.png)

3. Open a serial terminal with the following settings:
    - 115200 baud rate
    - 8 data bits
    - No parity
    - One stop bit
    - No flow control 
4. Build the application.

 ![](images/Build_button.png)


5. Flash the program to the target board.

 ![](images/Debug_button.png)


6. Press the reset button.

### 3.3 Running the demo
1. Application Start-up

    Upon powering on, the application initializes and begins advertising custom GATT service(UUID: 0x1AA1).
    
    Console output:
    
    ![](images/debug_console.jpg)

2. Device Connection

    Use a BLE-compatible device (Android/iOS) to scan for nearby BLE peripherals.
    Select and connect to the advertised custom GATT service or serach by name "BLE_Throughput_Demo".
    
    ![](images/Inital_step_1.png)
    
    Note: To change the advertising name, update the string assigned to CONFIG_BT_DEVICE_NAME in source/app_bluetooth_config.h.
    


3. Discover GATT Services

    Once connected, use the BLE scanner app to discover available GATT services and their characteristics.


4. Set MTU to 517

    After establishing the connection, update the MTU to 517 using the BLE scanner application or an appropriate API. This is mandatory to ensure the application operates correctly and achieves the expected throughput.
    Failure to set the MTU may result in zero frames and throughput readings, as shown in the Results section.
    
    ![](images/request_mtu_step_2.png)
    
    ![](images/setting_mtu_step_3.png)
    
   Note: Do change "Ser Preferred PHY" to 1M PHY or 2M PHY to observe the difference of throughput with different PHY level.
    
    ![](images/set_preferred_phy.jpg)
    
    ![](images/set_phy_3.jpg)


5. Subscribe to Notifications

    Subscribe to notifications for a characteristic (UUID 0xAABB).
    With notifications enabled and the MTU set, the connected peer will start receiving periodic updates from the custom characteristic.
    Observe the real-time frames and throughput updates in the serial console output..
    
    ![](images/notify_step_4.png)
    
6. Write to Characteristic

    Write a value to a writable characteristic (UUID 0xCCDD).
    Ensure the value is written successfully, and the characteristic is updated accordingly.

    ![](images/edit_char.jpg)

7. Read Characteristic

    Access a readable characteristic (UUID 0xAABB or 0xEEFF) and retrieve its value.
    Values are updated dynamically and can be viewed in the app.

    ![](images/read_char.jpg)

8. Indicate Characteristic Updates

    Subscribe to indications for a characteristic (UUID 0xEEFF).
    Observe acknowledgment of updates from the device.
    
    ![](images/Indicate_subscribe.jpg)
    
    Open the log screen to observe the data.
    
    ![](images/console_screen.jpg)
    
## 4. Results<a name="step4"></a>

Upon running the firmware, the following results are observed:

1. Notifications
    Subscribing to the Notify property of the custom characteristic allows the BLE scanner or connected peer device to receive periodic updates automatically.
    The output in the serial console shows real-time frames and throughput updates. The expected output will look like this:
    
    Connected to peer: 49:D4:EC:4B:31:6D (random)
    Passkey for 49:D4:EC:4B:31:6D (random): 048657
    Security changed: F8:1A:2B:3F:31:04 (public) level 4 (error 0)
    LE Data Length update initiated
    Notifications enabled for Characteristic 1
    frames: 171(throughput 701kbps)
    frames: 100(throughput 410kbps)
    frames: 104(throughput 426kbps)
    frames: 117(throughput 480kbps)
    
![](images/1M_PHY.png)
    
    
NOTE:
    After a successful connection, setting the MTU to 517 is mandatory for proper operation.
    If the MTU is not set correctly, the output will indicate zero frames and throughput:
    
    frames: 0(throughput 0kbps)␊
    frames: 0(throughput 0kbps)␊
    
![](images/start_2Mphy.png)


## 5. FAQs<a name="step5"></a>
    No FAQs have been identified for this project.

## 6. Support<a name="step6"></a>
    No URL

#### Project Metadata

<!----- Boards ----->
[![Board badge](https://img.shields.io/badge/Board-MIMXRT1170&ndash;EVKB-blue)]()

<!----- Categories ----->
[![Category badge](https://img.shields.io/badge/Category-WIRELESS%20CONNECTIVITY-yellowgreen)](https://github.com/search?q=org%3Anxp-appcodehub+wireless_connectivity+in%3Areadme&type=Repositories)

<!----- Peripherals ----->
[![Peripheral badge](https://img.shields.io/badge/Peripheral-UART-yellow)](https://github.com/search?q=org%3Anxp-appcodehub+uart+in%3Areadme&type=Repositories)

<!----- Toolchains ----->
[![Toolchain badge](https://img.shields.io/badge/Toolchain-MCUXPRESSO%20IDE-orange)](https://github.com/search?q=org%3Anxp-appcodehub+mcux+in%3Areadme&type=Repositories)

Questions regarding the content/correctness of this example can be entered as Issues within this GitHub repository.

>**Warning**: For more general technical questions regarding NXP Microcontrollers and the difference in expected functionality, enter your questions on the [NXP Community Forum](https://community.nxp.com/)

[![Follow us on Youtube](https://img.shields.io/badge/Youtube-Follow%20us%20on%20Youtube-red.svg)](https://www.youtube.com/NXP_Semiconductors)
[![Follow us on LinkedIn](https://img.shields.io/badge/LinkedIn-Follow%20us%20on%20LinkedIn-blue.svg)](https://www.linkedin.com/company/nxp-semiconductors)
[![Follow us on Facebook](https://img.shields.io/badge/Facebook-Follow%20us%20on%20Facebook-blue.svg)](https://www.facebook.com/nxpsemi/)
[![Follow us on Twitter](https://img.shields.io/badge/X-Follow%20us%20on%20X-black.svg)](https://x.com/NXP)

## 7. Release Notes<a name="step7"></a>
| Version | Description / Update                           | Date                        |
|:-------:|------------------------------------------------|----------------------------:|
| 1.0     | Initial release on Application Code Hub        |  May 22<sup>th</sup> 2025 |

<small>
<b>Trademarks and Service Marks</b>: There are a number of proprietary logos, service marks, trademarks, slogans and product designations ("Marks") found on this Site. By making the Marks available on this Site, NXP is not granting you a license to use them in any fashion. Access to this Site does not confer upon you any license to the Marks under any of NXP or any third party's intellectual property rights. While NXP encourages others to link to our URL, no NXP trademark or service mark may be used as a hyperlink without NXP’s prior written permission. The following Marks are the property of NXP. This list is not comprehensive; the absence of a Mark from the list does not constitute a waiver of intellectual property rights established by NXP in a Mark.
</small>
<br>
<small>
NXP, the NXP logo, NXP SECURE CONNECTIONS FOR A SMARTER WORLD, Airfast, Altivec, ByLink, CodeWarrior, ColdFire, ColdFire+, CoolFlux, CoolFlux DSP, DESFire, EdgeLock, EdgeScale, EdgeVerse, elQ, Embrace, Freescale, GreenChip, HITAG, ICODE and I-CODE, Immersiv3D, I2C-bus logo , JCOP, Kinetis, Layerscape, MagniV, Mantis, MCCI, MIFARE, MIFARE Classic, MIFARE FleX, MIFARE4Mobile, MIFARE Plus, MIFARE Ultralight, MiGLO, MOBILEGT, NTAG, PEG, Plus X, POR, PowerQUICC, Processor Expert, QorIQ, QorIQ Qonverge, RoadLink wordmark and logo, SafeAssure, SafeAssure logo , SmartLX, SmartMX, StarCore, Symphony, Tower, TriMedia, Trimension, UCODE, VortiQa, Vybrid are trademarks of NXP B.V. All other product or service names are the property of their respective owners. © 2021 NXP B.V.
</small>
