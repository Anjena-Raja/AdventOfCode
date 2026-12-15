#include <fstream>
#include <iostream>

constexpr int NUM_COLORS{6};
int charInstrToInt(char);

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

	char instruction;
	long long int freqs[NUM_COLORS]{};
	while (inf >> instruction)
		++freqs[charInstrToInt(instruction)];

	long long steps{freqs[0] * NUM_COLORS};
	int prev_color{freqs[0] == 0 ? -1 : 6};
	for (int i{NUM_COLORS - 1}; i > 0; --i)
	{
		if (freqs[i] != 0)
		{
			if (prev_color == -1)
				steps += i;
			else
				steps += 6 - (prev_color - i);
			steps += (freqs[i] - 1) * NUM_COLORS;
			prev_color = i;
		}
	}

	std::cout << steps << std::endl;
	return 0;
}

int charInstrToInt(char instruction)
{
	switch (instruction)
	{
	case 'r':
		return 0;
	case 'o':
		return 1;
	case 'y':
		return 2;
	case 'g':
		return 3;
	case 'b':
		return 4;
	case 'v':
		return 5;
	default:
		return -1;
	}
}
