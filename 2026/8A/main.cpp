#include <fstream>
#include <iostream>
#include <regex>
#include <string>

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

	static const std::regex seed_pattern(R"(Seed: (.*))");
	static const std::regex start_pattern(R"(Password start: (\d+))");
	static const std::regex length_pattern(R"(Password length: (\d+))");

	std::string seed;
	int start;
	int length;
	
	std::string line;
	std::smatch match;

	std::getline(inf, line);
	std::regex_match(line, match, seed_pattern);
	seed = match[1].str();

	std::getline(inf, line);
	std::regex_match(line, match, start_pattern);
	start = std::stoi(match[1].str());

	std::getline(inf, line);
	std::regex_match(line, match, length_pattern);
	length = std::stoi(match[1].str());


	const int min_gen_length{start + length};

	std::string gen_str{seed};
	for (int n{1}; gen_str.length() < min_gen_length; ++n)
	{
		gen_str += gen_str.substr(n - 1, n);
		std::reverse(gen_str.end() - n, gen_str.end());
	}

	std::cout << gen_str.substr(start - 1, length) << std::endl;

	return 0;
}
