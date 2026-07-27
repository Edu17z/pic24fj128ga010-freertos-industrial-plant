# PIC24FJ128GA010 — FreeRTOS Industrial Plant

A multitasking embedded system built with **FreeRTOS** on the PIC24FJ128GA010,
simulating a small supervised industrial plant in Proteus. Four concurrent tasks
read a temperature sensor, stream readings to a serial monitor, and raise an
alarm when the temperature crosses a safety threshold — coordinating through
queues, a message buffer, a binary semaphore, and a mutex.

<p align="center">
  <img src="media/demo_alarm.gif" alt="Over-temperature alarm running in Proteus" width="800">
</p>
<p align="center"><em>When the temperature crosses the threshold, the control task releases the semaphore that unblocks the alarm task — lighting the alarm LED and printing an emergency message to the serial monitor.</em></p>

## 🛠️ Technologies Utilized
- **Microcontroller:** PIC24FJ128GA010
- **RTOS:** FreeRTOS
- **Language:** C
- **IDE:** MPLAB X IDE
- **Compiler:** XC16
- **Simulation:** Proteus 8

## 🎮 Features
- **Four concurrent tasks:** sensor (ADC), control, UART, and alarm — each created with a configurable priority to study scheduling behavior.
- **Message queue (sensor → control):** the ADC task sends temperature readings to the control task through a FreeRTOS queue, transmitting only when the value changes.
- **Shared message buffer (control → UART):** the control task forwards readings to the UART task via a message buffer, which prints them to the serial monitor.
- **Binary semaphore (control → alarm):** the alarm task starts blocked on a binary semaphore and is released only by the control task when the temperature exceeds the threshold.
- **Mutex-protected UART:** access to the serial port is shared between the UART and alarm tasks and guarded by a mutex to guarantee mutual exclusion.
- **LM35 temperature sensing:** the ADC reading is converted to degrees Celsius; the alarm trips above `MAX_TEMPERATURE` (47 °C), lighting an alarm LED and printing an emergency message.
- **Stack-overflow detection (extra FreeRTOS feature):** run-time stack checking via `configCHECK_FOR_STACK_OVERFLOW` and a custom `vApplicationStackOverflowHook`. A dedicated task deliberately overflows its stack to demonstrate the mechanism — the hook lights an error LED and reports the offending task's name over UART.

## 🧩 Architecture

The application models the plant as a pipeline of cooperating tasks, each using
the FreeRTOS primitive best suited to its job:

<p align="center">
  <img src="media/architecture.png" alt="Task architecture" width="620">
</p>

- **Sensor → Control:** `Task_ADC` samples the LM35 through the ADC, converts the
  value to Celsius, and pushes it into a **queue**; `Task_Control` receives from
  the queue.
- **Control → UART:** `Task_Control` writes each reading into a shared **message
  buffer**; `Task_UART` drains the buffer and prints to the serial monitor.
- **Control → Alarm:** when a reading exceeds the threshold, `Task_Control`
  releases a **binary semaphore** that unblocks `Task_Alarm`, which lights the
  alarm LED and emits an emergency message. Both `Task_UART` and `Task_Alarm`
  write to the serial port, so UART access is serialized with a **mutex**.

**Priorities and mutual exclusion.** The tasks are assigned different priorities
(control and alarm above the sensor/UART tasks) so the system can be observed
under preemption, and the shared UART and buffer accesses are protected to
verify that mutual exclusion holds under concurrent scheduling.

**Stack-overflow detection.** As the required "feature not covered in class," the
project enables FreeRTOS run-time stack-overflow checking. A demonstration task
intentionally writes past its stack, tripping `vApplicationStackOverflowHook`,
which turns on an error LED and prints the faulting task's name to the serial
monitor — showing how the RTOS can catch a class of hard-to-find bugs at runtime.

<p align="center">
  <img src="media/demo_overflow.gif" alt="Stack-overflow detection hook firing" width="800">
</p>
<p align="center"><em>A task deliberately overflows its stack, tripping the hook: the error LED turns on and the offending task's name is printed over UART.</em></p>

## 🔌 Hardware Interface
| Pin | Function |
|-----|----------|
| AN0 | LM35 temperature sensor — ADC input |
| U1TX / U1RX (UART1) | Serial monitor (9600 baud) |
| RE0 | Alarm LED — over-temperature indicator |
| RE1 | Error LED — stack-overflow indicator |

## 📁 Repository Structure
```
.
├── src/Trabalho_2.X/    # MPLAB X project
│   ├── main.c           # Config bits, task creation, scheduler start
│   ├── user.c/.h        # Application tasks and RTOS objects
│   ├── io.c/.h          # ADC and UART drivers
│   ├── FreeRTOSConfig.h # Kernel configuration
│   └── ...              # FreeRTOS kernel sources and port
├── proteus/             # Proteus 8 simulation project
├── media/               # Architecture diagram and demo
└── docs/                # Assignment specification
```

## 🖥️ How to Simulate
1. Open the project file in `proteus/` with Proteus 8.
2. The `.hex` file should already be loaded into the PIC24FJ128GA010 component. If not, double-click the microcontroller in the schematic, navigate to Program File, and select the generated `.hex`.
3. Run the simulation and open the virtual terminal to watch temperature readings.
4. Raise the LM35 value above 47 °C to trigger the alarm task and its emergency message.

## ⚙️ How to Recompile (Optional)
1. Install MPLAB X IDE and the XC16 Compiler.
2. Open `src/Trabalho_2.X` in MPLAB X (project already targets the PIC24FJ128GA010).
3. Build the project. The generated `.hex` file will be located in the `dist/default/production/` folder.

## 📚 Context
Developed as the second practical project for the Embedded Operating Systems course at UFSC (Universidade
Federal de Santa Catarina) in 2026.
