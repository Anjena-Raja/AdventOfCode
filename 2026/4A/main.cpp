#include <iostream>
#include <string_view>

int numInstructions(std::string_view);

int main()
{
	return 0;
}

int numInstructions(std::string_view v)
{
	size_t first_q{v.find_first_not_of('?')};
	if (first_q == std::string::npos)
		return 1;

	size_t last_q{v.find_last_not_of('?')};

	std::string_view trimmed{v.substr(first_q, last_q - first_q + 1)};

	return trimmed.length();
}
