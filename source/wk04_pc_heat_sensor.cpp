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
//	
//		- HeatSensor constructor initializes temp to TEMP_AMBIENT
//		- main() function only interacts with PC class
//		- PC gets temp data from HeaSensor class
//		- HeatSensor class gets temp data from CPU and GPU classes
//		- when main() turns PC power on, HeatSensor 
//				sets CPU temp to TEMP_RUNNING_CPU
//				sets GPU temp to TEMP_RUNNING_GPU
//		- when main() turns PC power off, HeatSensor
//				sets CPU temp to TEMP_AMBIENT
//				sets GPU temp to TEMP_AMBIENT
// 
// Author: Prof. Linda C
//------------------------------------------------------------------------------
#include <algorithm>
#include <iostream>

// constants
//------------------------------------------------------------------------------
constexpr int TEMP_AMBIENT = 70;
constexpr int TEMP_RUNNING_CPU = 95;
constexpr int TEMP_RUNNING_GPU = 105;
//------------------------------------------------------------------------------

class Component
{
private:
	int temp;
public:
	Component() { temp = TEMP_AMBIENT; }

	int getTemp() const { return temp; }
	void setTemp(int t) { temp = t; };
};

class CPU : public Component
//------------------------------------------------------------------------------
{};

class GPU : public Component
//------------------------------------------------------------------------------
{};

class HeatSensor
//------------------------------------------------------------------------------
{
private:
	CPU cpu;
	GPU gpu;
public:
	// return highest component temp
	int getTemp() const { return std::max(cpu.getTemp(), gpu.getTemp()); }
	
	// set all component temps
	void setTemp(bool powerIsOn)
	{ 
		if (powerIsOn)
		{
			cpu.setTemp(TEMP_RUNNING_CPU);
			gpu.setTemp(TEMP_RUNNING_GPU);
		}
		else
		{
			cpu.setTemp(TEMP_AMBIENT);
			gpu.setTemp(TEMP_AMBIENT);
		}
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
	void setTemp(int t) { hs.setTemp(t); }

	void setPowerOn() { hs.setTemp(true); }
	void setPowerOff() { hs.setTemp(false); }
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
