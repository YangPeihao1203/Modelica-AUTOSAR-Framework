# RQ4: API Automation

## Overview

This directory contains the experimental materials used to evaluate **RQ4 (API Automation)** in the paper.

The objective of this experiment is to evaluate the efficiency of the proposed Julia-based AUTOSAR model management APIs. The experiments measure the execution time of representative API operations for AUTOSAR Dictionary management, AUTOSAR Mapping management, and Modelica model management across four benchmark cases.

## Directory Structure

```text
RQ4_APIAutomation/
├── API_Automation_Statistics.xlsx     Statistical results used in the paper
├── api_performance_records/           Performance measurement screenshots
├── julia_api_benchmark_scripts/       Julia benchmark scripts
└── README.md
```

## Statistical Results

The file

```text
API_Automation_Statistics.xlsx
```

contains the statistical results reported in the paper, including:

- Average execution time of the three API categories
- Experimental results for all benchmark cases
- Weighted average execution time
- Data used for the figures and quantitative analysis presented in the RQ4 evaluation

## Performance Records

The `api_performance_records` directory contains screenshots of the execution-time measurements collected during the experiments.

For each benchmark case, performance measurements are provided for three categories of APIs:

- **AUTOSAR Dictionary APIs**
- **AUTOSAR Mapping APIs**
- **Modelica Model APIs**

Each benchmark was executed three times, and the recorded screenshots preserve the original timing information used for the statistical analysis.

## Julia Benchmark Scripts

The `julia_api_benchmark_scripts` directory contains the Julia scripts used to benchmark the proposed API library.

Each script measures the execution time of a representative set of API operations by performing three independent runs and computing the average execution time.

The benchmark scripts cover the three API categories proposed in this paper:

- AUTOSAR Dictionary APIs
- AUTOSAR Mapping APIs
- Modelica Model APIs

These scripts correspond directly to the quantitative evaluation presented in the RQ4 section of the paper and can be used to reproduce the reported automation performance results.


The experimental results demonstrate that the proposed API library enables efficient automated management of AUTOSAR models, significantly reducing manual engineering effort while maintaining consistent model management behavior.