//------------------------------------------------------------------------------
// wk04_pc_heat_sensor.cpp
// 
// Class composition demo with three classes:
//		- PC composes HeatSensor 
//			> In this app design, a HeatSensor instance only exists
//				when it's contained in a PC instance
//			> So a HeatSensor instance has the same lifetime 
//				(scope) as a PC instance
//		- HeatSensor composes CPU
//	
//		- HeatSensor constructor initializes temp to TEMP_AMBIENT
//		- main() function only interacts with PC class
//		- PC gets temp data from HeaSensor class
//		- HeatSensor class gets temp data from CPU class
//		- when main() turns PC power on, HeatSensor sets CPU temp to TEMP_RUNNING  
//		- when main() turns PC power off, HeatSensor sets CPU temp to TEMP_AMBIENT
// 
// Author: Prof. Linda C
//------------------------------------------------------------------------------
#include <iostream>

// constants
//------------------------------------------------------------------------------
constexpr int TEMP_AMBIENT = 70;
constexpr int TEMP_RUNNING = 95;
//------------------------------------------------------------------------------

class CPU
//------------------------------------------------------------------------------
{
private:
	int temp;
public:
	CPU() { temp = TEMP_AMBIENT; }

	int getTemp() const { return temp; }
	void setTemp(int t) { temp = t; };
};

class HeatSensor
//------------------------------------------------------------------------------
{
private:
	CPU cpu;
public:
	HeatSensor() {}

	int getTemp() const { return cpu.getTemp(); }
	void setTemp(int t) { cpu.setTemp(t); }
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

	void setPowerOn() {	hs.setTemp(TEMP_RUNNING); }
	void setPowerOff() { hs.setTemp(TEMP_AMBIENT); }
};

// entry point
//------------------------------------------------------------------------------
int main()
{
	PC laptop;

	// display CPU temp when the laptop is off
	std::cout << "Laptop CPU temp when power is off: " 
		<< laptop.getTemp() << "\n";

	// turn the laptop on
	laptop.setPowerOn();

	// get CPU temp when the laptop is on
	std::cout << "Laptop CPU temp when power is on: " 
		<< laptop.getTemp() << "\n";

	// turn the laptop off
	laptop.setPowerOff();

	return 0;
}
