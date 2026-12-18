#include <vector>
#include <unordered_set>
#include <functional>
#include <string>
#include <format>
#include <algorithm>
#include <iostream>

void applyButtons(const std::unordered_set<int>&, const std::vector<std::function<int(int)>>&, std::unordered_set<int>&);

int main()
{
	std::vector<std::function<int(int)>> buttons {
		[](int val) -> int {return val * 10 + 4;},
		[](int val) -> int {return val * 9;},
		[](int val) -> int {return val * 10 + 6;},
		[](int val) -> int {return val / 2;},
		[](int val) -> int {std::string num_str(std::to_string(val));
			std::replace(num_str.begin(), num_str.end(), '1', '9');
			return std::stoi(num_str);},
		[](int val) -> int {return val * 7;},
		[](int val) -> int {return std::stoi(std::format("{:o}", val));},
		[](int val) -> int {std::string num_str(std::to_string(val));
			std::replace(num_str.begin(), num_str.end(), '0', '9');
			return std::stoi(num_str);},
		[](int val) -> int {return val / 10;},
	
	};

	std::unordered_set<int> zero_presses{0};
	std::unordered_set<int> one_press{};
	applyButtons(zero_presses, buttons, one_press);
	for (int output : one_press)
		std::cout << output << std::endl;

	return 0;
}

void applyButtons(const std::unordered_set<int>& inputs, const std::vector<std::function<int(int)>>& buttons, std::unordered_set<int>& outputs)
{
	for (int input : inputs)
		for (const auto& button : buttons)
			outputs.insert(button(input));
}
	
