# RQ3: Model Management

## Overview

This directory contains the materials used to evaluate **RQ3 (Model Management)** in the paper.

The experiment demonstrates the effectiveness of the proposed AUTOSAR model management framework through both **GUI-based** and **Julia API-based** interactions. Both approaches operate on the same XML-based configuration, ensuring consistent management and synchronization of AUTOSAR application-layer artifacts.

## Directory Structure

```text
RQ3_ModelManagement/
├── management_records/           Screenshots of GUI-based model management
├── Swc_Expfcns_configuration.xml XML configuration used in the experiment
└── management_test.jl            Julia script for API-based model management
```

## XML Configuration

The file

```text
Swc_Expfcns_configuration.xml
```

contains the AUTOSAR configuration used in the RQ3 case study. It serves as the underlying model management representation for both the GUI-based management tool and the Julia API library.

## GUI-based Model Management

The `management_records` directory contains screenshots illustrating the GUI-based management process.

The screenshots include:

- `Dictionary*.png` — management of AUTOSAR Dictionary elements
- `Mapping*.png` — management of AUTOSAR Mapping information

These screenshots correspond to the graphical operations presented in the RQ3 evaluation section of the paper.

## API-based Model Management

The file

```text
management_test.jl
```

contains the Julia script used to demonstrate API-based model management for the same AUTOSAR configuration.

The script performs representative management operations through the proposed Julia API library, illustrating that GUI-based and API-based interactions operate consistently on the shared XML-based model representation.