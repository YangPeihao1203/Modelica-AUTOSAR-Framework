# RQ2: Simulation Efficiency

## Overview

This directory contains the experimental data used to evaluate **RQ2 (Simulation Efficiency)** in the paper.

The objective of this experiment is to compare the simulation efficiency of the proposed Modelica-based framework with the Simulink AUTOSAR Blockset across four representative AUTOSAR application models.

## Directory Structure

```text
RQ2_SimulationEfficiency/
├── modelica/                              Simulation screenshots from the Modelica framework
├── simulink/                              Simulation screenshots from the Simulink AUTOSAR Blockset
└── Simulation_Efficiency_Statistics.xlsx  Statistical summary of all simulation results
```

## Experimental Data

The `modelica` and `simulink` directories contain screenshots of the simulation timing information collected from the two environments.

For each benchmark case:

- Three independent simulation runs were performed in both Modelica and Simulink.
- The recorded results include the first simulation and repeated simulations.
- The screenshots preserve the original timing information reported by each simulation environment.

For example:

```text
modelica/
└── 1st_case1_1.png
└── 1st_case1_2.png
└── 1st_case1_3.png
```

represents the three independent runs of the **first simulation** for **Case 1**.

The same organization is adopted for all benchmark cases in both simulation environments.

## Statistical Results

The file

```text
Simulation_Efficiency_Statistics.xlsx
```

contains the statistical analysis used in the paper, including:

- Simulation time collected from all screenshots
- Averaged simulation results
- Comparison between the proposed framework and the Simulink AUTOSAR Blockset
- Data used to generate the efficiency evaluation reported in **RQ2**