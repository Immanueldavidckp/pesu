# MPU STM32MP135: MQTT SUBSCRIBER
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
#   python3 -m venv mqtt
#   source mqtt/bin/activate
#   pip install paho-mqtt
#   (needs internet: broker.hivemq.com, port 1883)
# ---- 3) RUN -------------------------------------------------------------------------
#   python3 sub.py   in one SSH window first, then   python3 pub.py   in a second one
# ======================= END OF COMMANDS, PROGRAM STARTS HERE =======================

import paho.mqtt.client as mqtt
 
BROKER ="broker.hivemq.com"
PORT =1883
TOPIC ="testing/PES/Sub"
 
def on_connect(client, userdata, flags, reason_code, properties):
        if reason_code==0:
                print("connected to broker")
                client.subscribe(TOPIC, qos=1)
        else:
                print(f"commect failed: {reason_code}")
 
def on_message(client, userdata, msg):
        print(msg.topic, msg.payload.decode())
 
client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="plc-subscriber")
client.on_connect =on_connect
client.on_message = on_message
 
client.connect(BROKER, PORT, keepalive=60)
client.loop_forever()
