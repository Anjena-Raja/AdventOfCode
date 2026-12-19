#include <algorithm>
#include <format>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

void addButtons(const std::string&, std::vector<std::function<int(int)>>&);
std::function<int(int)> buttonStrToFunction(const std::string&);
void applyButtons(const std::unordered_set<int>&, const std::vector<std::function<int(int)>>&, std::unordered_set<int>&);

constexpr int NUM_PRESSES{3};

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
	if (!std::getline(inf, line))
		throw std::invalid_argument("File has invalid format");

	std::vector<std::function<int(int)>> buttons{};
	addButtons(line, buttons);

	std::unordered_set<int> outputs[NUM_PRESSES + 1];
	outputs[0].insert(0);
	for (int i{1}; i <= NUM_PRESSES; ++i)
		applyButtons(outputs[i - 1], buttons, outputs[i]);

	std::unordered_set<int> all_outputs;
	for (const std::unordered_set<int>& output_set : outputs)
		all_outputs.insert_range(output_set);

	std::cout << std::accumulate(all_outputs.begin(), all_outputs.end(), 0) << std::endl;
	return 0;
}

void addButtons(const std::string& line, std::vector<std::function<int(int)>>& buttons)
{
	static const std::regex genericButton(R"(\[[^\[\]]*\])");
	std::for_each(
		std::sregex_iterator(line.begin(), line.end(), genericButton),
		std::sregex_iterator(),
		[&](const std::smatch& button_str) {buttons.push_back(buttonStrToFunction(button_str.str()));}
	);
}

std::function<int(int)> buttonStrToFunction(const std::string& button_str)
{
	static const std::regex button1_pattern(R"(\[(\d+)\])");
	static const std::regex button2_pattern(R"(\[\*(\d+)\])");
	static const std::regex button3_pattern(R"(\[\/(\d+)\])");
	static const std::regex button4_pattern(R"(\[(\d+)->(\d+)\])");
	static const std::regex button5_pattern(R"(\[oct\])");
	static const std::regex button6_pattern(R"(\[bksp\])");
	std::smatch match;

	if (std::regex_match(button_str, match, button1_pattern))
		return [A = std::stoi(match[1].str())](int input) {return 10 * input + A;};
	else if (std::regex_match(button_str, match, button2_pattern))
		return [A = std::stoi(match[1].str())](int input) {return input * A;};
	else if (std::regex_match(button_str, match, button3_pattern))
		return [A = std::stoi(match[1].str())](int input) {return input / A;};
	else if (std::regex_match(button_str, match, button4_pattern))
		return [A = match[1].str()[0], B = match[2].str()[0]](int input) {
			std::string num_str(std::to_string(input));
			std::replace(num_str.begin(), num_str.end(), A, B);
			return std::stoi(num_str);};
	else if (std::regex_match(button_str, match, button5_pattern))
		return [](int input) {return std::stoi(std::format("{:o}", input));};
	else if (std::regex_match(button_str, match, button6_pattern))
		return [](int input) {return input / 10;};
	else
		throw std::invalid_argument("String does not match format of buttons.");
}

void applyButtons(const std::unordered_set<int>& inputs, const std::vector<std::function<int(int)>>& buttons, std::unordered_set<int>& outputs)
{
	for (int input : inputs)
		for (const std::function<int(int)>& button : buttons)
			outputs.insert(button(input));
}

