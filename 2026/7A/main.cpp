#include "location.hpp"

#include <fstream>
#include <iostream>

int main(int argc, char* argv[])
{
	if (argc != 2)
	{ std::cerr << "Expects one command line argument of input file." << std::endl;
		return 1;
	}

	std::ifstream inf{argv[1]};

	if (!inf)
	{
		std::cerr << "Could not open file." << std::endl;
		return 2;
	}

	std::string line;

	while (std::getline(inf, line))
		Location::addLocation(line);

	const std::pair<int, int> shovel_loc{Location::lookupCoordinates("SHOVEL")};

	std::cout << shovel_loc.first << ',' << shovel_loc.second << std::endl;

	return 0;
}
