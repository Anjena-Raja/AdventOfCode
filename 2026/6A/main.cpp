#include <array>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <unordered_set>

constexpr int MAX_CONNECTIONS{4};

void addConnections(const std::string&, std::unordered_map<int, std::unordered_set<int>>&);
void initializeConnectionCounts(std::array<std::unordered_set<int>, MAX_CONNECTIONS + 1>&, const std::unordered_map<int, std::unordered_set<int>>&);
void removeEdges(std::unordered_map<int, std::unordered_set<int>>&, std::array<std::unordered_set<int>, MAX_CONNECTIONS + 1>&);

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
	std::array<std::unordered_set<int>, MAX_CONNECTIONS + 1> num_connections{};

	while (std::getline(inf, line))
		addConnections(line, connections);

	initializeConnectionCounts(num_connections, connections);

	while (connections.size() > 1)
		removeEdges(connections, num_connections);

	std::cout << *num_connections[0].begin() << std::endl;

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

void initializeConnectionCounts(std::array<std::unordered_set<int>, MAX_CONNECTIONS + 1>& num_connections, const std::unordered_map<int, std::unordered_set<int>>& connections)
{
	for (const std::pair<int, std::unordered_set<int>>& num_to_connections : connections)
	{
		const int source{num_to_connections.first};
		const std::unordered_set<int>& connected_nodes{num_to_connections.second};
		num_connections[connected_nodes.size()].insert(source);
	}
}

void removeEdges(std::unordered_map<int, std::unordered_set<int>>& connections, std::array<std::unordered_set<int>, MAX_CONNECTIONS + 1>& num_connections)
{
	std::unordered_set<int> edge_vals{};
	for (int i{0}; i < MAX_CONNECTIONS; ++i)
		edge_vals.merge(num_connections[i]);

	for (int edge_num : edge_vals)
	{
		for (int connected_node : connections[edge_num])
			if (!edge_vals.contains(connected_node))
			{
				num_connections[connections[connected_node].size()].erase(connected_node);
				num_connections[connections[connected_node].size() - 1].insert(connected_node);
				connections[connected_node].erase(edge_num);
			}
		connections.erase(edge_num);
	}
}
