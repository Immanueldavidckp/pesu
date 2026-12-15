# PESU embedded firmware course: lab code

Six folders. Each board folder has **one small file per experiment** and **one `main.c` with all of them**
(set `EXP` at the top of `main.c`; for the MPU set `RUN` in `main.py`).
Config steps (SysConfig / `.ioc` / Linux) and expected results: [`all.md`](all.md), or `all.html` in a browser.

Download everything:

```sh
wget https://github.com/Immanueldavidckp/pesu/archive/refs/heads/sa.zip
```

One file: `wget https://raw.githubusercontent.com/Immanueldavidckp/pesu/sa/c2000/led.c`

| Folder | Board | Files |
|---|---|---|
| `c2000/` | LAUNCHXL-F280049C | `main.c` (all) · `led` `key` `button` `adc` `adcint` `modbus` `timer` `pwm` `sci` `fifo` `fifo2` `deadband` `chopper` `phase` `rtos` `rtc` `rtd` `wdog` `wdog2` `dac` (`.c`) |
| `stm/` | NUCLEO-F767ZI | `main.c` (all) · `led` `button` `pwm` `uart` `adc` `rtos` `actuator` `rtc` `int` `dac` (`.c`) |
| `mpu/` | STM32MP135, Linux | `main.py` (all) · `wifi.sh` `led.py` `gtk.py` `pub.py` `sub.py` `plc.py` (Snap7) `modbus.py` (pymodbus) |
| `can/` | CAN kit, STM32F103C8 | `main.c` (all) · `light` `master` `door` `gear` (`.c` + `.ioc`) |
| `motor/` | Motor kit, STM32F405RG | `main.c` (all) · `speed.c` `dir.c` `hall.c` `svpwm.c` `motor.ioc` · `pid/` (closed-loop project) |
| `lab/` | | `manuals/` (lab manual text). Lab code goes here. |

Notes:

- `fifo2`, `deadband`, `chopper`, `phase`, `wdog2` (C2000), `rtc` (STM), `hall`, `svpwm` (motor) and `wifi.sh` were written
  for revision: they compile clean but have **not been run on a board**.
- `dac.c` holds the four waveforms: pick with `#define WAVE`.
- `can/master.ioc` has CAN prescaler 16 (125 kbit/s). Set it to **4** for the 500 kbit/s nodes.
- `old/` and `stm/bare/` in each folder hold earlier class files, kept as they were.
  `c2000/old/noconfig.c` does not build on the F28004x; use `c2000/deadband.c`.
