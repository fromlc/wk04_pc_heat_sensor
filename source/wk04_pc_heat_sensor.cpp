//------------------------------------------------------------------------------
// wk04_pc_heat_sensor.cpp
// 
// Class composition demo with three classes:
//		- PC composes HeatSensor 
//			> In this app design, a HeatSensor instance only exists
//				when it's contained in a PC instance
//			> So a HeatSensor instance has the same lifetime 
//				(scope) as a PC instance
//		- HeatSensor composes CPU and GPU
// 
//		- CPU and GPU are both derived from base class Component as public
//		- Component is a pure virtual class
//				All derived classes must provide member function setRunningTemp()
// 
//		- HeatSensor constructor initializes temp to TEMP_AMBIENT
//		- main() function only interacts with PC class
//		- PC gets temp data from HeaSensor class
//		- HeatSensor class gets temp data from CPU and GPU classes
//		- when main() turns PC power on,
//				HeatSensor sets CPU and GPU temps to running values
//					CPU sets temp to TEMP_RUNNING_CPU
//					GPU sets temp to TEMP_RUNNING_GPU
//		- when main() turns PC power off,
//				HeatSensor sets CPU and GPU temps to ambient value
//					CPU sets temp to TEMP_AMBIENT
//					GPU sets temp to TEMP_AMBIENT
// 
// Author: Prof. Linda C
//------------------------------------------------------------------------------
#include <algorithm>
#include <iostream>
#include <vector>

// constants
//------------------------------------------------------------------------------
constexpr int TEMP_AMBIENT = 70;
constexpr int TEMP_RUNNING_CPU = 95;
constexpr int TEMP_RUNNING_GPU = 105;
//------------------------------------------------------------------------------

class Component
{
protected:
	int temp;
public:
	Component() { temp = TEMP_AMBIENT; }

	int getTemp() const { return temp; }
	void setAmbientTemp() { temp = TEMP_AMBIENT; };

	// pure virtual function, derived classes must provide it
	virtual void setRunningTemp() = 0;
};

class CPU : public Component
//------------------------------------------------------------------------------
{
public:
	CPU() {	}

	void setRunningTemp() { temp = TEMP_RUNNING_CPU; };
};

class GPU : public Component
//------------------------------------------------------------------------------
{
public:
	GPU() { }

	void setRunningTemp() { temp = TEMP_RUNNING_GPU; };
};

class HeatSensor
//------------------------------------------------------------------------------
{
private:
	CPU cpu;
	GPU gpu;
public:
	HeatSensor() { setPowerOffTemps(); }

	// return highest component temp
	int getTemp() const { return std::max(cpu.getTemp(), gpu.getTemp()); }
	
	// set all component temps to running values
	void setPowerOnTemps()
	{
		cpu.setRunningTemp();
		gpu.setRunningTemp();
	}

	// set all component temps to ambient values
	void setPowerOffTemps()
	{
		cpu.setAmbientTemp();
		gpu.setAmbientTemp();
	}
};

class PC
//------------------------------------------------------------------------------
{
private:
	HeatSensor hs;
public:
	PC() {}

	int getTemp() const { return hs.getTemp(); }

	// set all component temps to running values
	void setPowerOn() { hs.setPowerOnTemps(); }
	// set all component temps to ambient value
	void setPowerOff() { hs.setPowerOffTemps(); }
};

// entry point
//------------------------------------------------------------------------------
int main()
{
	PC laptop;

	// display CPU temp when the laptop is off
	std::cout << "Laptop temp when power is off: "
		<< laptop.getTemp() << "\n";

	// turn the laptop on
	laptop.setPowerOn();

	// get highest component temp when the laptop is on
	std::cout << "Laptop temp when power is on: "
		<< laptop.getTemp() << "\n";

	// turn the laptop off
	laptop.setPowerOff();

	return 0;
}
