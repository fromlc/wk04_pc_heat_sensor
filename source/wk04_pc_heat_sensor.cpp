//------------------------------------------------------------------------------
// wk04_pc_heat_sensor.cpp
// 
// Class composition demo:
//		- PC composes HeatSensor 
//			> In this app design, a HeatSensor instance only exists
//				when it's contained in a PC instance
//			> So a HeatSensor instance has the same lifetime 
//				(scope) as a PC instance
//	
//		- HeatSensor constructor initializes temp to TEMP_AMBIENT
//		- main() function only interacts with PC class
//		- PC gets temp data from HeaSensor class
//		- when main() turns PC power on, HeatSensor temp becomes TEMP_RUNNING  
//		- when main() turns PC power off, HeatSensor temp becomes TEMP_AMBIENT
// 
// Author: Prof. Linda C
//------------------------------------------------------------------------------
#include <iostream>

// constants
//------------------------------------------------------------------------------
constexpr int TEMP_AMBIENT = 70;
constexpr int TEMP_RUNNING = 95;
//------------------------------------------------------------------------------

class HeatSensor
//------------------------------------------------------------------------------
{
private:
	int temp;
public:
	HeatSensor() { temp = TEMP_AMBIENT; }

	int getTemp() const { return temp; }
	void setTemp(int t) { temp = t; };
};

class PC
//------------------------------------------------------------------------------
{
private:
	HeatSensor hs;
	bool power;
public:
	PC() { power = false; }

	int getTemp() const { return hs.getTemp(); }
	void setTemp(int t) { hs.setTemp(t); }

	void setPower(bool p) 
	{
		power = p; 

		if (power)
			hs.setTemp(TEMP_RUNNING);
		else
			hs.setTemp(TEMP_AMBIENT);
	}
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
	laptop.setPower(true);

	// get CPU temp when the laptop is on
	std::cout << "Laptop CPU temp when power is on: " 
		<< laptop.getTemp() << "\n";

	// turn the laptop off
	laptop.setPower(false);

	return 0;
}
