#!/bin/sh
# MPU STM32MP135: Wi-Fi config (wlan0). Run on the board as root:
#   sh wifi.sh "YOUR_SSID" "YOUR_PASSWORD"
# The board is 2.4 GHz only.
SSID="$1"; PASS="$2"
[ -n "$PASS" ] || { echo "use: sh wifi.sh SSID PASSWORD"; exit 1; }

ip link set wlan0 up
iw dev wlan0 scan | grep SSID            # your network must be in this list

# 1) DHCP on wlan0
cat > /lib/systemd/network/51-wireless.network << 'EOT'
[Match]
Name=wlan0

[Network]
DHCP=ipv4
EOT

# 2) network name + password
mkdir -p /etc/wpa_supplicant
cat > /etc/wpa_supplicant/wpa_supplicant-wlan0.conf << 'EOT'
ctrl_interface=/var/run/wpa_supplicant
eapol_version=1
ap_scan=1
fast_reauth=1
EOT
wpa_passphrase "$SSID" "$PASS" >> /etc/wpa_supplicant/wpa_supplicant-wlan0.conf

# 3) start now and at every boot
systemctl enable wpa_supplicant@wlan0.service
systemctl restart systemd-networkd.service
systemctl restart wpa_supplicant@wlan0.service

# 4) check
sleep 8
iw dev wlan0 link
ip addr show wlan0
