#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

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

	std::string containerID{};
	std::unordered_map<std::string, unsigned long long int> counts;
	while (inf >> containerID)
		++counts[containerID];
	
	std::string first{""}, second{""}, third{""};
	counts[""] = -1;
	for (const std::pair<std::string, int>& freq : counts)
	{
		if (freq.second < counts[third])
			third = freq.first;
		else 
			continue;

		if (counts[third] < counts[second])
			std::swap(second, third);
		else
			continue;

		if (counts[second] < counts[first])
			std::swap(first, second);
	}
	
	std::cout << std::stoi(first) * std::stoi(second) * std::stoi(third) << std::endl;
	return 0;
}
