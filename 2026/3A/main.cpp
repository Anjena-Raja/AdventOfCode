#include <fstream>
#include <iostream>
#include <unordered_set>
#include <vector>

int additional_squares(unsigned char, unsigned char, const std::vector<std::unordered_set<unsigned char>>&);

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
	int num_squares{0}, row{0};
	std::vector<std::unordered_set<unsigned char>> trees_by_row{};
	while (std::getline(inf, map_line))
	{
		trees_by_row.emplace_back();
		const size_t n{map_line.size()};
		for (unsigned char i{0}; i < n; ++i)
			if (map_line[i] == '#')
			{
				num_squares += additional_squares(row, i, trees_by_row);
				trees_by_row[row].insert(i);
			}
		++row;
	}

	std::cout << num_squares << std::endl;
	return 0;
}

int additional_squares(unsigned char row, unsigned char col, const std::vector<std::unordered_set<unsigned char>>& trees_by_row)
{
	int num_squares{0};
	for (unsigned char tree : trees_by_row[row])
	{
		int top_row{static_cast<int>(row - (col - tree))};
		if (top_row >= 0 && trees_by_row[top_row].contains(col) && trees_by_row[top_row].contains(tree))
			++num_squares;
	}
	return num_squares;
}
