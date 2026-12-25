#include "at_location.hpp"

AtLocation::AtLocation(int x, int y) 
	: x_coord{x}, y_coord{y} {}

std::pair<int, int> AtLocation::getCoordinates() const
{
	return std::pair<int, int>(x_coord, y_coord);
}
