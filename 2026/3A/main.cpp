#include <fstream>
#include <iostream>
#include <unordered_set>
#include <array>


int main(int argc, char* argv[])
{
	if (argc != 2)
	{
		std::cerr << "Expects one command line argument of input file." << std::endl;
		return 1;
	}

	std::ifstream inf{argv[1]};

	if (!inf)
	{
		std::cerr << "Could not open file." << std::endl;
		return 2;
	}

	std::string map_line{};
	unsigned char i{0};
	std::unordered_set<unsigned char> first_row_trees{};
	std::getline(inf, map_line);
	const unsigned char n{static_cast<unsigned char>(map_line.size())};
	for (unsigned char i{0}; i < n; ++i)
		if (map_line[i] == '#')
			first_row_trees.insert(i);

	std::cout << "N: " << static_cast<int>(n) << std::endl;
	std::cout << "Trees: ";
	for (unsigned char tree : first_row_trees)
		std::cout << static_cast<int>(tree) << ", ";
	std::cout << std::endl;
	return 0;
}

