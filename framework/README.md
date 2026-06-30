# Framework

This directory contains the complete implementation of the proposed **Modelica-based AUTOSAR framework**, including the Modelica library, model management components, and Julia APIs.

## Directory Structure

```text
framework/
│
├── M2/            Modelica-based AUTOSAR model library
├── GUI/           GUI-based AUTOSAR model management (C++/Qt)
└── JuliaAPI/       XML Schema Definition (XSD) files
```

---

# M2

The `M2` directory contains the open Modelica-based AUTOSAR model library proposed in this work.

```text
📂 M2/ # Encapsulated AUTOSAR model library
├── 📂 VisibleElements/ # Visual modeling elements for drag-and-drop AUTOSAR SWC construction
├── 📂 Examples/ # Modeling examples across automotive, electrical, and mechanical domains
├── 📂 Utilities/ # Utility components and helper functions for model development
├── 📂 AUTOSAR Templates/ # Core modeling templates (e.g., GenericStructure, SWComponentTemplate) based on AUTOSAR standards
└── 📂 MSR/ # Contains class definitions for elements in the Manufacturer Supplier Relationship (MSR)

```

The library provides reusable Modelica components for AUTOSAR application-layer modeling and serves as the foundation for visual modeling, executable simulation, and multi-domain system integration.

---

# GUI

The `GUI` directory contains the source code of the graphical AUTOSAR model management tool.

The project is implemented in **C++** using **Qt** and is developed based on the **MWORKS SDK**. The GUI provides interactive management of Modelica models and supports operations such as creating, modifying, querying, and deleting AUTOSAR application-layer artifacts.

Since the implementation depends on proprietary MWORKS SDK components, the SDK itself is **not included** in this repository. The model management architecture is independent of the SDK, and the GUI implementation can be adapted to other open Modelica environments (e.g., OpenModelica).

---

# JuliaAPI

The `JuliaAPI` directory contains the Julia-based API library for AUTOSAR model management proposed in this paper.

The project follows the standard Julia package structure:

```text
JuliaAPI/
├── docs/             Package documentation
├── src/              Julia APIs and Python implementation
├── test/             Unit tests
├── Manifest.toml     Package dependency snapshot
└── Project.toml      Package configuration
```

The `src` directory contains both the Julia and Python source code. The Julia code provides the external API interfaces exposed to users, while the Python code implements the underlying model management functionalities and business logic.

Together, they provide programmable access to AUTOSAR model management, enabling automated creation, modification, synchronization, and querying of AUTOSAR application-layer artifacts.

---

