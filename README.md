# PESU embedded firmware course: lab code

Six folders. Each board folder has **one small file per experiment** and **one `main.c` with all of them**
(set `EXP` at the top of `main.c`; for the MPU set `RUN` in `main.py`).
**Config files (same name as the code file):**

- `stm/`, `can/`, `motor/` (STM32): a real **`.ioc`** for every code file (`led.c` → `led.ioc`). Open it in STM32CubeIDE:
  File → New → STM32 Project from an Existing STM32CubeMX Configuration File (.ioc). If it asks to **Migrate**, click Migrate.
  The `.txt` with the same name lists the same settings, the steps and the expected result.
- `c2000/`, `mpu/`: a **`.config`** text file (`led.c` → `led.config`): what to set in SysConfig, the steps, the expected result.
- Everything together: [`all.md`](all.md), or `all.html` in a browser.

**MPU:** the Wi-Fi commands and the library install commands are in comments at the top of every `mpu/*.py` file.

Download everything:

```sh
wget https://github.com/Immanueldavidckp/pesu/archive/refs/heads/sa.zip
```

One file: `wget https://raw.githubusercontent.com/Immanueldavidckp/pesu/sa/c2000/led.c`
Its config: `wget https://raw.githubusercontent.com/Immanueldavidckp/pesu/sa/c2000/led.config` (STM32: `.../sa/stm/led.ioc`)

| Folder | Board | Files |
|---|---|---|
| `c2000/` | LAUNCHXL-F280049C | `main.c` (all) · `led` `key` `button` `adc` `adcint` `modbus` `timer` `pwm` `sci` `fifo` `fifo2` `deadband` `chopper` `phase` `rtos` `rtc` `rtd` `wdog` `wdog2` `dac` (`.c`) |
| `stm/` | NUCLEO-F767ZI | `main.c` (all) · `led` `button` `pwm` `uart` `adc` `rtos` `actuator` `rtc` `int` `dac` (`.c`) |
| `mpu/` | STM32MP135, Linux | `main.py` (all) · `wifi.sh` `led.py` `gtk.py` `pub.py` `sub.py` `plc.py` (Snap7) `modbus.py` (pymodbus) |
| `can/` | CAN kit, STM32F103C8 | `main.c` (all) · `light` `master` `door` `gear` (`.c` + `.ioc`), all at 500 kbit/s |
| `motor/` | Motor kit, STM32F405RG | `main.c` (all) · `speed` `dir` `hall` `svpwm` (`.c` + `.ioc`, the four `.ioc` are the same) · `pid/` (closed-loop project) |
| `lab/` | | `manuals/` (lab manual text). Lab code goes here. |

Notes:

- `fifo2`, `deadband`, `chopper`, `phase`, `wdog2` (C2000), `rtc` (STM), `hall`, `svpwm` (motor) and `wifi.sh` were written
  for revision: they compile clean but have **not been run on a board**.
- `dac.c` holds the four waveforms: pick with `#define WAVE`.
- The `.ioc` files load without errors in CubeMX 6.15; code generation from them was not run here. They are stamped
  for CubeMX 6.9 so that the older STM32CubeIDE 1.13 can open them too.
- `old/` and `stm/bare/` in each folder hold earlier class files, kept as they were.
  `c2000/old/noconfig.c` does not build on the F28004x; use `c2000/deadband.c`.
