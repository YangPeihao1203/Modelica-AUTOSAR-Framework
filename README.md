# A Framework for Visual Modeling, Simulation and Management of AUTOSAR Applications Using Modelica

## Overview

This repository provides the complete implementation and experimental materials accompanying the paper:

> **A Framework for Visual Modeling, Simulation and Management of AUTOSAR Applications Using Modelica**

The repository presents an open and extensible framework for AUTOSAR application-layer engineering based on Modelica. It integrates **visual modeling**, **executable simulation**, and **AUTOSAR model management** into a unified environment, enabling both graphical and programmatic development workflows.

Compared with traditional AUTOSAR development environments, the proposed framework supports open Modelica-based modeling, seamless multi-domain integration, XML-based model management, and automated manipulation of AUTOSAR artifacts through GUI- and API-based interaction mechanisms.

---

# Repository Structure

```
📂 framework/                 Core implementation of the proposed framework
│
├── 📂 M2/                    Modelica-based AUTOSAR model library
├── 📂 GUI/                   GUI-based AUTOSAR model management tools
└── 📂 JuliaAPI/              Julia-based APIs for automated model management

📂 examples/                  Example AUTOSAR application models
│
├── 📂 case1_autosar_swc/
├── 📂 case2_SWC_Expfcns/
├── 📂 case3_Automotive_Throttle_Control_System/
└── 📂 case4_Large-scale_AUTOSAR_Model/

📂 experiments/               Experimental data used in the paper
│
├── 📂 RQ1_BehaviorConsistency/
├── 📂 RQ2_SimulationEfficiency/
├── 📂 RQ3_ModelManagement/
└── 📂 RQ4_APIAutomation/


📂 docs/                      Quick start guide and example descriptions

📂 figures/                   Figures used in the documentation
```

---

# Framework Components

## Modelica-based AUTOSAR Library

The `framework/M2` directory contains the open AUTOSAR model library developed in this work.

It provides reusable Modelica components for AUTOSAR application-layer modeling, including software components, ports, interfaces, runnable entities, and communication mechanisms. The library serves as the foundation for visual modeling and executable simulation while naturally supporting integration with models from other engineering domains.

---


## AUTOSAR Model Management

The framework includes the complete source code for AUTOSAR model management.

The implementation is organized into three parts:

- **`framework/GUI/`** – C++ implementation of the GUI-based AUTOSAR model management tools.
- **`framework/JuliaAPI/`** – Julia-based API library for programmable AUTOSAR model management and automation.

Together, these components provide a unified mechanism for managing and synchronizing executable Modelica models, AUTOSAR configuration artifacts, and standard ARXML resources.

---

## Example Models

The `examples` directory contains the representative AUTOSAR application models used throughout the paper.

Each case is organized into separate subdirectories containing the corresponding:

- **Modelica models** for the proposed framework
- **Simulink models** for comparison with the Simulink AUTOSAR Blockset

These example models can be used to reproduce the visual modeling, simulation, and comparative experiments presented in the paper.

---

## Experimental Materials

The `experiments` directory contains all experimental data used in the paper.

The materials are organized according to the four research questions:

- **RQ1:** Behavioral consistency evaluation
- **RQ2:** Simulation efficiency evaluation
- **RQ3:** GUI/API-based model management evaluation
- **RQ4:** API automation efficiency evaluation

The repository includes simulation outputs, benchmark models, XML configuration files, automation scripts, and experimental results to facilitate reproducibility.

---

# Quick Start

A quick start guide is available in:

```
docs/QuickStart.md
```

It explains how to:

- install the required environment
- load the Modelica library
- run the example models
- reproduce the experiments
- use the GUI and Julia APIs

---

# Main Features

- Open and extensible Modelica-based AUTOSAR framework
- Visual modeling of AUTOSAR application-layer software
- Executable simulation with multi-domain integration
- XML-based AUTOSAR model management
- GUI-based interactive engineering
- Julia-based programmable APIs
- Standard AUTOSAR ARXML synchronization
- Comprehensive experimental validation and reproducible benchmark data

---

# Installation

## Requirements

- MWORKS Sysplorer
- Modelica Standard Library (MSL 4.0.0)
- Julia (for API automation)
- Python 3.11 (for evaluation scripts)
- Qt 5.x (for GUI Management )
- C++ (for GUI Management)

Additional software requirements are described in:


---

# Citation

If you use this repository in your research, please cite:

```bibtex
@article{XXXX,
  title={A Framework for Visual Modeling, Simulation and Management of AUTOSAR Applications Using Modelica},
  journal={xxx},
  year={2026}
}
```

---

# License

This project is released under the AGPL License.

See the `LICENSE` file for details.