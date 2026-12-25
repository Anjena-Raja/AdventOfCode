#include "location.hpp"
#include "at_location.hpp"
#include "between_location.hpp"
#include "from_location.hpp"

#include <regex>
#include <stdexcept>

std::unordered_map<std::string, std::unique_ptr<const Location>> Location::locs;

std::pair<int, int> Location::lookupCoordinates(const std::string& name)
{
	return locs[name]->getCoordinates();
}

void Location::addLocation(std::string_view instruction)
{
	static const std::regex at_pattern(R"(^(.+) is at ([+-]?\d+),([+-]?\d+)$)");
	static const std::regex from_pattern(R"(^(.+) is ([+-]?\d+),([+-]?\d+) from (.+)$)");
	static const std::regex between_pattern(R"(^(.+) is between (.+) and (.+)$)");

	std::string text(instruction);
	std::smatch match;

	if (std::regex_match(text, match, at_pattern))
		locs[match[1].str()] = std::make_unique<AtLocation>(
			std::stoi(match[2].str()), std::stoi(match[3].str()));
	else if (std::regex_match(text, match, from_pattern))
		locs[match[1].str()] = std::make_unique<FromLocation>(
			std::stoi(match[2].str()), std::stoi(match[3].str()), match[4].str());
	else if (std::regex_match(text, match, between_pattern))
		locs[match[1].str()] = std::make_unique<BetweenLocation>(
			match[2].str(), match[3].str());
	else
		throw std::invalid_argument("Instruction has invalid format.");
}
