<a href="https://erau.edu">
    <img src=".github/Embry-Riddle_Aeronautical_University_seal.svg.png" alt="ERAU Logo" title="ERAU" align="left" height="50" />
</a>

# EagleSat Telemetry & Telecommand System (ESTTS)

[![GitHub tag (latest SemVer)](https://img.shields.io/github/v/tag/jhockersmith/es2-estts-cpp?label=release)](https://github.com/jhockersmith/es2-estts-cpp/releases) 
![Type: application](https://img.shields.io/badge/Type-application-informational?style=flat-square) 
[![license](https://img.shields.io/github/license/jhockersmith/es2-estts-cpp.svg)]()

---

> ✍️ **PROJECT rewritten by [Johnathan Hockersmith](https://github.com/jhockersmith)**  
> Original project maintained by EagleSat at Embry-Riddle Aeronautical University.  
> *This fork and documentation rewrite are not yet officially affiliated with EagleSat — membership pending approval.*

---

## 📖 Overview

This repository contains a modernized version of the **EagleSat Telemetry & Telecommand System (ESTTS)** in C++.  
It provides the foundation for satellite-ground communications, orbit propagation, and pass prediction.

Key features include:

- **SGP4 Orbit Propagation**: Satellite position/velocity from TLEs
- **Pass Prediction**: Acquisition of Signal (AOS), Loss of Signal (LOS), and max elevation
- **Ground Station Tools**: Basic observer and telemetry utilities
- **CMake Build System**: Cross-platform builds with GCC/Clang/MSVC

---

## 📂 Project Structure

