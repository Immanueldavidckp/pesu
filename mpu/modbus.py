# MPU STM32MP135: PYMODBUS: MODBUS RTU RELAY BOARD
#
# COMMANDS (type these in the terminal; the lines starting with # are not run by Python)
#
# ---- 1) CONNECT THE BOARD TO WI-FI (type on the serial console, login root) --------
#   minicom -D /dev/ttyACM0 -b 115200          (on the PC, opens the board console)
#   ip link set wlan0 up
#   iw dev wlan0 scan | grep SSID              (your network must be in the list; 2.4 GHz only)
#   printf '[Match]\nName=wlan0\n\n[Network]\nDHCP=ipv4\n' > /lib/systemd/network/51-wireless.network
#   mkdir -p /etc/wpa_supplicant
#   printf 'ctrl_interface=/var/run/wpa_supplicant\neapol_version=1\nap_scan=1\nfast_reauth=1\n' > /etc/wpa_supplicant/wpa_supplicant-wlan0.conf
#   wpa_passphrase "YOUR_SSID" "YOUR_PASSWORD" >> /etc/wpa_supplicant/wpa_supplicant-wlan0.conf
#   systemctl enable wpa_supplicant@wlan0.service
#   systemctl restart systemd-networkd.service
#   systemctl restart wpa_supplicant@wlan0.service
#   iw dev wlan0 link                          (must say: Connected to ...)
#   ip addr show wlan0                         (note the inet 192.168.x.x address)
#   ping -c 3 8.8.8.8
#   (or all of it in one go:  sh wifi.sh "YOUR_SSID" "YOUR_PASSWORD")
#   From the PC:  ssh root@<board ip>          files: WinSCP, or  scp FILE root@<board ip>:~
#
# ---- 2) INSTALL THE LIBRARY (on the board, over SSH) --------------------------------
#   python3 -m venv modbusenv
#   source modbusenv/bin/activate
#   pip install pymodbus pyserial
#   ls /dev/ttyUSB*                            (the RS-485 adapter must show as /dev/ttyUSB0)
#   (never save this file as pymodbus.py: Python would import it instead of the library)
# ---- 3) RUN -------------------------------------------------------------------------
#   python3 modbus.py
# ======================= END OF COMMANDS, PROGRAM STARTS HERE =======================

from pymodbus.client import ModbusSerialClient
 
client = ModbusSerialClient(port="/dev/ttyUSB0", baudrate=9600, parity="N",
                            stopbits=1, bytesize=8, timeout=1)   # Create client object
client.connect()
 
client.write_coils(address=0, values=[0,1,0,1,0,1,0,1,0,1,0,1], device_id=1)
 
result = client.read_coils(address=0, count=16, device_id=1)
