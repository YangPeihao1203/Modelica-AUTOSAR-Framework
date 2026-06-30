# Quick Start

This document provides a quick guide for using the proposed framework, including:

- Visual modeling and executable simulation using the Modelica library
- GUI-based AUTOSAR model management
- Julia API-based automation

---

# 1. Visual Modeling and Simulation

## Prerequisites

The framework has been validated using the following environments.

- Windows 10/11 (64-bit)
- MWORKS Sysplorer (recommended)
- OpenModelica 1.25.1 (open-source alternative)
- Modelica Standard Library 4.0.0

---

## Running with MWORKS Sysplorer (Recommended)

### Step 1. Open the Modelica Library

Open **MWORKS Sysplorer**, then select

```
File → Open
```

and load

```
framework/M2/package.mo
```

The loading procedure is illustrated below.

![](figures/image.png)

![](figures/image2.png)

After loading, the Modelica library should appear as follows.

![](figures/image3.png)

---

### Step 2. Run an Example

Open one of the example models under

```
M2/Examples/
```

For example,

```
AUTOSAR_HeadLamp
```

Set the simulation stop time to **20 s**, then click **Run Simulation**.

![](figures/image4.png)

The simulation results should be similar to the following.

![](figures/image5.png)

More example models are available in
`docs/Examples.md`.

---

## Running with OpenModelica

If MWORKS Sysplorer is unavailable, the framework can also be executed using **OpenModelica 1.25.1**.

### Step 1. Install OpenModelica

Download and install OpenModelica 1.25.1.

> It is recommended that the installation path contains no spaces.

---

### Step 2. Load the Library

Open **OMEdit**, then select

```
File → Open Model/Library File(s)
```

Load

```
framework/M2/package.mo
```

![](figures/image6.png)

![](figures/image7.png)

---

### Step 3. Run an Example

Open any example model under

```
M2/Examples/
```

Set the stop time to **20 s**.

![](figures/image8.png)

Run the simulation.

![](figures/image9.png)

Simulation variables can then be inspected in the Variables Browser.

![](figures/image10.png)

---

# 2. GUI-based AUTOSAR Model Management

Besides visual modeling, the framework provides a GUI for managing AUTOSAR application-layer artifacts.

The GUI is implemented using **Qt/C++** and integrated into the Modelica environment as a plugin. Although developed as a plugin, the GUI itself is independent and can also be executed as a standalone application after adapting the underlying SDK interfaces.

After loading the Modelica project, click the highlighted toolbar button below.

![](figures/GUI.png)

The management interface will appear, providing graphical operations for:

- AUTOSAR Dictionary management
- AUTOSAR Mapping management
- Modelica model management

The GUI implementation is available in

```
framework/GUI/
```

---

# 3. Julia API-based Automation

For automated workflows, the framework also provides a Julia package named

```
JuliaAutosarFunctions
```

which exposes programmable APIs for AUTOSAR model management.

---

## Step 1. Install Julia

The APIs can be used in

- Syslab
- Visual Studio Code with the Julia extension

---

## Step 2. Import the Local Package

Open the Julia package manager and select the local package.

![](figures/api1.png)

Choose

```
framework/JuliaAPI
```

as the package directory.

---

## Step 3. Install the Package

After importing, the package will appear in the project.

![](figures/api2.png)

Right-click the package and select **Install**.

![](figures/api3.png)

---

## Step 4. Use the APIs

After installation, the package can be imported directly.

```julia
using JuliaAutosarFunctions
```

The package provides APIs for:

- AUTOSAR Dictionary management
- AUTOSAR Mapping management
- Modelica model generation
- ARXML synchronization
- Automated model manipulation

Example scripts are available in

```
experiments/RQ4_APIAutomation/julia_api_scripts_for_time_count/
```

These scripts reproduce all API automation experiments reported in the paper.