# My Projects: Robotics, Embedded Systems and Hardware

Robots, automation and hardware I have built since 2021, all completed and working. Each one was programmed, tested on the real hardware and debugged until it ran reliably.

> **About the code:** the original source code for these projects was lost. Everything in [`code/`](code) is a **restored version written in 2026** and has **not yet been tested on hardware**. The robots themselves were built, tested and run back then, as the photos show.

| Project | Year | Tech |
| :--- | :--- | :--- |
| [Line Follower](#line-follower) | 2024 | Arduino, C++, 5-channel IR array |
| [Maze Solver](#maze-solver) | | Arduino, C++, ultrasonic sensors, PID |
| [Autonomous Sumo Bot](#autonomous-sumo-bot) | 2022 | Arduino, C++, ultrasonic sensor, servo |
| [Smart Irrigation System](#smart-irrigation-system) | 2023 | Arduino Mega, soil-moisture sensor, pump, LCD |
| [Boats and Catamaran](#boats-and-catamaran) | 2021–2025 | Arduino, Bluetooth, FlySky RC, 3D printing |
| [RC Cars](#rc-cars) | 2021–2023 | Arduino Uno, HC-05, RoboRemo, FlySky, L298N |
| [Custom ARGB PC Controller](#custom-argb-pc-controller) | 2025 | Arduino, C++, ALA library, Serial/COM |
| [Raspberry Pi Projects](#raspberry-pi-projects) | | Raspberry Pi 4, Pico W, Linux, HTTP |
| [Aerodynamic Glider](#aerodynamic-glider) | 2023 | No electronics |

---

## Line Follower

A competition robot that follows a line at speed using a 5-channel IR sensor array. With it I finished in the **top 10** in the line-follower category at Turkmenistan's national Youth Robot Technology Competition (Ministry of Education, Ashgabat, December 2024). Good sensors were almost impossible to find locally, so most of the work went into getting reliable readings from the hardware I had.

<p><img src="pictures/line-follower-2024.jpg" width="320" alt="Line follower robot, competition number 35"></p>

**Tech:** Arduino • C++ • 5-channel IR sensor array • motor driver

**Code (restored version, untested):** [code/line_follower](code/line_follower/line_follower.ino), PD control with sensor calibration.

## Maze Solver

Navigates a maze on its own using three ultrasonic sensors and PID control to keep its distance from the walls and choose its path in real time.

**Tech:** Arduino • C++ • 3 ultrasonic sensors • PID control

**Code (restored version, untested):** [code/maze_solver](code/maze_solver/maze_solver.ino), PID wall centring with the left-hand rule at junctions.

## Autonomous Sumo Bot

A combat robot that hunts its opponent. An ultrasonic sensor on a fast servo sweeps the arena like a radar, and reactive logic locks on, tracks and pushes. Edge detection was limited by the sensors available, so the work focused on tracking and attack logic.

<p>
<img src="pictures/sumo-bot-2022-1.jpg" width="260" alt="Early sumo bot build">
<img src="pictures/sumo-bot-2022-2.jpg" width="200" alt="Sumo bot number 15">
<img src="pictures/sumo-bot-2022-3.jpg" width="260" alt="Sumo bot with servo-mounted ultrasonic sensor">
</p>

**Tech:** Arduino Uno/Nano • C++ • ultrasonic sensor • servo

**Code (restored version, untested):** [code/sumo_bot](code/sumo_bot/sumo_bot.ino), a non-blocking state machine (search, track, attack, edge escape). The 2022 original was built in mBlock and was too heavy to run from it, so it had to be uploaded from the Arduino IDE; this is a rewrite in plain C++.

## Smart Irrigation System

Monitors soil moisture and runs a pump when the plant needs water, with an LCD readout and battery power. It ran at **100% uptime** during deployment.

<p>
<img src="pictures/smart-irrigation-2023-1.jpg" width="220" alt="Smart irrigation system with pump and plant">
<img src="pictures/smart-irrigation-2023-2.jpg" width="220" alt="Pump and Arduino Mega">
<img src="pictures/smart-irrigation-2023-3.jpg" width="300" alt="System running next to the plant">
</p>

**Tech:** Arduino Mega • C++ • soil-moisture sensor • pump • LCD

**Code (restored version, untested):** [code/smart_irrigation](code/smart_irrigation/smart_irrigation.ino), watering in short pulses with a soak time so the plant is never flooded.

## Boats and Catamaran

- **Bluetooth-controlled competition catamaran:** built for a competition and performed well in testing before a hardware failure.
- **FlySky RC boat (2025):** built with a team member. I wrote all the steering and motor-control code and designed and 3D-printed the propeller and most custom parts, including the submerged motor housing.

<p>
<img src="pictures/boat-2021.jpg" width="200" alt="Early boat build">
<img src="pictures/boat-2022-1.jpg" width="200" alt="Boat with servo rudder and batteries">
<img src="pictures/boat-2023-1.jpg" width="280" alt="Hull with DC motor and drive shaft">
</p>

**Tech:** Arduino Uno • Bluetooth • FlySky RC • servo • DC motor • 3D printing

**Code (restored versions, untested):** [code/rc_boat_flysky](code/rc_boat_flysky/rc_boat_flysky.ino) (rudder servo and motor with signal-loss failsafe) and [code/bluetooth_catamaran](code/bluetooth_catamaran/bluetooth_catamaran.ino) (differential thrust, stops when the phone disconnects).

## RC Cars

Two mechanically identical four-wheel-drive cars with different control systems: HC-05 Bluetooth with a RoboRemo Android interface, and a FlySky radio receiver. Both run on Arduino Uno with L298N motor drivers and separate battery supplies. My first project in wireless control and motor drivers.

<p><img src="pictures/rc-car-2021.jpg" width="220" alt="Four-wheel-drive car chassis"></p>

**Tech:** Arduino Uno • C++ • HC-05 • RoboRemo • FlySky • L298N

**Code (restored versions, untested):** [code/rc_car_bluetooth](code/rc_car_bluetooth/rc_car_bluetooth.ino) and [code/rc_car_flysky](code/rc_car_flysky/rc_car_flysky.ino) (receiver pulses read with interrupts, arcade mixing, failsafe).

## Custom ARGB PC Controller

ARGB controllers were not available in local shops, so I built one. An Arduino with the ALA (Arduino Lighting Animation) library drives the PC's addressable fan lighting, with real-time brightness and colour control from a terminal over the COM port.

**Tech:** Arduino • C++ • ALA library • Serial/COM

**Code (restored version, untested):** [code/argb_pc_controller](code/argb_pc_controller/argb_pc_controller.ino), commands like `mode rainbow`, `color 0 120 255`, `bright 160` over the COM port.

## Raspberry Pi Projects

- **[Dorm committee server](https://github.com/abdy-007/pi-flutter-django-server):** a task tracker for my dormitory committee, with a Flutter Web frontend and a Django REST API, cross-built on a desktop and deployed to a Raspberry Pi (ARM64) with Docker, Nginx and Gunicorn.
- **Pico W web server:** a small web server on a Raspberry Pi Pico W that switches room lighting from any browser on the local network.

**Tech:** Raspberry Pi Pico W • Raspberry Pi 4 • Linux • Docker • Django • Flutter • HTTP

**Code (restored version, untested):** [code/pico_w_web_server](code/pico_w_web_server/main.py), MicroPython web page with ON/OFF buttons for the light relay.

## Aerodynamic Glider

A glider with no electronics, built to test lift-to-drag ratio and structural stability.

<p><img src="pictures/glider-2023.jpg" width="320" alt="Glider on sand"></p>

## Repair Lab

Micro-soldering and mechanical repair, including restoring damaged RC flight hardware.

---

**Toolkit:** Arduino (Uno, Nano, Mega) • Raspberry Pi 4 and Pico W • C++ • Python • UART/Serial • Bluetooth • HTTP • ultrasonic, IR and soil-moisture sensors • 3D printing • laser cutting

More about me: [github.com/abdy-007](https://github.com/abdy-007)
