#include "between_location.hpp"

#include <utility>

BetweenLocation::BetweenLocation(std::string o1, std::string o2)
	: other_1{std::move(o1)}, other_2{std::move(o2)} {}

std::pair<int, int> BetweenLocation::getCoordinates() const
{
	std::pair<int, int> o1_coords {lookupCoordinates(other_1)};
	std::pair<int, int> o2_coords {lookupCoordinates(other_2)};
	return std::pair<int, int>((o1_coords.first + o2_coords.first) / 2, (o1_coords.second + o2_coords.second) / 2);
}
