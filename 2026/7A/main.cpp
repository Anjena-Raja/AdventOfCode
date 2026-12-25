#include "location.hpp"
#include <iostream>

int main()
{
	Location::addLocation("X is at 123,456");
	Location::addLocation("Y is -2,+8 from X");
	Location::addLocation("Z is between X and Y");
	
	std::pair<int, int> loc{Location::lookupCoordinates("X")};
	std::cout << "X: " << loc.first << ", " << loc.second << std::endl;
	loc = Location::lookupCoordinates("Y");
	std::cout << "Y: " << loc.first << ", " << loc.second << std::endl;
	loc = Location::lookupCoordinates("Z");
	std::cout << "Z: " << loc.first << ", " << loc.second << std::endl;
	return 0;
}
