# MPU STM32MP135: LED BLINK with libgpiod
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
#   python3 -m venv led_blink
#   source led_blink/bin/activate
#   pip install gpiod
#   gpiodetect                                 (lists the GPIO chips)
#   gpioinfo /dev/gpiochip9                    (line 15 must be free)
# ---- 3) RUN -------------------------------------------------------------------------
#   python3 led.py                             (Ctrl-C stops it)
# ======================= END OF COMMANDS, PROGRAM STARTS HERE =======================

import gpiod
import time
from gpiod.line import Direction, Value
 
with gpiod.request_lines(
    '/dev/gpiochip9',
    consumer="blink",
    config={
        (15,): gpiod.LineSettings(direction=Direction.OUTPUT)
    }
) as request:
    try:
        while True:
            request.set_value(15, Value.ACTIVE)
            time.sleep(0.5)
            request.set_value(15, Value.INACTIVE)
            time.sleep(0.5)
    except KeyboardInterrupt:
        request.set_value(15, Value.INACTIVE)
