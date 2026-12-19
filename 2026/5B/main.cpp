#include <algorithm>
#include <format>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <queue>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

void addButtons(const std::string&, std::vector<std::function<int(int)>>&);
std::function<int(int)> buttonStrToFunction(const std::string&);
void processOneButton(std::unordered_set<int>&, std::queue<int>&, const std::vector<std::function<int(int)>>&);

constexpr int MAX_VAL{9999};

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

	std::unordered_set<int> processed{};
	std::queue<int> pending{};
	pending.push(0);

	while (!pending.empty())
		processOneButton(processed, pending, buttons);

	std::cout << std::accumulate(processed.begin(), processed.end(), 0) << std::endl;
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
	static const std::unordered_map<std::string, std::function<int(int, const std::vector<std::string>&)>> regex_to_lambda{
		{R"(\[(\d+)\])", [](int input, const std::vector<std::string>& m) {return 10 * input + std::stoi(m[0]);}},
		{R"(\[\*(\d+)\])", [](int input, const std::vector<std::string>& m) {return input * std::stoi(m[0]);}},
		{R"(\[/(\d+)\])", [](int input, const std::vector<std::string>& m) {return input / std::stoi(m[0]);}},
		{R"(\[(\d+)->(\d+)\])", [](int input, const std::vector<std::string>& m) {
			std::string num_str(std::to_string(input));
			std::replace(num_str.begin(), num_str.end(), m[0][0], m[1][0]);
			return std::stoi(num_str);}},
		{R"(\[oct\])", [](int input, const std::vector<std::string>&) {return std::stoi(std::format("{:o}", input));}},
		{R"(\[bksp\])", [](int input, const std::vector<std::string>&) {return input / 10;}},
	};

	std::smatch match;
	for (const auto& [pattern, lambda] : regex_to_lambda)
	{
		if (std::regex_match(button_str, match, std::regex(pattern)))
		{
			std::vector<std::string> groups(match.begin() + 1, match.end());
			return [lambda, groups](int input) {return lambda(input, groups);};
		}
	}

	throw std::invalid_argument("String does not match format of buttons.");
}

void applyButtons(const std::unordered_set<int>& inputs, const std::vector<std::function<int(int)>>& buttons, std::unordered_set<int>& outputs)
{
	for (int input : inputs)
		for (const std::function<int(int)>& button : buttons)
			outputs.insert(button(input));
}

void processOneButton(std::unordered_set<int>& processed, std::queue<int>& pending, const std::vector<std::function<int(int)>>& buttons)
{
	int proc_val{pending.front()};
	pending.pop();
	for (const std::function<int(int)>& button : buttons)
	{
		int output{button(proc_val)};
		if (output <= MAX_VAL && !processed.contains(output))
			pending.push(output);
	}
	processed.insert(proc_val);
}
