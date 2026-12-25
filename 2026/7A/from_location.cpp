#include "from_location.hpp"

#include <utility>

FromLocation::FromLocation(int x, int y, std::string other)
	: x_shift{x}, y_shift{y}, other_point{std::move(other)} {}

std::pair<int, int> FromLocation::getCoordinates() const
{
	std::pair<int, int> other_coords{lookupCoordinates(other_point)};
	return std::pair<int, int>(other_coords.first + x_shift, other_coords.second + y_shift);
}
