# PESU Firmware Lab: Revision Plan

Written 2026-11-28. Goal: understand every lab experiment well enough to rebuild it from a blank
project and answer the viva, not only pass.

Sources: the two lab manuals on Drive (`PESU(Firmware course)/Manuals`), text copies in
[`lab_manuals/`](lab_manuals/README.md), plus the syllabus and David's class notes.

- **Manual A** = `Embedded_Firmware_Lab_Manual_Exp1-22`: 22 experiments (C2000, STM32F767ZI, STM32MP135)
- **Manual B** = `Embedded_Firmware_Lab_Manual_Exp1-12`: 12 experiments (DAC, CAN kit, BLDC motor kit)
- **Extras** = things from the Oct-12 exam list in class that are in neither manual

No lab exam date was found in Drive or in the notes. In October the pattern was a practical
(13:15-17:15) and the theory exam the next morning. The schedule below takes 3 weeks, 2-3 h a day,
from Sun 29 Nov to Sat 19 Dec. If the exam is earlier, see "If the exam is sooner" at the end.

---

## 1. Where each experiment stands

Status = what is in **this repo** (or the CubeIDE workspace) today:
**DONE** = own working code here · **PARTIAL** = related code, code with a known bug, or never
run on hardware · **NOT IN REPO** = code only in the manual or on Drive, so it has to be rebuilt.

### Manual A (Exp 1-22)

| # | Experiment | Board | Status | What exists |
|---|---|---|---|---|
| A1 | LEDBLINK | C2000 | NOT IN REPO | listing in manual; `F280049C/debug/debug.c` is only the debugger demo |
| A2 | PUSH_BUTTON | C2000 | NOT IN REPO | Drive `Manuals/C2000/PUSH_BUTTON/lab_main.c` |
| A3 | ADC_WITHOUT_INT | C2000 | NOT IN REPO | manual only (STM32 ADC done in `STM32F767ZI/adc.c`) |
| A4 | ADC_WITH_INT | C2000 | NOT IN REPO | manual only |
| A5 | EPWM | C2000 | PARTIAL | `F280049C/noconfig_main.c` = ePWM1/ePWM2 phase-shift (no SysConfig), not the EPWM6 lab |
| A6 | KEY_DEBOUNCE | C2000 | NOT IN REPO | Drive `Manuals/C2000/KEY_DEBOUNCE` |
| A7 | TIMER | C2000 | NOT IN REPO | Drive `LAB_6 TIMER.docx` |
| A8 | SCI | C2000 | NOT IN REPO | Drive `Manuals/C2000/SCI`; `F280049C/ble/main.c` is empty |
| A9 | SCI_FIFO | C2000 | NOT IN REPO | Drive `Manuals/C2000/SCI_FIFO` |
| A10 | MODBUS (libmodbus master) | C2000 | NOT IN REPO | Drive `Manuals/C2000/MODBUS/lab_main.c` |
| A11 | RTOS (2 FreeRTOS tasks) | C2000 | DONE | `F280049C/rtos.c` |
| A12 | LED_BLINK | STM32F767 | PARTIAL | register version `without_ide/led`; HAL version only on Drive |
| A13 | PUSH_BUTTON | STM32F767 | PARTIAL | EXTI version `STM32F767ZI/interrupt/`; polled version on Drive |
| A14 | PWM (TIM1 CH1) | STM32F767 | PARTIAL | register version `without_ide/pwm` (PE9, ARR 999); HAL version on Drive |
| A15 | UART ring-buffer CLI | STM32F767 | NOT IN REPO | Drive `Manuals/stm_lab/uart/main.c` |
| A16 | MULTITASKING (4 tasks) | STM32F767 | PARTIAL | CubeIDE `frtos` project has 4 tasks but all at Idle priority, not the manual's design; manual says the Drive copy has 2 build defects |
| A17 | I2C DS3231 RTC | C2000 | NOT IN REPO | Drive `Manuals/C2000/I2C/I2c.c`; related: bare-metal STM32 I2C `without_ide/i2c` |
| A18 | SEMAPHORE (fork + SysV sem) | Linux/MP135 | DONE | `pc.c`, `semaphore.c`, `semaphore1.c` |
| A19 | LED_BLINK (libgpiod) | MP135 | DONE | `STM32MP135/led.py` |
| A20 | GTK | MP135 | DONE | `STM32MP135/gtk.py` |
| A21 | MQTT | MP135 | DONE | `STM32MP135/mqtt_pub.py`, `mqtt_sub.py` |
| A22 | PYMODBUS | MP135 | DONE | `STM32MP135/pymodbus.py` |

### Manual B (Exp 1-12)

| # | Experiment | Board | Status | What exists |
|---|---|---|---|---|
| B1-B4 | DAC triangle / sine / staircase / ramp | C2000 | DONE | `c2000/main.c` (`#define WAVE`); open item: manual photos do not match code timing |
| B5-B8 | DAC triangle / sine / staircase / ramp | STM32F767 | DONE | `stm32/main.c`; open item: manual uses C2000 scope captures, real STM32 captures missing |
| B9 | CAN_FRONT_LIGHT (ID 0x106) | STM32F103 kit | DONE | `can/frontlight/main.c` (+ `stm32f103/can_gear`) |
| B10 | BLDC_MOTOR_SPEED | STM32F405 motor kit | PARTIAL | `~/STM32CubeIDE/workspace_1.19.0/motor_speed_auto` (not in git); never confirmed on the motor; speed went DOWN when code went UP (open) |
| B11 | CAN_MASTER_UART (LabVIEW) | STM32F103 kit | PARTIAL | CubeIDE `CAN_UART` (not in git); **bug: CAN prescaler 16 = 125 kbit/s, must be 4 = 500 kbit/s**; notes say the real kit master is an F446RE |
| B12 | BLDC_MOTOR_DIRECTION | STM32F405 motor kit | PARTIAL | same project as B10, negative `profile_rpm[]`; never run |

### Extras (class exam list 12 Oct, not in the manuals)

| Topic | Status | Where |
|---|---|---|
| Watchdog (C2000) | DONE | `F280049C/watchdog.c` |
| RTD / MAX31865 temperature over SPI (C2000) | DONE | `F280049C/RTD/main.c` |
| ADC (STM32) | DONE | `STM32F767ZI/adc.c` |
| Hardware interrupt EXTI (STM32) | DONE | `STM32F767ZI/interrupt/main.c` |
| Debugging (CCS + CubeIDE) | DONE | `F280049C/debug/debug.c`, `STM32F767ZI/debug/main.c` |
| ePWM phase shift + dead band | PARTIAL | `F280049C/noconfig_main.c` (phase shift; dead band not shown) |
| Snap7 S7 PLC read (MP135) | DONE | `STM32MP135/snap7.py` |
| BLE via ESP32 (C2000 SCI) | NOT IN REPO | `F280049C/ble/main.c` is empty |

Note: `STM32F767ZI/dac.c` is a Vector CAPL script (VCU/IPC/BCM timers), not DAC code. Rename it
some day so it does not confuse the revision.

**Weakest first:** B10/B12 motor and B11 CAN master (bugs or never run), then the 13 C2000 and
STM32 experiments that are not in the repo (A1-A10, A15, A17), then the partial ones.
Strong already: MP135 Python (A19-A22), semaphore (A18), DAC (B1-B8), CAN front light (B9), C2000 RTOS (A11).

---

## 2. How to study each experiment (same loop every day)

1. **Theory, 30 min.** Read the "Core concepts" card below and the manual section (jump table in
   `lab_manuals/README.md`). Write the formulas on paper from memory.
2. **Rebuild, 60-90 min.** New, empty project. Configure the peripheral (SysConfig / .ioc) and
   write `main.c` **without** looking at the listing. Only then compare with the manual.
3. **Twist, 15 min.** Do the "change" in the redo task: predict the number first, then measure it
   on the scope or in the debugger. A prediction that is wrong is the best thing to learn from.
4. **Viva, 20 min.** Cover the answers below, say each answer out loud, mark the ones you missed.
5. **Commit + log, 10 min.** Put the rebuilt code in this repo (`revision/<exp>/`), one line in the journal.

Board days: the motor kit, CAN kit, relay module and MP135 are at the lab. Days marked **[LAB]**
need that hardware; swap days around if you are not at the lab that day.

---

## 3. Day-by-day schedule (Sun 29 Nov to Sat 19 Dec)

| Day | Date | Focus | Experiments |
|---|---|---|---|
| 1 | Sun 29 Nov | BLDC theory + read the B10 code line by line | B10 (theory) |
| 2 | Mon 30 Nov | **[LAB]** Motor on the kit: PWM on scope, Hall order, speed profile, direction | B10, B12 |
| 3 | Tue 1 Dec | CAN protocol deep dive + re-run front-light node | B9 |
| 4 | Wed 2 Dec | **[LAB]** CAN master: fix prescaler, master + front light end to end, LabVIEW | B11 |
| 5 | Thu 3 Dec | C2000 ADC: delay vs EOC flag | A3, A4 |
| 6 | Fri 4 Dec | C2000 SCI: baud maths, 16-bit char, FIFO | A8, A9 |
| 7 | Sat 5 Dec | **[LAB]** Modbus RTU: C2000 master + Python master, same relay board | A10, A22 |
| 8 | Sun 6 Dec | Week-1 review: redo the 2 weakest, mock viva on days 1-7 | review |
| 9 | Mon 7 Dec | I2C: DS3231 on C2000 + bare-metal STM32 I2C | A17 |
| 10 | Tue 8 Dec | C2000 timing: CPU timers, ePWM, phase shift, dead band | A7, A5, extra |
| 11 | Wed 9 Dec | C2000 GPIO: LED, button, debounce, watchdog | A1, A2, A6, extra |
| 12 | Thu 10 Dec | STM32 UART interrupt + ring buffer CLI | A15 |
| 13 | Fri 11 Dec | RTOS: C2000 FreeRTOS, STM32 4-task preemption, Linux semaphores | A11, A16, A18 |
| 14 | Sat 12 Dec | STM32 basics: clock tree, GPIO, EXTI, TIM1 PWM (HAL + register) | A12, A13, A14, extra |
| 15 | Sun 13 Dec | Week-2 review: redo the 2 weakest, mock viva on days 9-14 | review |
| 16 | Mon 14 Dec | DAC: all 8 waveforms, predict every frequency before measuring | B1-B8 |
| 17 | Tue 15 Dec | **[LAB]** MP135 Linux: gpiod, GTK, MQTT, Snap7 | A19, A20, A21, extra |
| 18 | Wed 16 Dec | Extras: RTD/SPI, STM32 ADC, debugging, BLE | extras |
| 19 | Thu 17 Dec | Mock practical: 3 random experiments, 45 min each, from a blank project | all |
| 20 | Fri 18 Dec | Mock viva on everything + make the 1-page formula sheet from memory | all |
| 21 | Sat 19 Dec | Buffer: redo whatever failed on days 19-20 | weak spots |

Daily check: at the end of each day, can you (1) draw the block diagram, (2) write the key
formula, (3) rebuild the code in under 45 min? If not, it goes on the day-8 / 15 / 21 redo list.

---

## 4. Experiment cards

Each card: **Concepts** to understand · **Redo** task on the board · **Viva** questions with short answers.

### Day 1-2 · B10 BLDC_MOTOR_SPEED and B12 BLDC_MOTOR_DIRECTION (STM32F405, JAN-KAI kit)

**Concepts**
- BLDC = permanent-magnet rotor, 3-phase stator, electronic commutation instead of brushes.
- Six-step (trapezoidal) drive: at any time one phase is PWM'd on its high side, one is on its low
  side, the third floats. 6 steps per electrical revolution, 60 electrical degrees each.
- 3 Hall sensors 120 degrees apart give codes 1-6; 0 and 7 mean a broken or unplugged sensor.
  Healthy codes change **one bit at a time** (lesson from motor_pid: a table that jumps 101 to 010 can never run).
- Code = H1<<2 | H2<<1 | H3 with H1 = PB4, H2 = PB5, H3 = PC9.
- TIM1 advanced timer: complementary outputs CHx/CHxN (PA8/PA7, PA9/PB0, PA10/PB1), centre-aligned,
  dead time, MOE bit, break input. EN_GATE (PB12) enables the gate driver.
- f_PWM (centre-aligned) = f_TIM / (2 x ARR) = 80 MHz / (2 x 2000) = **20 kHz** (above hearing).
- Dead time = DTG x t_DTS = 40 x 12.5 ns = **500 ns**, so high and low switch of a leg are never on together (shoot-through).
- Open loop: duty = 250 + 650 x |rpm| / 2000 (500 rpm = 412 = 20.6 %, 2000 rpm = 900 = 45 %).
- Speed: rpm = Hall changes x 60 000 / (6 x pole pairs x window_ms); kit motor has 4 pole pairs, window 250 ms gives 10 rpm resolution.
- Direction = order of commutation steps. Same Hall code, opposite table: field steps the other way.
- Stall check: no valid Hall change for 1 s means outputs off, EN_GATE low, `motor_fault = 1`.

**Redo**
1. Day 1 (home): read `motor_speed_auto/Core/Src/main.c` and write the commutation table for
   both directions on paper from the Hall code. Check every row changes one bit to the next.
2. Day 2 (lab): PWM_TEST first, scope CH1 and CH1N together, measure 20 kHz and the 500 ns gap.
3. Spin the motor slowly by hand with the gate driver off, watch `hall_code` in Live Expressions,
   note the real sequence (e.g. 1-3-2-6-4-5) and compare with the table.
4. Run the 500-1000-1500-2000 profile; write down `target_rpm`, `duty`, `current_rpm` at each step.
   This also settles the open item "speed went down when the code went up".
5. B12: stop, let it coast, start with negative rpm; confirm the Hall order is reversed.
6. Twist: change dead time to 80 and predict the new gap (1 us); change ARR to 4000 and predict f_PWM (10 kHz).

**Viva**
- Why six-step and not sine/FOC here? Simple, needs only Halls; FOC gives smoother torque but needs current sensing and Park/Clarke transforms.
- What does a Hall sensor give? Rotor position in 60-degree sectors, not exact angle.
- Why are codes 0 and 7 invalid? With 3 sensors 120 degrees apart, all-on or all-off cannot happen.
- Why dead time? Turn-off of a MOSFET is slower than turn-on; without a gap both switches of a leg conduct and short the DC bus.
- Why centre-aligned PWM? Symmetric switching, lower harmonics, a natural centre point to sample current.
- What is MOE? Main Output Enable in TIM1 BDTR; advanced-timer outputs stay off until it is set (HAL_TIM_PWM_Start does it).
- Electrical vs mechanical speed? Mechanical = electrical / pole pairs.
- How do you reverse a BLDC? Use the opposite commutation order; do it from standstill or you brake hard and push current back into the supply.
- Open vs closed loop? Open loop: duty from command only, speed changes with load and voltage. Closed loop: PI on (target - measured) adjusts duty.
- What does EN_GATE do? Enables the gate driver IC; low means all MOSFETs off whatever the PWM does.

### Day 3 · B9 CAN_FRONT_LIGHT (STM32F103, CAN kit)

**Concepts**
- CAN: multi-master, message-based (ID = meaning + priority), differential CANH/CANL, up to 1 Mbit/s.
- Dominant (0): CANH ~3.5 V, CANL ~1.5 V, diff ~2 V. Recessive (1): both ~2.5 V, diff 0.
- Standard data frame: SOF, 11-bit ID, RTR, IDE, r0, DLC(4), data 0-8 bytes, CRC(15)+delimiter, ACK slot+delimiter, EOF(7), IFS(3).
- Arbitration: bitwise, dominant wins, so **lower ID = higher priority**; the loser just becomes a receiver (non-destructive).
- Bit stuffing: after 5 equal bits insert 1 opposite bit (SOF to CRC only).
- Error checks: bit monitoring, stuff, CRC, form, ACK. Counters TEC/REC: error-active below 128, error-passive at 128, bus-off above 255.
- Termination: 120 ohm at both ends, 60 ohm measured across CANH-CANL with power off.
- Bit timing: tq = prescaler / f_APB1; bit = (1 + BS1 + BS2) tq; sample point = (1 + BS1) / (1 + BS1 + BS2).
  Here 36 MHz / 4 = 9 MHz, tq 111 ns, 18 tq = 2 us = **500 kbit/s**, sample point 88.9 %.
- bxCAN on F103: 3 TX mailboxes, 2 RX FIFOs x 3 messages, 14 filter banks; **no filter = nothing received**.
- PB4 is JTAG NJTRST by default: set Debug = Serial Wire to use it as GPIO. Front light is active low.

**Redo**
1. New project for the F103, set clock 72 MHz / APB1 36 MHz, CAN with prescaler 4, BS1 15, BS2 2, SJW 1.
2. Write the filter (ID/mask, mask 0, FIFO1), enable the RX1 interrupt, write the callback that checks ID 0x106 / DLC 1.
3. Test with the kit master (or a USB-CAN tool). Scope CANH and CANL, measure one bit = 2 us.
4. Twist: change the filter to accept **only** 0x106 in hardware (mask 0x7FF << 21) and prove another ID no longer enters FIFO1.

**Viva**
- Why differential? Common-mode noise hits both wires equally and cancels.
- Who ACKs a frame? Every node that received it correctly writes a dominant bit in the ACK slot.
- 11-bit vs 29-bit? Standard vs extended; IDE bit says which.
- What is a remote frame? RTR = recessive, asks another node to send data with that ID, no data field.
- Overload frame? Asks for extra delay before the next frame when a node is busy.
- What happens at bus-off? The node stops transmitting; with Automatic Bus-Off Management it rejoins after 128 x 11 recessive bits.
- Why sample at ~87 %? Gives time for propagation delay on the bus before the bit is read.
- What is SJW? The maximum number of tq the controller may stretch or shrink a bit to resync on edges.

### Day 4 · B11 CAN_MASTER_UART (STM32F103, LabVIEW)

**Concepts**
- Master bridges LabVIEW (USART2, 9600 8-N-1, interrupt one byte at a time) to CAN (500 kbit/s).
- Text protocol: LabVIEW sends `<steering> <buttons>\n`; master replies `<hazard> <parking> <front> <back> <lid>\n` on change.
- Rising-edge detect on button bits, toggle state, send one frame per change; switches debounced (50 stable loop passes).
- ID map 0x101-0x120 (0x106 front light = B9). Horn follows the button; door/lid motors alternate 1/2.
- Transmit only, so no filter needed. CAN_Send waits at most 10 ms for a free mailbox so the loop never hangs when nobody ACKs.
- **Known bug:** `CAN_UART/Core/Src/can.c` has Prescaler 16 = 125 kbit/s; nodes run 500 kbit/s. All nodes must use the same bit rate or they see only error frames.

**Redo**
1. Fix the prescaler to 4, rebuild, put master and front-light node on the same bus, toggle the PB4 switch, see the light follow.
2. Scope: with the wrong prescaler, what do you see? (Frames with no ACK, then error frames, TEC rising.)
3. Send a line from a serial terminal instead of LabVIEW (`0 1024\n`) and check which ID goes out.
4. Ask mam / check: is the kit master an F103 (manual) or the F446RE Nucleo (Drive `Stm32f4/Can_master`)? Know both.
5. Twist: add a new ID 0x121 for a button of your choice end to end.

**Viva**
- Why interrupt-driven UART RX? Polling would miss bytes while the CPU is busy with CAN or debounce.
- What if two nodes send at the same time? Arbitration; lower ID wins, the other retries automatically.
- What if no node ACKs? Transmitter sees ACK error, raises TEC, retries; frame stays in the mailbox (hence the 10 ms timeout).
- Why one byte per frame (DLC 1)? Each ID carries one function state; small frames keep latency low.
- How do you parse the LabVIEW line safely? Collect bytes until `\n`, bound the buffer length, then `sscanf`/`strtol`.

### Day 5 · A3 ADC_WITHOUT_INT and A4 ADC_WITH_INT (C2000)

**Concepts**
- 12-bit SAR ADC, 0-3.3 V, 4096 codes, 1 LSB = 3.3 / 4096 = 0.806 mV. V = raw / 4095 x 3.3.
- SOC (start of conversion) = trigger source + channel + sample window (ACQPS, in SYSCLK cycles).
  Triggers: software (ADC_forceSOC), ePWM SOCA/SOCB, CPU timers, external pin.
- EOC raises ADCINTx flag; result in ADCRESULTx (`ADC_readResult(ADCARESULT_BASE, ADC_SOC_NUMBER0)`).
- A3: software trigger + fixed delay (open loop, breaks if clock/window changes).
  A4: wait on ADCINT1 flag, clear it (`ADC_clearInterruptStatus`), then read. Deterministic.
- ADCCLK = SYSCLK / 2 = 50 MHz. Sample window must let the S/H capacitor charge through the source impedance.
- For an ISR: PIE group 1 (ADCA1), ack with `Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1)`.

**Redo**
1. Both projects from blank SysConfig. Pot on the ADC pin; watch `rawval` and `voltage` in Expressions.
2. Make A4 a real ISR (register ADCA1 in PIE, clear flag and ACK group in the ISR).
3. Twist: trigger the SOC from ePWM at 1 kHz instead of software; count samples per second in a variable.
4. Compare with the STM32 version (`STM32F767ZI/adc.c`, HAL_ADC_PollForConversion).

**Viva**
- Resolution vs accuracy? Resolution = smallest step (0.8 mV); accuracy = how close to the true value (offset, gain, noise).
- What is SAR? Successive approximation: binary search with an internal DAC and comparator, one bit per clock.
- Why read only after EOC? Before EOC the result register still holds the old value.
- What happens if you forget to clear ADCINT1? With continuous mode off, no new interrupt flag edge, so the next read is stale / ISR never fires again.
- What is PIE? Peripheral Interrupt Expansion: groups ~100 peripheral interrupts onto 12 CPU lines; each group must be acknowledged.
- Why sample from ePWM? Samples land at a fixed point of the PWM period (e.g. centre), away from switching noise.

### Day 6 · A8 SCI and A9 SCI_FIFO (C2000)

**Concepts**
- SCI = C2000 UART. Async frame: start bit, 8 data, (parity), stop. Idle line is high.
- Baud: BRR = LSPCLK / (baud x 8) - 1, LSPCLK = 100 MHz / 4 = 25 MHz.
  115200: BRR 26, actual 115 741 (0.47 % error). 9600: BRR 325, actual 9 586 (-0.15 %). Keep error under ~2 %.
- C28x `char` is **16 bits**: strings are one char per 16-bit word; `SCI_writeCharArray` takes `uint16_t*`.
- FIFO: 16-level TX and RX FIFOs; characters typed while the CPU is in a delay wait in the RX FIFO instead of being lost (A9).
- Blocking read: `SCI_readCharBlockingFIFO` waits on RX FIFO level; non-FIFO version waits on RXRDY.
- Pins via SysConfig: SCIB on BoosterPack 1.3/1.4, SCIA on GPIO28/29 goes to the XDS110 virtual COM port.

**Redo**
1. A8 from blank: send `hello world!\r\n` every 2 s; scope TX and measure one bit = 8.68 us at 115200.
2. A9: banner, read 1 char, reply `recv:X`. Type 20 chars fast during the 5 s delay; how many come back? (FIFO depth.)
3. Twist: change to 9600 and compute BRR by hand first; switch FIFO off and repeat the fast-typing test.

**Viva**
- Why is actual baud not exact? BRR is an integer, so the divided clock only approximates the request.
- What error can a UART tolerate? About 2-3 % total between the two ends (sampling at mid-bit for 10 bits).
- What is framing error / overrun? Stop bit read as 0 / new byte arrived before the old one was read.
- Why the FIFO? Fewer interrupts, tolerates CPU latency.
- What is LSPCLK? Low-speed peripheral clock derived from SYSCLK, feeds SCI/SPI.

### Day 7 · A10 MODBUS (C2000 + libmodbus) and A22 PYMODBUS (MP135)

**Concepts**
- Modbus RTU: master/slave (client/server), one master asks, slave answers. Frame = address (1) + function (1) + data + CRC-16 (2, low byte first).
- Function codes: 0x01 read coils, 0x02 read discrete inputs, 0x03 read holding registers, 0x04 read input registers, 0x05 write single coil, 0x06 write single register, 0x0F write multiple coils, 0x10 write multiple registers. Exception = function | 0x80 + exception code.
- Framing by silence: >= 3.5 character times between frames (at 9600 about 4 ms); that is why log text must go on a **separate SCI** (A10 uses SCIA for log, SCIB for Modbus).
- RS-485: differential, half-duplex, DE/RE pin switches the transceiver, 120 ohm termination at both ends, up to 32 unit loads and ~1200 m.
- Relay module: slave address 1, 9600 8-N-1, 16 coils.
- pymodbus: `ModbusSerialClient(port="/dev/ttyUSB0", baudrate=9600, ...)`, `write_coils(0, [...], slave=1)`, `read_coils(0, 16, slave=1).bits`.

**Redo**
1. Run A10, turn on `modbus_set_debug`, copy one request frame from the log and **decode every byte** by hand (address, FC 0x0F, start, quantity, byte count, data, CRC).
2. Run A22 on the MP135 with the same relay board; same pattern, compare frames.
3. Twist: write single coil 5 ON with FC 0x05 (frame `01 05 00 05 FF 00 CRC`); then ask for coil 100 and see the exception reply.

**Viva**
- RTU vs ASCII vs TCP? RTU binary + CRC; ASCII hex text + LRC, `:` start; TCP adds MBAP header, no CRC (TCP checks).
- Coil vs register? Coil = 1 bit read/write; holding register = 16-bit read/write.
- How many coils in one 0x0F request? Up to 1968 (0x7B0).
- Why separate the log UART? Any extra byte on the Modbus line breaks the 3.5-char silence framing and the CRC.
- Who drives the RS-485 bus? Only one device at a time; the master enables its driver (DE) just while it sends.

### Day 8 · Review week 1
Redo the two cards you scored worst on. Mock viva: ask yourself 15 random questions from days 1-7 aloud.

### Day 9 · A17 I2C with DS3231 RTC (C2000)

**Concepts**
- 2 wires SDA/SCL, **open-drain with pull-ups**, multi-master, 7-bit address + R/W bit, ACK = receiver pulls SDA low on the 9th clock.
- START = SDA falls while SCL high; STOP = SDA rises while SCL high; repeated START switches write to read without releasing the bus.
- 100 kHz standard, 400 kHz fast. DS3231 address 0x68 (write byte 0xD0, read 0xD1).
- Registers 0x00-0x06: seconds, minutes, hours, day, date, month, year, all **BCD**. BCD to binary: (x >> 4) x 10 + (x & 0x0F). Mask seconds 0x7F, hours 0x3F (24-h mode).
- Set time: START, 0xD0, pointer 0x00, 7 data bytes, STOP (8-byte write). Read: START, 0xD0, 0x00, RESTART, 0xD1, read 7, NACK last, STOP.
- C2000 I2C: controller mode, FIFO, `I2C_setTargetAddress`, `I2C_setDataCount`, `I2C_sendStartCondition`, check NACK status.

**Redo**
1. Rebuild from blank, print timestamps on the SCI console. Watch the 59 to 00 rollover.
2. Logic analyser on SDA/SCL: find the START, the 0xD0, every ACK and the final NACK.
3. Twist: pull the DS3231 off the bus and handle the NACK cleanly (print "no device" instead of hanging).
4. Compare with your register-level STM32 I2C in `without_ide/i2c/main_i2c.c`.

**Viva**
- Why pull-ups? Devices only pull low (open drain); the resistor makes the high level and allows wired-AND for multi-master.
- What decides pull-up value? Bus capacitance and speed (rise time) vs sink current; typical 4.7 k at 100 kHz.
- Clock stretching? A slave holds SCL low to make the master wait.
- What does NACK on the last read byte mean? Master tells the slave "no more bytes", then sends STOP.
- I2C vs SPI vs UART? I2C 2 wires + addressing, slower; SPI 4 wires, full duplex, fast, chip select per slave; UART point-to-point, async, no clock.

### Day 10 · A7 TIMER, A5 EPWM, plus phase shift and dead band (C2000)

**Concepts (CPU timer)**
- Three 32-bit down-counting CPU timers (Timer2 is usually taken by the RTOS tick).
- T = (PRD + 1) x (TPR + 1) / SYSCLK. Timer0: 20 000 x 10 000 / 100 MHz = **2 s**; Timer1: 20 000 x 20 000 / 100 MHz = **4 s**.
- On zero: reload from PRD, set TIF. Poll `CPUTimer_getTimerOverflowStatus`, clear with `CPUTimer_clearOverflowFlag`. Run-free emulation mode keeps counting at a breakpoint.

**Concepts (ePWM)**
- Submodules: Time-Base (TB), Counter-Compare (CC), Action-Qualifier (AQ), Dead-Band (DB), PWM-Chopper (PC), Trip-Zone (TZ), Event-Trigger (ET), Digital Compare (DC).
- TBCLK = SYSCLK / (HSPCLKDIV x CLKDIV) = 100 / (2 x 1) = 50 MHz.
- Up-count: f = TBCLK / (TBPRD + 1). Up-down: f = TBCLK / (2 x TBPRD) = 50 MHz / 10 000 = **5 kHz**.
- Duty = CMPA / TBPRD = 1000 / 5000 = 20 % (or 80 %, depends on AQ polarity: 40 us / 160 us).
- Shadow load: new CMPA takes effect at zero/period, so no glitch mid-cycle.
- Phase shift: master sends SYNCOUT, slave loads TBPHS into its counter on SYNCIN, so it lags by TBPHS / TBPRD x 360 (up-down: x 180).
- Dead band: RED / FED delay the rising / falling edges to build a complementary pair with a gap (same reason as BLDC dead time).
- Trip zone: hardware input forces outputs safe within cycles on over-current/over-voltage.

**Redo**
1. A7 from blank; prove the 2 s / 4 s ratio with a stopwatch, then change TPR to make 1 s.
2. A5 from blank SysConfig: scope EPWM6A, measure 5 kHz and 20 %/80 %. Change CMPA live in the Expressions window.
3. Twist 1: switch to up-count; predict f with TBPRD 5000 (9.998 kHz) and measure.
4. Twist 2: run `F280049C/noconfig_main.c`, scope ePWM1A and ePWM2A, set 90 degrees, then add a dead band of 1 us on EPWM1A/B.

**Viva**
- Why up-down for motor/inverters? Symmetric pulses, centred, fewer harmonics, easy mid-period ADC trigger.
- What is HSPCLKDIV? High-speed time-base prescaler (with CLKDIV gives TBCLK).
- Why polled timer flags instead of delays? CPU is free between events; timing does not depend on code length.
- CPU timer vs ePWM for timing? CPU timer = simple periodic tick; ePWM = waveform generation with compare/AQ and ADC triggers.
- What is EALLOW? Unlocks protected registers on C28x (EDIS locks again).

### Day 11 · A1 LEDBLINK, A2 PUSH_BUTTON, A6 KEY_DEBOUNCE, watchdog (C2000)

**Concepts**
- `Device_init()` (clocks, watchdog off, flash), `Device_initGPIO()`, `Board_init()` (SysConfig pin mux).
- GPIO: `GPIO_setPadConfig`, `GPIO_setDirectionMode`, `GPIO_writePin`, `GPIO_readPin`, `GPIO_togglePin`; pin mux chooses GPIO vs peripheral.
- LaunchPad LEDs are **active low**: writePin(LED, 0) turns it on. Red LED GPIO23, green GPIO34.
- `DEVICE_DELAY_US` = calibrated busy loop: blocks the CPU.
- Bounce: a mechanical contact chatters for ~1-20 ms; one press = many edges, so A2's counter jumps by more than 1.
- A6 debounce: sample every 10 ms, accumulate hold time, reset on release, accept after 5 s continuous hold.
- Watchdog: counter must be serviced with the key sequence 0x55 then 0xAA before it overflows, else reset (or WAKE interrupt in `watchdog.c`).

**Redo**
1. A1, A2, A6 back to back from blank projects (they are short). Count A2 bounces in the Expressions window.
2. Twist: change A6 to a 30 ms debounce on press (not 5 s), toggling the LED once per clean press.
3. Run `watchdog.c`; then stop servicing it and watch it reset (or call the ISR).

**Viva**
- Software vs hardware debounce? Software = sample + time filter; hardware = RC + Schmitt trigger. (C2000 GPIO also has an input qualification filter.)
- Why active-low LEDs? LED is tied to 3.3 V through a resistor; the pin sinks current when low.
- Pull-up vs pull-down? Sets the idle level of an input so it does not float.
- What is a watchdog for? Recover from a hung program; it resets the MCU if not serviced in time.

### Day 12 · A15 UART ring buffer CLI (STM32F767)

**Concepts**
- USART3 on PD8/PD9 = ST-LINK virtual COM. 115200 8-N-1, oversampling 16: USARTDIV = 48 MHz / 115200 = 416.7, use 417.
- RX interrupt one byte at a time (`HAL_UART_Receive_IT`), re-armed in `HAL_UART_RxCpltCallback`.
- Ring buffer: array of 256, `head` written by ISR, `tail` by main; empty when head == tail; full when (head+1) % N == tail, so capacity is **255**. Single producer / single consumer needs no lock if indices are `volatile` and updated after the data.
- Main loop drains bytes, echoes, handles backspace, dispatches on Enter (`led on`, `led off`, `led toggle`, `stats`).
- Heartbeat LED every 500 ms proves the main loop never blocks.
- Overrun (ORE): byte lost because the previous was not read; count drops instead of resetting.

**Redo**
1. From a blank .ioc: USART3 + NVIC, write the ring buffer yourself (no copying), add `help`.
2. Paste 400 chars at once and see the dropped counter.
3. Twist: move RX to DMA circular mode + IDLE line interrupt and compare CPU load.

**Viva**
- Why not do the command parsing in the ISR? ISRs must be short; long work blocks other interrupts.
- What does `volatile` do? Forces every access to memory, so the compiler does not cache a variable another context changes.
- Why size 256 with capacity 255? One slot stays empty to tell full from empty without a separate counter.
- Polling vs interrupt vs DMA? CPU waits / CPU interrupted per byte / hardware moves bytes, CPU told at the end.

### Day 13 · A11 RTOS (C2000), A16 MULTITASKING (STM32), A18 SEMAPHORE (Linux)

**Concepts**
- RTOS = deterministic scheduler; hard vs soft real time; tick 1 ms (C2000 tick from CPU Timer 2).
- Task states: Running, Ready, Blocked (delay, waiting on semaphore/queue), Suspended. Idle task runs at priority 0.
- Preemptive priority scheduling: highest Ready task runs; equal priorities share by time slicing (round robin).
- `vTaskDelay(n)` = relative, drifts by the run time; `vTaskDelayUntil(&last, n)` = absolute period, no drift (A11).
- Static vs dynamic allocation (StaticTask_t + stack buffer vs heap_4).
- CMSIS-RTOS v1 priorities: Idle -3 ... Normal 0 ... High +2, Realtime +3. `osDelay` blocks; a busy loop (burn) does not.
- A16: task1 High (200 ms burn every 1.2 s), task3 AboveNormal, task4 Normal burns 3 s but takes ~4 s because it is preempted.
- Semaphore: counting / binary; mutex = binary + ownership + **priority inheritance** (fixes priority inversion). Queues pass data between tasks.
- Linux: `fork()` returns 0 in the child, child PID in the parent, -1 on error. SysV semaphore: `ftok` key, `semget`, `semctl(SETVAL, 1)`, `semop` with {0, -1, 0} = P/wait and {0, +1, 0} = V/signal. `ipcs -s`, `ipcrm`.

**Redo**
1. A11 from blank SysConfig FreeRTOS; scope both LEDs; change Red to priority 2 and explain why nothing visible changes (both block).
2. A16: fix the CubeIDE `frtos` priorities to the manual's design (Idle / High / AboveNormal / Normal) and see the LED overlap.
3. Twist: make task1 burn 2 s with no delay at High priority and watch the others starve.
4. A18: run `pc.c`, then `semaphore.c` and two copies of `semaphore1.c` in two terminals; prove mutual exclusion.
5. Theory twist: add a mutex shared by a Low and a High task with a Medium task in between; explain priority inversion.

**Viva**
- OS vs RTOS? RTOS guarantees bounded response time; general OS optimises throughput/fairness.
- What is a context switch? Save one task's registers/stack pointer, load another's.
- Priority inversion? High waits for a resource held by Low while Medium runs; fix with priority inheritance (mutex).
- Binary semaphore vs mutex? Mutex has an owner and inheritance; semaphore is a signal, any task can give it.
- Why vTaskDelayUntil? Fixed period regardless of how long the task body took.
- What is a zombie process? Child finished but parent has not called wait(); orphan = parent died first (adopted by init).
- Starvation? A low-priority task never runs because higher ones never block.

### Day 14 · A12 LED_BLINK, A13 PUSH_BUTTON, A14 PWM, EXTI (STM32F767)

**Concepts**
- Clock: HSE 8 MHz bypass (from ST-LINK MCO) to PLL: 8 / M4 x N96 / P2 = **96 MHz** (manual A); DAC labs use N216 = 216 MHz.
- APB timer clock = 2 x APB clock when the APB prescaler is not 1.
- GPIO registers: MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR (atomic set/reset), AFR[2]; clock on in RCC AHB1ENR first.
- LEDs PB0 green, PB7 blue, PB14 red (active high); B1 on PC13 is active high with an external pull-down.
- `HAL_Delay` counts SysTick (1 ms); A13 samples the button once per 10 s cycle, hence the lag.
- EXTI: pin edge to interrupt line, NVIC, `HAL_GPIO_EXTI_Callback` (your `interrupt/main.c`).
- PWM: f = TIMclk / ((PSC+1)(ARR+1)) = 96 MHz / (3 x 65536) = **488.28 Hz**; duty = CCR / (ARR+1) = 20000 / 65536 = **30.5 %**. PWM mode 1 = active while CNT < CCR.
- TIM1 is an advanced timer: needs MOE, has complementary outputs and dead time.

**Redo**
1. A12, A13 with HAL from blank .ioc; then the same LED blink with your register code in `without_ide/led` (make + flash).
2. A13 rewritten with EXTI so the button reacts instantly.
3. A14: HAL version from blank, scope it; then `without_ide/pwm` (register) and explain each register write.
4. Twist: make exactly 20 kHz, 25 % on TIM1 CH1: choose PSC/ARR yourself (e.g. PSC 0, ARR 4799, CCR 1200).

**Viva**
- Why BSRR instead of ODR? Atomic set/reset, no read-modify-write race with ISRs.
- Why must you enable the GPIO clock? Peripherals are clock-gated after reset to save power.
- Edge- vs centre-aligned PWM? Counter up only vs up-down; centre-aligned halves the frequency for the same ARR.
- What is the preload (shadow) register for? New ARR/CCR take effect at the update event, no glitches.
- HAL vs register level? HAL is portable and quicker to write; registers are smaller, faster and you see exactly what happens.

### Day 15 · Review week 2
Redo the two weakest cards from days 9-14. Mock viva, 20 questions.

### Day 16 · B1-B4 DAC on C2000 and B5-B8 DAC on STM32

**Concepts**
- Vout = Vref x code / 4096 (12-bit). Output limits: C2000 ~0.3 V to VDDA-0.3 V; STM32 buffered ~0.2 V to VDDA-0.2 V.
- C2000: write shadow DACVALS, loads to DACVALA on next SYSCLK (or on ePWM sync). Rename `myDAC0` to `DAC0` in SysConfig.
- STM32: write DHR12R1 (`HAL_DAC_SetValue`, 12-bit right aligned); with no trigger it moves to DOR one APB1 clock later. PA4 = DAC_OUT1.
- Frequency = 1 / (samples per cycle x time per sample). Predict before measuring:

| Exp | Wave | Maths | Expect |
|---|---|---|---|
| B1 | C2000 triangle | 256 updates x 25 us | ~156 Hz |
| B2 | C2000 sine | 256 x (25 us + sinf time) | < 156 Hz |
| B3 | C2000 staircase | 32 levels x 500 us, step 256 LSB = 206 mV | ~62.5 Hz |
| B4 | C2000 ramp | 1024 x 10 us, step 4 LSB | ~97.7 Hz |
| B5 | STM32 triangle | 8190 updates, no delay | depends on -O level |
| B6 | STM32 sine | 100 x ~2 ms (HAL_Delay(1) is 1-2 ms) | ~5 Hz |
| B7 | STM32 staircase | 16 x ~101 ms, step 512 LSB = 412 mV | ~0.62 Hz |
| B8 | STM32 ramp | 4096 loop passes | period / 4096 = time per HAL call |

- Better ways: sine **lookup table** instead of `sinf`, a timer trigger + DMA (STM32) or ePWM-synced load (C2000) for an exact rate with no CPU; an RC low-pass filter smooths the steps.

**Redo**
1. Run all four on each board, measure each frequency, fill the table with "measured" next to "expected".
2. Take the real STM32 scope captures (open item for the manual).
3. Twist: STM32 sine from a 100-entry table, triggered by TIM6 at 10 kHz with DMA: predict 100 Hz.

**Viva**
- DAC resolution at 3.3 V? 0.8 mV per LSB.
- Why is the sine slower than the triangle on C2000? `sinf()` runs every sample on top of the 25 us delay.
- Why does B5 change with optimisation level? No delay, so the period is just loop execution time.
- What is the output buffer for? Low output impedance to drive a load; costs swing near the rails.
- Nyquist? Sample rate must be > 2 x the highest frequency you want to reproduce.

### Day 17 · A19 LED_BLINK, A20 GTK, A21 MQTT on STM32MP135, plus Snap7

**Concepts**
- MP135 = Cortex-A7 running OpenSTLinux (Yocto); kernel owns hardware, apps use drivers.
- libgpiod v2: `/dev/gpiochipN` character device, `request_lines` with a consumer name, `gpioinfo` / `gpioset` tools; old sysfs GPIO is deprecated.
- GTK3 via PyGObject: widgets in a Box, signal `connect("clicked", handler)`, `Gtk.main()` event loop, `destroy` to `Gtk.main_quit`; Weston = Wayland compositor on the panel.
- MQTT: publish/subscribe through a broker, topics (`a/b/#`, `+`), QoS 0 (at most once), 1 (at least once, PUBACK), 2 (exactly once, 4-way); retain flag; keep-alive; last will. Port 1883 (8883 with TLS). Paho callbacks `on_connect`, `on_message`, `on_publish`, `loop_forever` / `loop_start`.
- Snap7: S7 PLC read over Ethernet, `db_read(db, start, size)`; INT 2 bytes, DINT/REAL 4 bytes, big-endian; parse with `get_int`/`get_real`.
- Boot flow (study doc on Drive): ROM code, TF-A (BL2), OP-TEE, U-Boot, Linux kernel + device tree, rootfs.

**Redo**
1. `led.py`, `gtk.py`, `mqtt_pub.py`/`mqtt_sub.py` on the board; `gpioinfo` while blinking.
2. Twist: GTK button that toggles the LED through gpiod (joins A19 + A20).
3. Twist: publish the LED state on MQTT and turn the LED on from your phone's MQTT app.

**Viva**
- MCU vs MPU? MPU has MMU and runs Linux, external DDR; MCU runs bare metal/RTOS from internal flash.
- Why not write GPIO registers from user space? The kernel owns the hardware; you go through the driver for safety and sharing.
- MQTT vs HTTP? MQTT keeps one connection, tiny headers, push to subscribers; HTTP is request/response.
- What does QoS 1 guarantee? Delivered at least once; duplicates possible.
- What is a device tree? Data file that tells the kernel what hardware is on the board and where.

### Day 18 · Extras: RTD/MAX31865 (SPI), STM32 ADC, debugging, BLE

**Concepts**
- SPI: SCLK, MOSI, MISO, CS; full duplex; CPOL/CPHA modes (MAX31865 uses mode 1 or 3). Read RTD register: R = code x Rref / 32768 (Rref 430 ohm for PT100); T is about (R/100 - 1) / 0.00385 (Callendar-Van Dusen for accuracy). 2/3/4-wire RTD to cancel lead resistance.
- Debugging: JTAG (TCK/TMS/TDI/TDO) vs SWD (SWDIO/SWCLK); XDS110 on the LaunchPad, ST-LINK on Nucleo; breakpoints (hardware limited in number), step into/over/out, watch/Expressions, Live Expressions, registers view; optimisation can remove or merge variables.
- BLE via ESP32: C2000 SCI to ESP32 UART, ESP32 exposes a BLE service; phone app reads/writes characteristics.

**Redo**
1. Run `F280049C/RTD/main.c`, warm the PT100 with your hand, see temperature rise.
2. Debug drill on `debug.c`: breakpoint, watch `dataArray`, change `globalCounter` live, step into `processArray`.
3. Optional: write the missing `F280049C/ble/main.c` from the class notes (SCI to ESP32).

**Viva**
- SPI vs I2C? SPI faster, full duplex, more pins, no addressing; I2C 2 wires, addressed, slower.
- What is CPOL/CPHA? Clock idle level / which edge samples data.
- Why does a variable show "optimized out"? The compiler kept it in a register or removed it; build with -O0 or make it volatile.

### Day 19-21 · Mock practical, mock viva, buffer
- Day 19: draw 3 experiments by lot (one C2000, one STM32, one kit/Linux). 45 min each from a blank project. Note what you had to look up.
- Day 20: write the formula sheet below **from memory**, then check it. Ask yourself 40 viva questions across all cards.
- Day 21: redo every experiment you could not finish on day 19.

---

## 5. Formula sheet (check yourself on day 20)

| What | Formula | Lab value |
|---|---|---|
| C2000 CPU timer | T = (PRD+1)(TPR+1) / SYSCLK | 2 s, 4 s |
| ePWM TBCLK | SYSCLK / (HSPCLKDIV x CLKDIV) | 50 MHz |
| ePWM up-down | f = TBCLK / (2 TBPRD) | 5 kHz |
| ePWM up-count | f = TBCLK / (TBPRD+1) | |
| C2000 SCI | BRR = LSPCLK / (8 baud) - 1, LSPCLK = 25 MHz | 26, 325 |
| ADC | V = raw / 4095 x 3.3, LSB = 0.806 mV | |
| DAC | Vout = Vref x code / 4096 | |
| STM32 timer PWM | f = TIMclk / ((PSC+1)(ARR+1)), duty = CCR/(ARR+1) | 488.28 Hz, 30.5 % |
| STM32 centre-aligned | f = TIMclk / (2 ARR) (PSC 0) | 20 kHz |
| TIM1 dead time | DT = DTG x t_DTS | 40 x 12.5 ns = 500 ns |
| STM32 PLL | f = HSE / M x N / P | 8/4 x 96/2 = 96 MHz |
| CAN bit | (1 + BS1 + BS2) x prescaler / f_APB1 | 18 x 4 / 36 MHz = 2 us |
| CAN sample point | (1 + BS1) / (1 + BS1 + BS2) | 88.9 % |
| BLDC speed | rpm = changes x 60 000 / (6 x pole pairs x ms) | 4 pole pairs |
| UART bit time | 1 / baud | 8.68 us at 115200 |
| Modbus gap | 3.5 x char time (10 bits/char) | ~3.6 ms at 9600 |

---

## 6. If the exam is sooner

Compress to 7 days, weakest first: (1) B10+B12 motor, (2) B9+B11 CAN with the prescaler fix,
(3) A3+A4 ADC and A8+A9 SCI, (4) A10+A22 Modbus and A17 I2C, (5) A5+A7 ePWM/timer and A15 UART,
(6) A11+A16+A18 RTOS, (7) DAC + MP135 + formula sheet. Drop the twists, keep the rebuild and the viva questions.

## 7. Fix-ups found while making this plan
- `CAN_UART` prescaler 16, must be 4 (B11).
- `motor_speed_auto` and `CAN_UART` live only in the CubeIDE workspace, not in this repo: copy them into `revision/` when you rebuild them.
- CubeIDE `frtos` task priorities do not match the manual's A16 design.
- `STM32F767ZI/dac.c` is a CAPL script, not DAC code.
- `F280049C/ble/main.c` is empty.
