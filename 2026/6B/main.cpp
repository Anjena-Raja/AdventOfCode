#include <cmath>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <unordered_set>

void addConnections(const std::string&, std::unordered_map<int, std::unordered_set<int>>&);
std::vector<std::vector<int>> constructGrid(const std::unordered_map<int, std::unordered_set<int>>&);
std::pair<int, int> identifyCoordinates(int, const std::unordered_map<int, std::pair<int, int>>&, const std::vector<std::vector<int>>&);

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

	std::vector<std::vector<int>> grid{constructGrid(connections)};
	std::unordered_map<int, std::pair<int, int>> known {
		{1, std::pair(47, 30)},
		{2, std::pair(29, 59)},
		{3, std::pair(56, 35)}
	};
	std::pair found{identifyCoordinates(2026, known, grid)};

	std::cout << found.first << ',' << found.second << std::endl;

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

std::vector<std::vector<int>> constructGrid(const std::unordered_map<int, std::unordered_set<int>>& connections)
{
	const int n{static_cast<int>(std::sqrt(connections.size()))};
	std::vector<std::vector<int>> grid(n, std::vector<int>(n));

	for (const std::pair<int, std::unordered_set<int>> num_to_connections : connections)
	{
		int node{num_to_connections.first};
		const std::unordered_set<int> connected_nodes{num_to_connections.second};
		if (connected_nodes.size() == 2)
		{
			grid[0][0] = node;
			grid[0][1] = *connected_nodes.begin();
			grid[1][0] = *std::next(connected_nodes.begin());
			break;
		}
	}

	for (int col{1}; col < n; ++col)
		for (int val : connections.at(grid[0][col]))
			if (!connections.at(grid[1][col - 1]).contains(val))
				grid[0][col + 1] = val;
			else if (val != grid[0][col - 1])
				grid[1][col] = val;
	
	for (int row{1}; row < n - 1; ++row)
		for (int col{0}; col < n; ++col)
			for (int val : connections.at(grid[row][col]))
				if (!connections.at(grid[row - 1][col]).contains(val) &&
					(col == 0 || !connections.at(grid[row - 1][col - 1]).contains(val)) && 
					(col == n - 1 || !connections.at(grid[row - 1][col + 1]).contains(val)))
					grid[row + 1][col] = val;

	return grid;
}
std::pair<int, int> identifyCoordinates(int interest_num, const std::unordered_map<int, std::pair<int, int>>& known_coords, const std::vector<std::vector<int>>& grid)
{
	std::unordered_map<int, std::pair<int, int>> position{};
	for (int row{0}; row < grid.size(); ++row)
		for (int col{0}; col < grid[row].size(); ++col)
			position[grid[row][col]] = {row, col};

	std::pair<int, int> local2{position.at(2).first - position.at(1).first,
		position.at(2).second - position.at(1).second};
	std::pair<int, int> interest{position.at(interest_num).first - position.at(1).first,
		position.at(interest_num).second - position.at(1).second};
	const std::pair<int, int> mid2{known_coords.at(2).first - known_coords.at(1).first,
		known_coords.at(2).second - known_coords.at(1).second};

	if (std::abs(local2.first) != std::abs(mid2.first))
	{
		std::swap(local2.first, local2.second);
		std::swap(interest.first, interest.second);
	}

	if (local2.first != mid2.first)
		interest.first = -interest.first;
	if (local2.second != mid2.second)
		interest.second = -interest.second;

	return {interest.first + known_coords.at(1).first,
		interest.second + known_coords.at(1).second};
}
