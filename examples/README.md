# Examples

This directory contains the benchmark cases used throughout the paper.

## Organization

The **Modelica source models** for all examples are included in the Modelica library:

```text
framework/M2/Examples/
```

Since the executable Modelica models are integrated into the reusable `M2` library, they are not duplicated in this directory.

Instead, each benchmark case in this directory contains the supporting files required for comparison and model management, including:

* **Simulink source models** used for comparison with the proposed framework.
* **XML configuration files**, including AUTOSAR Dictionary and Mapping information used by the proposed model management framework.
* **AUTOSAR ARXML files** used for importing, synchronizing, and validating AUTOSAR application-layer artifacts.

These files provide the necessary resources for reproducing the experiments and demonstrating the proposed AUTOSAR model management workflow.

## Benchmark Cases

```text
examples/
├── case1_autosar_swc/
├── case2_SWC_Expfcns/
├── case3_Automotive_Throttle_Control_System/
└── case4_Large-scale_AUTOSAR_Model/
```

Each case is organized independently and contains the corresponding Simulink models and configuration artifacts used in the experimental evaluation presented in the paper.
