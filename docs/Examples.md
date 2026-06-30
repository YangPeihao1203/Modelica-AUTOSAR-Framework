#  Example Models and Experimental Benchmarks
## 📘 Overview

This document describes the representative MATLAB/Simulink AUTOSAR Blockset models used as reference implementations in the paper **“A Framework for Visual Modeling, Simulation and Management of AUTOSAR Applications Using Modelica”**.  

It serves as a visual reference for:
- Comparison against the corresponding **Modelica-based AUTOSAR models** presented in the M2 library.

Three example models are derived from official AUTOSAR Blockset examples,
and one additional large-scale model is constructed for scalability evaluation， and they are used throughout the experimental evaluation presented in the paper.

In total, four experimental cases are included.

---

## 📂 Included Examples

This record includes four representative AUTOSAR application-layer benchmark cases used throughout the paper:

1. `autosar_swc` — Basic AUTOSAR software component.
2. `swc_expfcns` — AUTOSAR software component with multiple runnables and inter-runnable variables.
3. `Automotive Throttle Control System` — A complete AUTOSAR application composed of five software components:
   - `autosar_swc_throttle_sensor` — Throttle position sensing component.
   - `autosar_swc_monitor` — Monitoring and diagnostic component.
   - `autosar_swc_pedal_sensor` — Pedal position sensing component.
   - `autosar_swc_controller` — Controller component coordinating throttle control logic.
   - `autosar_swc_actuator` — Actuator control component driving the throttle body.
4. `large_scale_autosar_swc_expfcns` — A large-scale AUTOSAR application-layer benchmark consisting of **108 runnable entities**, **211 PPorts**, and **109 inter-runnable variables (IRVs)**. It forms a high-density, deeply interconnected signal-processing chain for evaluating framework scalability and automation capabilities.

Each benchmark corresponds to one experimental case reported in the paper. For every case, this document provides two complementary views:
- **Modelica implementation**, showing the executable AUTOSAR model developed using the proposed framework.
- **MATLAB/Simulink implementation**, showing the corresponding reference model from AUTOSAR Blockset.


---

## 🧩 Example Records

### 1. autosar_swc_Example
- **Description**:  
  Demonstrates an AUTOSAR atomic software component (ASWC) with two periodic runnables (`Runnable_1s` and `Runnable_2s`) running at 1-second and 2-second intervals, respectively. The model supports multitasking for efficient execution. It includes an initialization function that sets an integrator initial value.


- **Location**: `M2/Examples/autosar_swc_Example`  
- **Simulink Official Example**: [Link](https://ww2.mathworks.cn/help/autosar/ug/example-modeling-patterns-for-autosar-runnables.html)

- **Modelica**  
  Model structure:  
  ![](figures/Modelia_autosar_swc.png)  
  Simulation results:  
  ![](figures/modelica_autosar_swc_result.png)

- **Simulink**  
  Model structure:  
  ![](figures/simulink_autosar_swc.png)  
  Simulation results:  
  ![](figures/simulink_autosar_swc_result.png)


---

### 2. Swc_Expfcns_Example
- **Description**:  
  This example, directly comparable to the Simulink official example, models an AUTOSAR application layer software component (SWC) with three RPorts: RPort E (error validation, set to 0 meaning no errors), RPort 1 (gain control with a 1-second sampling period, gain set to 0), and RPort 2 (attenuation factor with a 10-second sampling period, set to 0). The SWC has four PPorts outputting periodic signals at different intervals. The system includes three runnables with sample times of 1 and 10 seconds communicating via Inter-Runnable Variables (IRV).


- **Location**: `M2/Examples/Swc_Expfcns`  
- **Simulink Official Example**: [Link](https://ww2.mathworks.cn/help/autosar/ug/example-model-autosar-runnables-exported.html)

- **Modelica**  
  Model structure:  
  ![](figures/ModelicaFrame.png)  
  Simulation results:  
  ![](figures/ModelicaResult.png)

- **Simulink**  
  Model structure:  
  ![](figures/Simulink.png)  
  Simulation results:  
  ![](figures/SimulinkResult.png)


---

### 3. Automotive Throttle Control System (AUTOSAR)
- **Description**:  
  The `autosar_composition` module models an AUTOSAR-based Automotive Throttle Control System (Throttle-by-Wire) following AUTOSAR architecture principles. It consists of multiple software components (SWCs) such as:

  - TPS_Secondary and TPS_Primary: Two throttle position sensors that normalize hardware inputs.  
  - Monitor: Safety monitoring module for TPS values.  
  - APPSnsr: Accelerator pedal position sensor converting pedal input to a percentage.  
  - Controller: Main controller generating throttle commands based on sensor inputs.  
  - Actuator: Converts commands into hardware control signals.  
  - ThrCmd_HwIO_Value: Output interface representing the final throttle hardware signal.


- **Location**: `M2/Examples/autoar_composition`  
- **Simulink Official Example**: [Link](https://ww2.mathworks.cn/help/autosar/ug/example-modeling-patterns-for-autosar-runnables.html)

- **Modelica**  
  Model structure:  
  ![](figures/modelica_large.png)  

- **Simulink**  
  Model structure:  
  ![](figures/autosar_composition_simulink.png)  

### 4. large_scale_autosar_swc_expfcns
This model is manually extended and is used for scalability experiments. It contains 108 runnable entities, along with a large number of ports and inter-runnable variables (IRVs), and is used to evaluate scalability.

- **Modelica**  
  Model structure:  
  ![](figures/autosar_composition.png)  

- **Simulink**  
  Model structure:  
  ![](figures/8_1.png)  


## 📎 Notes

- The first three models are from official examples of the AUTOSAR Blockset, while the four model is created for scalability experiments.
- These records are used for comparison and validation with the Modelica-based AUTOSAR modeling framework (`M2/Examples`).
- The naming convention follows the same case identifiers as used in the experimental evaluation section of the paper.

---

Last updated: June 2026.
