#ifndef AT_LOCATION_HPP
#define AT_LOCATION_HPP

#include "location.hpp"

class AtLocation final : public Location
{
	int x_coord;
	int y_coord;

public:
	AtLocation(int x, int y);
	std::pair<int, int> getCoordinates() const override;
};

#endif 
