# Visteon Smart Connected Vehicle Instrument Cluster

A software-first prototype of a smart connected vehicle instrument cluster, developed as part of a Visteon project.

## Project Overview

The project aims to develop a connected instrument cluster featuring:

- Battery monitoring
- Fuel level monitoring
- Bluetooth Low Energy (BLE) connectivity
- Smartphone-based navigation instructions
- Turn-by-turn navigation display
- A modern 5-inch display interface

## Current Development Status

- [x] Browser-based dashboard prototype
- [x] LVGL simulator setup
- [x] Initial LVGL dashboard implementation
- [ ] Dynamic sensor integration
- [ ] ESP32-S3 hardware integration
- [ ] BLE communication
- [ ] Android mobile application
- [ ] Hardware testing and validation

## Project Structure

```text
VisteonProject/
├── web-prototype/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── embedded/
│   └── lv_port_pc_vscode/
│       ├── src/
│       ├── configs/
│       ├── ui/
│       ├── lv_conf.h
│       └── lvgl/             # LVGL Git submodule
├── mobile-app/
├── hardware/
├── documentation/
├── .gitignore
├── .gitmodules
└── README.md
```

## Technologies

- HTML, CSS and JavaScript
- C
- LVGL
- CMake
- ESP32-S3 (planned hardware platform)
- Bluetooth Low Energy (planned)
- Android application (planned)

## Important Note

The browser dashboard and simulator currently use simulated values. Actual sensor readings, BLE communication and hardware integration are planned development stages.

## LVGL Dependency

LVGL is included as a Git submodule.

Clone the repository with:

```bash
git clone --recurse-submodules YOUR_REPOSITORY_URL
```

## Project Goal

Develop and demonstrate a connected vehicle instrument cluster integrating embedded graphics, analog sensor monitoring and smartphone connectivity.