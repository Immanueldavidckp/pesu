# MPU STM32MP135 (Linux, Python): EVERY experiment in one file.
#
# Change RUN below to the experiment you want, then:  python3 main.py
#
#   RUN value   experiment                      same code alone in
#   "led"       LED blink (libgpiod)            led.py
#   "gtk"       GTK window                      gtk.py
#   "pub"       MQTT publisher                  pub.py
#   "sub"       MQTT subscriber                 sub.py
#   "plc"       Snap7: read Siemens PLC         plc.py
#   "modbus"    pymodbus: Modbus RTU relay      modbus.py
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
# ---- 2) INSTALL THE LIBRARIES (on the board, over SSH) ------------------------------
#   python3 -m venv lab
#   source lab/bin/activate
#   pip install gpiod                   (led)
#   pip install PyGObject               (gtk; if it cannot build: python3 -m venv --system-site-packages lab)
#   pip install paho-mqtt               (pub, sub)
#   pip install python-snap7            (plc)
#   pip install pymodbus pyserial       (modbus)
#   all at once:  pip install gpiod PyGObject paho-mqtt python-snap7 pymodbus pyserial
# ---- 3) RUN -------------------------------------------------------------------------
#   python3 main.py
# =====================================================================================

RUN = "led"      # <-- change this

# ============================================================================
# 1) LED blink (libgpiod)    [led.py]
# ============================================================================
if RUN == "led":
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

# ============================================================================
# 2) GTK window    [gtk.py]
# ============================================================================
elif RUN == "gtk":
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

# ============================================================================
# 3) MQTT publisher    [pub.py]
# ============================================================================
elif RUN == "pub":
    import paho.mqtt.client as mqtt
    import time

    BROKER ="broker.hivemq.com"
    PORT = 1883
    TOPIC ="testing/PES"

    def on_connect(client, userdata, flags, reason_code, properties):
            if reason_code==0:
                    print("Connected to broker")
            else:
                    print(f"Connect faild:{reason_code}")

    def on_publish(client, userdata, mid, reason_code, properties):
            print(f"Pblished, mid={mid}")

    client =mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="plc-publisher")
    client.on_connect=on_connect
    client.on_publish =on_publish

    client.connect(BROKER, PORT, keepalive=60)
    client.loop_start()

    try:
            payload ="hello from emo"
            client.publish(TOPIC, payload, qos=1)
    except KeyboardInterrupt:
            pass
    finally:
            client.loop_stop()
            client.disconnect()

# ============================================================================
# 4) MQTT subscriber    [sub.py]
# ============================================================================
elif RUN == "sub":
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

# ============================================================================
# 5) Snap7: read Siemens PLC    [plc.py]
# ============================================================================
elif RUN == "plc":
    import snap7
    from snap7.util import get_int, get_real, get_dint

    # PLC Connection Parameters
    PLC_IP = "192.168.0.1"
    RACK = 0
    SLOT = 1


    def get_plc_data():
        client = snap7.client.Client()

        try:
            client.connect(PLC_IP, RACK, SLOT)
            if not client.get_connected():
                print(f"Failed to connect to PLC at {PLC_IP}")
                return

            print(f"Connected to {PLC_IP}. Fetching data...")

            # --- READ DB2 (Configurations) ---
            # Size per datasheet: offset 56 (Real, 4 bytes) + 4 = 60 bytes
            db2_raw = client.db_read(2, 0, 60)
            db2_data = {
                "MixingRatio_Height_RawMatTk1":  (get_int(db2_raw, 0),  "mm"),
                "MixingRatio_Height_RawMatTk2":  (get_int(db2_raw, 2),  "mm"),
                "MixingRatio_Height_RawMatTk3":  (get_int(db2_raw, 4),  "mm"),
                "MixingRatio_Height_RawMatTk4":  (get_int(db2_raw, 6),  "mm"),
                "MixingRatio_Height_HotWaterTk": (get_int(db2_raw, 8),  "mm"),
                "MixingRatio_Perc_RawMatTk1":    (get_int(db2_raw, 10), "%"),
                "MixingRatio_Perc_RawMatTk2":    (get_int(db2_raw, 12), "%"),
                "MixingRatio_Perc_RawMatTk3":    (get_int(db2_raw, 14), "%"),
                "MixingRatio_Perc_RawMatTk4":    (get_int(db2_raw, 16), "%"),
                "MixingRatio_Perc_HotWaterTk":   (get_int(db2_raw, 18), "%"),
                "DelayBetweenSequence":          (get_dint(db2_raw, 20), "ms"),
                "MixingTk_Agitator_On":          (get_dint(db2_raw, 24), "ms"),
                "HotReacDeepTk_Agitator_On":     (get_dint(db2_raw, 28), "ms"),
                "ColdReacDeepTk_Agitator_On":    (get_dint(db2_raw, 32), "ms"),
                "MixingTk_Pump_On":              (get_dint(db2_raw, 36), "ms"),
                "HotWaterTk_DirectPump_On":      (get_dint(db2_raw, 40), "ms"),
                "HotWaterTk_CondPump_On":        (get_dint(db2_raw, 44), "ms"),
                "ReturnLine_Pump_On":            (get_dint(db2_raw, 48), "ms"),
                "GeyserSetPoint_Temp":           (get_real(db2_raw, 52), "C"),
                "GeyserSetPoint_Differential":   (get_real(db2_raw, 56), "C"),
            }

            # --- READ DB3 (Full Data) ---
            # Size per datasheet: last field (Elapsed_HotWaterTk_ReturnPump_On)
            # is a DInt at offset 320 -> 320 + 4 = 324 bytes
            db3_raw = client.db_read(3, 0, 324)
            db3_data = {
                # Current Levels
                "Lvl_Height_RawMatTk1":  (get_int(db3_raw, 0),  "mm"),
                "Lvl_Height_RawMatTk2":  (get_int(db3_raw, 2),  "mm"),
                "Lvl_Height_RawMatTk3":  (get_int(db3_raw, 4),  "mm"),
                "Lvl_Height_RawMatTk4":  (get_int(db3_raw, 6),  "mm"),
                "Lvl_Height_HotwaterTk": (get_int(db3_raw, 8),  "mm"),
                "Lvl_Perc_RawMatTk1":    (get_int(db3_raw, 10), "%"),
                "Lvl_Perc_RawMatTk2":    (get_int(db3_raw, 12), "%"),
                "Lvl_Perc_RawMatTk3":    (get_int(db3_raw, 14), "%"),
                "Lvl_Perc_RawMatTk4":    (get_int(db3_raw, 16), "%"),
                "Lvl_Perc_HotwaterTk":   (get_int(db3_raw, 18), "%"),

                # Pressures
                "Press_MixingTk":     (get_real(db3_raw, 20), "bar"),
                "Press_ReacDeepTk1":  (get_real(db3_raw, 24), "bar"),
                "Press_ReacDeepTk2":  (get_real(db3_raw, 28), "bar"),
                "Press_ReturnLine":   (get_real(db3_raw, 32), "bar"),

                # Temperatures
                "Temp_PHE_In":            (get_real(db3_raw, 36), "C"),
                "Temp_PHE_Out":           (get_real(db3_raw, 40), "C"),
                "Temp_ShellTube_In":      (get_real(db3_raw, 44), "C"),
                "Temp_ShellTube_Out":     (get_real(db3_raw, 48), "C"),
                "Temp_HotReacDeepTk_In":  (get_real(db3_raw, 52), "C"),
                "Temp_Geyser_Out":        (get_real(db3_raw, 56), "C"),

                # Previous Levels (Height)
                "Prev_Height_RawMatTk1":   (get_int(db3_raw, 60), "mm"),
                "Prev_Height_RawMatTk2":   (get_int(db3_raw, 62), "mm"),
                "Prev_Height_RawMatTk3":   (get_int(db3_raw, 64), "mm"),
                "Prev_Height_RawMatTk4":   (get_int(db3_raw, 66), "mm"),
                "Prev_Height_HotwaterTk":  (get_int(db3_raw, 68), "mm"),

                # Previous Levels (Percentage)
                # NOTE: datasheet lists Tk3=68 and Tk4=72 (duplicate offsets,
                # almost certainly a typo). Continuing the sequence at 74/76/78
                # until confirmed with the PLC programmer.
                "Prev_Perc_RawMatTk1":    (get_int(db3_raw, 70), "%"),
                "Prev_Perc_RawMatTk2":    (get_int(db3_raw, 72), "%"),
                "Prev_Perc_RawMatTk3":    (get_int(db3_raw, 74), "%"),   # UNCONFIRMED - see note
                "Prev_Perc_RawMatTk4":    (get_int(db3_raw, 76), "%"),   # UNCONFIRMED - see note
                "Prev_Perc_HotwaterTk":   (get_int(db3_raw, 78), "%"),   # UNCONFIRMED - see note

                # Main Energy Meter
                "Main_Energy": (get_real(db3_raw, 80),  "Wh"),
                "Main_V_R":    (get_real(db3_raw, 84),  "V"),
                "Main_V_Y":    (get_real(db3_raw, 88),  "V"),
                "Main_V_B":    (get_real(db3_raw, 92),  "V"),
                "Main_I_R":    (get_real(db3_raw, 96),  "A"),
                "Main_I_Y":    (get_real(db3_raw, 100), "A"),
                "Main_I_B":    (get_real(db3_raw, 104), "A"),
                "Main_PF_R":   (get_real(db3_raw, 108), "-"),
                "Main_PF_Y":   (get_real(db3_raw, 112), "-"),
                "Main_PF_B":   (get_real(db3_raw, 116), "-"),
                "Main_P_R":    (get_real(db3_raw, 120), "W"),
                "Main_P_Y":    (get_real(db3_raw, 124), "W"),
                "Main_P_B":    (get_real(db3_raw, 128), "W"),

                # Stage 1 Energy Meter
                "S1_Energy": (get_real(db3_raw, 132), "Wh"),
                "S1_V_R":    (get_real(db3_raw, 136), "V"),
                "S1_V_Y":    (get_real(db3_raw, 140), "V"),
                "S1_V_B":    (get_real(db3_raw, 144), "V"),
                "S1_I_R":    (get_real(db3_raw, 148), "A"),
                "S1_I_Y":    (get_real(db3_raw, 152), "A"),
                "S1_I_B":    (get_real(db3_raw, 156), "A"),
                "S1_PF_R":   (get_real(db3_raw, 160), "-"),
                "S1_PF_Y":   (get_real(db3_raw, 164), "-"),
                "S1_PF_B":   (get_real(db3_raw, 168), "-"),
                "S1_P_R":    (get_real(db3_raw, 172), "W"),
                "S1_P_Y":    (get_real(db3_raw, 176), "W"),
                "S1_P_B":    (get_real(db3_raw, 180), "W"),

                # Stage 2 Energy Meter
                "S2_Energy": (get_real(db3_raw, 184), "Wh"),
                "S2_V_R":    (get_real(db3_raw, 188), "V"),
                "S2_V_Y":    (get_real(db3_raw, 192), "V"),
                "S2_V_B":    (get_real(db3_raw, 196), "V"),
                "S2_I_R":    (get_real(db3_raw, 200), "A"),
                "S2_I_Y":    (get_real(db3_raw, 204), "A"),
                "S2_I_B":    (get_real(db3_raw, 208), "A"),
                "S2_PF_R":   (get_real(db3_raw, 212), "-"),
                "S2_PF_Y":   (get_real(db3_raw, 216), "-"),
                "S2_PF_B":   (get_real(db3_raw, 220), "-"),
                "S2_P_R":    (get_real(db3_raw, 224), "W"),
                "S2_P_Y":    (get_real(db3_raw, 228), "W"),
                "S2_P_B":    (get_real(db3_raw, 232), "W"),

                # Config Snapshot (echoed from DB2, read-only verification)
                "Snap_MixHeight_RawMatTk1":  (get_int(db3_raw, 236), "mm"),
                "Snap_MixHeight_RawMatTk2":  (get_int(db3_raw, 238), "mm"),
                "Snap_MixHeight_RawMatTk3":  (get_int(db3_raw, 240), "mm"),
                "Snap_MixHeight_RawMatTk4":  (get_int(db3_raw, 242), "mm"),
                "Snap_MixHeight_HotwaterTk": (get_int(db3_raw, 244), "mm"),
                "Snap_MixPerc_RawMatTk1":    (get_int(db3_raw, 246), "%"),
                "Snap_MixPerc_RawMatTk2":    (get_int(db3_raw, 248), "%"),
                "Snap_MixPerc_RawMatTk3":    (get_int(db3_raw, 250), "%"),
                "Snap_MixPerc_RawMatTk4":    (get_int(db3_raw, 252), "%"),
                "Snap_MixPerc_HotwaterTk":   (get_int(db3_raw, 254), "%"),
                "Snap_DelayBetweenSequence":         (get_dint(db3_raw, 256), "ms"),
                "Snap_MixingTk_Agitator_On":         (get_dint(db3_raw, 260), "ms"),
                "Snap_HotReacDeepTk_Agitator_On":    (get_dint(db3_raw, 264), "ms"),
                "Snap_ColdReacDeepTk_Agitator_On":   (get_dint(db3_raw, 268), "ms"),
                "Snap_MixingTk_Pump_On":             (get_dint(db3_raw, 272), "ms"),
                "Snap_HotWaterTk_DirectPump_On":     (get_dint(db3_raw, 276), "ms"),
                "Snap_HotWaterTk_CondPump_On":       (get_dint(db3_raw, 280), "ms"),
                "Snap_ReturnLine_Pump_On":           (get_dint(db3_raw, 284), "ms"),

                # Elapsed Times
                "Elapsed_DelayBetweenSequence":         (get_dint(db3_raw, 288), "ms"),
                "Elapsed_MixingTk_Agitator_On":         (get_dint(db3_raw, 292), "ms"),
                "Elapsed_HotReacDeepTk_Agitator_On":    (get_dint(db3_raw, 296), "ms"),
                "Elapsed_ColdReacDeepTk_Agitator_On":   (get_dint(db3_raw, 300), "ms"),
                "Elapsed_MixingTk_Pump_On":             (get_dint(db3_raw, 304), "ms"),
                "Elapsed_HotWaterTk_DirectPump_On":     (get_dint(db3_raw, 308), "ms"),
                "Elapsed_HotWaterTk_CondPump_On":       (get_dint(db3_raw, 312), "ms"),
                "Elapsed_ReturnLine_Pump_On":           (get_dint(db3_raw, 316), "ms"),
                "Elapsed_HotWaterTk_ReturnPump_On":     (get_dint(db3_raw, 320), "ms"),
            }

            # --- OUTPUT ---
            print("\n=== [DB2 CONFIGURATIONS] ===")
            for key, (val, unit) in db2_data.items():
                print(f"{key:35} : {val} {unit}")

            print("\n=== [DB3 LIVE DATA] ===")
            for key, (val, unit) in db3_data.items():
                print(f"{key:35} : {val} {unit}")

        except Exception as e:
            print(f"Error: {e}")

        finally:
            if client.get_connected():
                client.disconnect()


    if __name__ == "__main__":
        get_plc_data()

# ============================================================================
# 6) pymodbus: Modbus RTU relay    [modbus.py]
# ============================================================================
elif RUN == "modbus":
    from pymodbus.client import ModbusSerialClient

    client = ModbusSerialClient(port="/dev/ttyUSB0", baudrate=9600, parity="N",
                                stopbits=1, bytesize=8, timeout=1)   # Create client object
    client.connect()

    client.write_coils(address=0, values=[0,1,0,1,0,1,0,1,0,1,0,1], device_id=1)

    result = client.read_coils(address=0, count=16, device_id=1)

else:
    print("Set RUN to one of: led, gtk, pub, sub, plc, modbus")
