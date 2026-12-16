#include <fstream>
#include <iostream>
#include <unordered_set>
#include <vector>
#include <limits>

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
	//We assume this current row, col is the bottom row of the square
	for (unsigned char left_mid_row{0}; left_mid_row < row; ++left_mid_row)
	{
		for (unsigned char left_mid_col : trees_by_row[left_mid_row])
		{
			if (left_mid_col >= col)
				continue;
			unsigned char left_shift{static_cast<unsigned char>(col - left_mid_col)};
			unsigned char up_shift{static_cast<unsigned char>(row - left_mid_row)};
			if (left_mid_row - left_shift < 0 || col + up_shift > std::numeric_limits<unsigned char>::max())
				continue;
			if (trees_by_row[row - left_shift].contains(static_cast<int>(col + up_shift)) &&
				trees_by_row[row - up_shift - left_shift].contains(static_cast<int>(col - left_shift + up_shift)))
				++num_squares;
		}
	}

	//For non-tilted squares
	for (unsigned char tree : trees_by_row[row])
	{
		int top_row{static_cast<int>(row - (col - tree))};
		if (top_row >= 0 && trees_by_row[top_row].contains(col) && trees_by_row[top_row].contains(tree))
			++num_squares;
	}
	return num_squares;
}
