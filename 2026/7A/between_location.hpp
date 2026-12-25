#ifndef BETWEEN_LOCATION_HPP
#define BETWEEN_LOCATION_HPP

#include "location.hpp"
#include <string>

class BetweenLocation final : public Location
{
	std::string other_1;
	std::string other_2;

public:
	BetweenLocation(std::string o1, std::string o2);
	std::pair<int, int> getCoordinates() const override;
};

#endif 
