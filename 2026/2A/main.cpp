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
	int instruction_val, current_val{0}, shift;
	long long int steps{0};
	while (inf >> instruction)
	{
		instruction_val = charInstrToInt(instruction);
		shift = (instruction_val - current_val + NUM_COLORS) % NUM_COLORS;
		shift = shift + (NUM_COLORS - shift) / NUM_COLORS * NUM_COLORS;
		steps += shift;
		current_val = (current_val + shift) % NUM_COLORS;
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
