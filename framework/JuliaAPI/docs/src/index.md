# JuliaAutosarFunctions Documentation

### [1.组件创建API](#组件创建API)

| 	API函数名称	 | 	功能	 |
| :------------------------------------------| :-------------------------------------------- |
| 	[autosar.api.create](#autosar.api.create)	     | 	创建或更新映射的 AUTOSAR 组件模型	 |
| 	[autosar.api.delete](#autosar.api.delete)	 | 	删除Simulink 模型的 AUTOSAR 属性和映射	 |
| 	[arxml.importer](#arxml.importer)	 | 	导入软件组件、组合或包	 |
| 	[createComponentAsModel](#createComponentAsModel)	 | 	创建 AUTOSAR ARXML 原子软件的 Simulink 表示元件	 |
| 	[createCompositionAsModel](#createCompositionAsModel)	 | 	创建 AUTOSAR ARXML 软件的 Simulink 表示组成	 |
| 	[getComponentNames](#getComponentNames)	 | 	从 ARXML 获取 AUTOSAR 软件组件名称文件	 |
| 	[updateAUTOSARProperties](#updateAUTOSARProperties)	 | 	使用 AUTOSAR 元素包中的 ARXML 定义更新模型	 |
| 	[updateModel](#updateModel)	 | 	使用 ARXML 更改更新 AUTOSAR 模型	 |

### [2.组件开发API](#组件开发API)

| 	API函数名称	 | 	功能	 |
| :------------------------------------------| :------------------------------------------ |
| 	autosar.api.getSimulinkMapping	 | 	将Simulink 元素映射到 AUTOSAR 元素	 |
| 	addSignal	 | 	将 Simulink 块信号添加到 AUTOSAR 映射	 |
| 	getDataDefaults	 | 	获取 AUTOSAR 组件的默认端到端 （E2E） 保护方法 型	 |
| 	getDataStore	 | 	获取 Simulink 数据存储的 AUTOSAR 映射信息	 |
| 	getDataTransfer	 | 	获取 Simulink 数据传输的 AUTOSAR 映射信息	 |
| 	getFunction	 | 	获取 Simulink 入口点函数的 AUTOSAR 映射信息	 |
| 	getFunctionCaller	 | 	获取 Simulink 函数调用方块的 AUTOSAR 映射信息	 |
| 	getInport	 | 	获取 Simulink inport 的 AUTOSAR 映射信息	 |
| 	getInternalDataPackaging	 | 	获取 AUTOSAR 组件模型的默认内部数据打包	 |
| 	getOutport	 | 	获取 Simulink outport中AUTOSAR 映射信息	 |
| 	getParameter	 | 	获取 Simulink 模型工作空间参数的 AUTOSAR 映射信息	 |
| 	getSignal	 | 	获取 Simulink 块信号的 AUTOSAR 映射信息	 |
| 	getState	 | 	获取 Simulink 块状态的 AUTOSAR 映射信息	 |
| 	mapDataStore	 | 	将 Simulink 数据存储映射到 AUTOSAR 变量	 |
| 	mapDataTransfer	 | 	将 Simulink 数据传输映射到 AUTOSAR 可互运行变量	 |
| 	mapFunction	 | 	将 Simulink 入口点功能映射到 AUTOSAR 可运行和软件地址 方法	 |
| 	mapFunctionCaller	 | 	将 Simulink 函数调用方块映射到 AUTOSAR 客户端端口和操作	 |
| 	mapInport	 | 	将 Simulink inport 映射到 AUTOSAR 端口	 |
| 	mapOutport	 | 	将 Simulink 输出端口映射到 AUTOSAR 端口	 |
| 	mapParameter	 | 	将 Simulink 模型工作空间参数映射到 AUTOSAR 组件参数	 |
| 	mapSignal	 | 	将 Simulink 块信号映射到 AUTOSAR 变量	 |
| 	mapState	 | 	将 Simulink 块状态映射到 AUTOSAR 变量	 |
| 	removeSignal	 | 	从 AUTOSAR 映射中删除 Simulink 块信号	 |
| 	setDataDefaults	 | 	为 AUTOSAR 组件设置默认的端到端 （E2E） 保护方法 型	 |
| 	setInternalDataPackaging	 | 	AUTOSAR 组件模型设置默认内部数据打包	 |
| 	autosar.api.getAUTOSARProperties	 | 	配置 AUTOSAR 软件组件元素和属性	 |
| 	add	 | 	将属性添加到 AUTOSAR 元素	 |
| 	addPackageableElement	 | 	将元素添加到模型中的 AUTOSAR 包	 |
| 	createEnumeration	 | 	从导入的 AUTOSAR 数据创建 Simulink 枚举数据类型定义 元素	 |		
| 	createNumericType	 | 	从导入的 AUTOSAR 数据元素创建 Simulink 数值数据类型定义	 |
| 	delete	 | 	删除AUTOSAR元素	 |
| 	deleteUnmappedComponents	 | 	从模型中删除未映射的 AUTOSAR 零部件	 |
| 	find	 | 	查找AUTOSAR元素	 |
| 	get	 | 	获取 AUTOSAR 元素的属性	 |
| 	set	 | 	设置AUTOSAR元素的属性	 |
| 	autosar.api.syncModel	 | 	使用 Simulink 修改将模型的 Simulink 更新为 AUTOSAR 映射	 |
| 	autosar.api.validateModel	 | 	验证 AUTOSAR 属性和 Simulink 模型的映射	 |
| 	autosar\_ui\_launch	 | 	打开自动搜索词典对话框	 |
| 	autosar\_ui\_close	 | 	关闭自动搜索词典对话框	 |
| 	overflowed	 | 	确定消息队列何时溢出	 |


# 组件创建API
## autosar.api.create
创建或更新映射的 AUTOSAR 组件模型

**语法**

```
autosar.api.create(model)
autosar.api.create(model,mode)
```

**说明**

autosar.api.create（model） 创建或更新映射的 AUTOSAR 软件组件模型模型。默认函数行为取决于模型的映射状态。

- 如果模型未映射到 AUTOSAR 软件组件，则该函数将在默认模式下创建 Simulink® 到 AUTOSAR 的映射。在此映射中，Simulink 输入端口和输出端口映射到具有默认 AUTOSAR 属性的 AUTOSAR 端口。


- 如果模型已映射到AUTOSAR软件组件，则该函数将以增量模式更新现有映射。该函数查找并映射未映射的模型元素，并更新已删除模型元素的 AUTOSAR 字典。

autosar.api.create（model，mode） 额外指定映射模式 — default、init 或 incremental。

**示例**

- 创建默认 AUTOSAR 属性和映射

为 Embedded Coder® 模型创建 AUTOSAR 属性和 Simulink 到 AUTOSAR 映射，其中模型配置参数系统目标文件已从 ert.tlc 更改为 autosar.tlc 或 autosar_adaptive.tlc。将模型输入端口和输出端口映射到具有默认 AUTOSAR 属性的 AUTOSAR 端口。

```
open_system('rtwdemo_counter');
set_param('rtwdemo_counter','SystemTargetFile','autosar.tlc');
autosar.api.create('rtwdemo_counter');
```

- 以增量方式更新映射的AUTOSAR组件以进行模型更改

  对于映射的 AUTOSAR 软件组件模型，请更新映射以考虑增量模型更改。查找并映射未映射的模型元素，并更新已删除模型元素的AUTOSAR字典。

```
open_system('my_autosar_swc');
autosar.api.create('my_autosar_swc','incremental');
```

**输入参数**

model — 为其创建或更新 AUTOSAR 属性和映射的模型

```
要为其创建或更新 AUTOSAR 属性的模型以及 Simulink 到 AUTOSAR 的映射，指定为表示模型名称的句柄、字符向量或字符串标量。

示例：“my_model”
```

mode — 映射模型元素的模式

```
默认模式值取决于模型的映射状态 — 未映射模型的默认模式或映射模型的增量模式值。

指定默认值以创建模型的 AUTOSAR 属性和 Simulink 到 AUTOSAR 的映射。作为映射的一部分，该函数将模型输入端口和输出端口映射到具有默认 AUTOSAR 属性的 AUTOSAR 端口。如果模型已映射，则该函数将覆盖现有映射。

指定 init 为模型创建 AUTOSAR 属性和 Simulink 到 AUTOSAR 的映射。作为映射的一部分，该函数不会映射模型的输入端口和输出端口。如果模型已映射，则该函数将覆盖现有映射。

指定增量以更新映射的 AUTOSAR 软件组件模型中的现有映射。该函数查找并映射未映射的模型元素，并更新已删除模型元素的 AUTOSAR 字典。

示例： 'default'
```

## autosar.api.delete
删除Simulink 模型的 AUTOSAR 属性和映射

**语法**

```
autosar.api.delete(model)
```

**说明**

autosar.api.delete（model） 删除模型的 AUTOSAR 属性和 Simulink® 到 AUTOSAR 的映射。等效于删除对应arxml文件

**示例**

```
删除模型的 AUTOSAR 属性和 Simulink 到 AUTOSAR 的映射。
hModel = 'autosar_swc_counter';
addpath(fullfile(matlabroot,'/examples/autosarblockset/main'));
open_system(hModel);
autosar.api.delete(hModel);
```

**输入参数**

model — 要删除AUTOSAR属性和映射的模型

```
要删除其 AUTOSAR 属性的模型和 Simulink 到 AUTOSAR 的映射，指定为表示模型名称的句柄、字符向量或字符串标量。
Example: 'my_model'
```

## arxml.importer
导入软件组件、组合或包

**语法**

```
ar = arxml.importer(filename)
ar = arxml.importer({filename1,filename2,...,filenameN})
```

**说明**

使用 arxml.importer 函数以受控方式将 AUTOSAR 组件导入 Simulink®。例如，您可以解析由 AUTOSAR 创作工具导出的 AUTOSAR 软件组件描述 XML 文件，然后将该组件导入到 Simulink 模型中。导入组件后，使用组件的 Simulink 表示进行进一步配置、算法开发、C/C++ 代码生成和 ARXML 导出。



**示例**

调用 arxml.importer 函数创建对象 ar，该对象表示 XML 文件 mySWC.arxml、DataTypes.arxml 和 MiscDefs.arxml 中的 AUTOSAR 信息。使用返回的对象导入 AUTOSAR 软件组件 /pkg/swc，并创建组件的初始 Simulink 表示。

```
ar = arxml.importer({'mySWC.arxml','DataTypes.arxml','MiscDefs.arxml'})
createComponentAsModel(ar,'/pkg/swc','ModelPeriodicRunnablesAs','AtomicSubsystem')
```


## createComponentAsModel
创建 AUTOSAR ARXML 原子软件的 Simulink 表示元件

**语法**

```
createComponentAsModel(ar,ComponentName)
[mdl, sts] = createComponentAsModel(ar,ComponentName,Name,Value)
```

**说明**

```
createComponentAsModel（ar，ComponentName） 创建与 AUTOSAR 原子软件组件 ComponentName 相对应的 模型。组件描述是以前从AUTOSAR XML文件导入的AUTOSAR信息的一部分，该文件由arxml.importer对象ar表示。导入程序创建导入的 AUTOSAR 组件的初始 Simulink 表示，其中包含 Simulink 模型元素到 AUTOSAR 组件元素的初始默认映射。初始表示为进一步的AUTOSAR配置和基于模型的设计提供了一个起点。有关详细信息，请参阅 AUTOSAR ARXML 导入程序。

```

**示例**

```
ar = arxml.importer('mySWC.arxml')
createComponentAsModel(ar,'/pkg/swc','ModelPeriodicRunnablesAs','AtomicSubsystem')
```

## createCompositionAsModel
创建 AUTOSAR ARXML 软件的 Simulink 表示组成

**语法**

```
createCompositionAsModel(ar,CompositionName)
[mdl, sts] = createCompositionAsModel(ar,CompositionName,Name,Value)
```

**说明**

```
createCompositionAsModel（ar，CompositionName） 创建一个与 AUTOSAR 软件组合 CompositionName 相对应的 Simulink® 模型。组合描述是以前从 AUTOSAR XML 文件导入的 AUTOSAR 信息的一部分，该文件由 arxml.importer 对象 ar 表示。导入程序创建导入的 AUTOSAR 组合的初始 Simulink 表示。初始表示为进一步的AUTOSAR配置和基于模型的设计提供了一个起点。有关详细信息，请参阅 AUTOSAR ARXML 导入程序。
```

**示例**

```
ar = arxml.importer('ThrottlePositionControlComposition.arxml');
names = getComponentNames(ar,'Composition')
```

**预计结果**

```
names =
  1×1 cell array
    {'/Company/Components/ThrottlePositionControlComposition'}

```

## getComponentNames
从 ARXML 获取 AUTOSAR 软件组件名称文件

**语法**

```
names = getComponentNames(ar)
```

**说明**

names = getComponentNames（ar） 返回在与 arxml.importer 对象 ar 关联的 XML 文件中找到的 AUTOSAR 软件组件的名称。默认情况下，该函数返回原子软件组件的名称，包括应用程序、传感器/执行器、复杂设备驱动程序、ECU 抽象和服务代理软件组件。

**示例**

获取ARXML文件中存在的AUTOSAR原子软件组件的名称。

ARXML 文件位于 matlabroot/examples/autosarblockset/data 中，该文件位于默认的 MATLAB® 搜索路径上。

```
ar = arxml.importer('ThrottlePositionControlComposition.arxml');
names = getComponentNames(ar)
```

```
names =
  5×1 cell array
    {'/Company/Components/Controller'                     }
    {'/Company/Components/ThrottlePositionMonitor'        }
    {'/Company/Components/AccelerationPedalPositionSensor'}
    {'/Company/Components/ThrottlePositionActuator'       }
    {'/Company/Components/ThrottlePositionSensor'         }
```

**输入参数**



由于设计的时候autosar只能包含一个组件所以目前是

getComponentNames只返回一个字符串

G:\MatlabR2021\R2021a\examples\autosarblockset\data

*`matlabroot`*/examples/autosarblockset/data


## updateAUTOSARProperties
使用 AUTOSAR 元素包中的 ARXML 定义更新模型






## updateModel
使用 ARXML 更改更新 AUTOSAR 模型

# 组件开发API