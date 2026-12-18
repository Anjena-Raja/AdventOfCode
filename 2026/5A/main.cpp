#include <vector>
#include <unordered_set>
#include <functional>
#include <string>
#include <format>
#include <algorithm>
#include <numeric>
#include <iostream>

void applyButtons(const std::unordered_set<int>&, const std::vector<std::function<int(int)>>&, std::unordered_set<int>&);

constexpr int NUM_PRESSES{3};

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
		[](int val) -> int {std::string num_str(std::to_string(val));
			std::replace(num_str.begin(), num_str.end(), '0', '9');
			return std::stoi(num_str);},
		[](int val) -> int {return std::stoi(std::format("{:o}", val));},
		[](int val) -> int {return val / 10;},
	
	};

	std::unordered_set<int> outputs[NUM_PRESSES + 1];
	outputs[0].insert(0);
	for (int i{1}; i <= NUM_PRESSES; ++i)
		applyButtons(outputs[i - 1], buttons, outputs[i]);

	std::unordered_set<int> all_outputs;
	for (std::unordered_set<int> output_set : outputs)
		all_outputs.insert_range(output_set);

	std::cout << std::accumulate(all_outputs.begin(), all_outputs.end(), 0) << std::endl;
	return 0;
}

void applyButtons(const std::unordered_set<int>& inputs, const std::vector<std::function<int(int)>>& buttons, std::unordered_set<int>& outputs)
{
	for (int input : inputs)
		for (const auto& button : buttons)
			outputs.insert(button(input));
}
	
