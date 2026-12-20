#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <unordered_set>

void addConnections(const std::string&, std::unordered_map<int, std::unordered_set<int>>&);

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
	std::unordered_map<int, std::unordered_set<int>> connections{};

	while (std::getline(inf, line))
		addConnections(line, connections);

	for (const std::pair<int, std::unordered_set<int>> num_and_connections : connections)
	{
		std::cout << num_and_connections.first << ": ";
		for (int num : num_and_connections.second)
			std::cout << num << ", ";
		std::cout << std::endl;
	}

	return 0;
}

void addConnections(const std::string& line, std::unordered_map<int, std::unordered_set<int>>& connections)
{
	static const std::regex source_pattern(R"((\d+)-)");
	static const std::regex nums_pattern(R"([-,](\d+))");

	std::smatch match;
	std::regex_search(line, match, source_pattern);
	const int source{std::stoi(match[1].str())};

	std::for_each(
		std::sregex_iterator(line.begin(), line.end(), nums_pattern),
		std::sregex_iterator(),
		[&](const std::smatch& num_str) {
			const int connect_num{std::stoi(num_str[1].str())};
			connections[source].insert(connect_num);
			connections[connect_num].insert(source);
		}
	);
}
