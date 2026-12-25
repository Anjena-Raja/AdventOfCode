#ifndef LOCATION_HPP
#define LOCATION_HPP

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

class Location
{
protected:
	static std::unordered_map<std::string, std::unique_ptr<const Location>> locs;

public:
	virtual ~Location() = default;
	virtual std::pair<int, int> getCoordinates() const = 0;

	static void addLocation(std::string_view instruction);
	static std::pair<int, int> lookupCoordinates(const std::string& name);
};

#endif 
