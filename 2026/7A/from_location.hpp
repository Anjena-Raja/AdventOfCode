#ifndef FROM_LOCATION_HPP
#define FROM_LOCATION_HPP

#include "location.hpp"
#include <string>

class FromLocation final : public Location
{
	int x_shift;
	int y_shift;
	std::string other_point;

public:
	FromLocation(int x, int y, std::string other);
	std::pair<int, int> getCoordinates() const override;
};

#endif 
