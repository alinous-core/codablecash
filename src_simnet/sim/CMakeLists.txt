
set(__src
	CodableSimNet.cpp
	CodableSimNetConfigParamSetup.cpp
	InstanceSimulator.cpp
	SimnetConfigException.cpp
	SimulatorExcetion.cpp
	ZoneInstanceConfig.cpp
	ZoneSimulator.cpp
)
handle_sub(codablecashlib "${__src}" simnet sim)



