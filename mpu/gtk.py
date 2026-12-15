# MPU STM32MP135: GTK WINDOW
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
#   python3 -m venv gtk
#   source gtk/bin/activate
#   pip install PyGObject
#   (if pip cannot build it: the board already has GTK for Python, then use
#      python3 -m venv --system-site-packages gtk   and skip the pip line)
# ---- 3) RUN -------------------------------------------------------------------------
#   python3 gtk.py                             (window opens on the board display)
# ======================= END OF COMMANDS, PROGRAM STARTS HERE =======================

import gi
gi.require_version("Gtk", "3.0")
from gi.repository import Gtk
 
class STM32App(Gtk.Window):
    def __init__(self):
        Gtk.Window.__init__(self, title="STM32 GTK Test")
        self.set_default_size(350, 200)
        self.set_border_width(10)
 
        vbox = Gtk.Box(orientation=Gtk.Orientation.VERTICAL, spacing=10)
        self.add(vbox)
 
        label = Gtk.Label(label="Enter something:")
        vbox.pack_start(label, False, False, 0)
 
        self.entry = Gtk.Entry()
        vbox.pack_start(self.entry, False, False, 0)
 
        button = Gtk.Button(label="Submit")
        button.connect("clicked", self.on_submit_clicked)
        vbox.pack_start(button, False, False, 0)
 
        self.result_label = Gtk.Label(label="")
        self.result_label.set_use_markup(True)
        vbox.pack_start(self.result_label, False, False, 0)
 
    def on_submit_clicked(self, widget):
        text = self.entry.get_text()
        self.result_label.set_markup(
            f'<span foreground="blue">You typed: {text}</span>'
        )
 
win = STM32App()
win.connect("destroy", Gtk.main_quit)
win.show_all()
Gtk.main()
