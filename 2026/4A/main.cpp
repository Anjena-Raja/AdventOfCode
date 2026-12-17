#include <fstream>
#include <iostream>
#include <string_view>

int numInstructions(std::string_view);
bool isMatch(std::string_view, std::string_view);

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

	unsigned long long int total_instructions{0};
	std::string barcode;
	while (std::getline(inf, barcode))
		total_instructions += numInstructions(barcode);

	std::cout << total_instructions << std::endl;
	return 0;
}

int numInstructions(std::string_view v)
{
	size_t first_q{v.find_first_not_of('?')};
	if (first_q == std::string::npos)
		return 1;

	size_t last_q{v.find_last_not_of('?')};

	std::string_view trimmed{v.substr(first_q, last_q - first_q + 1)};

	for (int i{1}; i < trimmed.length(); ++i)
		if (isMatch(trimmed.substr(0, i), trimmed))
			return i;

	return trimmed.length();
}

bool isMatch(std::string_view pattern, std::string_view target)
{
	std::string mut_pattern{pattern};
	std::string_view comp;
	const int pattern_len{static_cast<int>(pattern.length())};
	int match_i{pattern_len};

	while (match_i < target.length())
	{
		comp = target.substr(match_i, pattern_len);
		for (int j{0}; j < comp.length(); ++j)
		{
			if (mut_pattern[j] != comp[j] && mut_pattern[j] == '?')
				mut_pattern[j] = comp[j];
			else if (mut_pattern[j] != comp[j] && comp[j] != '?')
				return false;
		}
		match_i += pattern_len;
	}
	return true;
}
