// Datastructures.cc

#include <cstdlib>
#include <cassert>
#include <utility>

#include "datastructures.hh"

#include <random>

#include <cmath>

std::minstd_rand rand_engine; // Reasonably quick pseudo-random generator

template <typename Type>
Type random_in_range(Type start, Type end)
{
    auto range = end-start;
    ++range;

    auto num = std::uniform_int_distribution<unsigned long int>(0, range-1)(rand_engine);

    return static_cast<Type>(start+num);
}

// Modify the code below to implement the functionality of the class.
// Also remove comments from the parameter names when you implement
// an operation (Commenting out parameter name prevents compiler from
// warning about unused parameters on operations you haven't yet implemented.)

Datastructures::Datastructures()
{

}

Datastructures::~Datastructures()
{

}

int Datastructures::stop_count()
{
    return static_cast<int>(stops_.size());
}

void Datastructures::clear_all()
{
    stops_by_name_.clear();
    stops_by_coord_.clear();
    stops_.clear();
}

std::vector<StopID> Datastructures::all_stops()
{
    std::vector<StopID> result;
    result.reserve(stops_.size());

    for (const auto& stop : stops_)
    {
        result.push_back(stop.first);
    }

    return result;
}

bool Datastructures::add_stop(StopID id, const Name& name, Coord xy)
{
    if (stops_.find(id) != stops_.end())
    {
        return false;
    }

    stops_.emplace(id, Stop{name, xy});
    stops_by_name_.insert({name, id});
    stops_by_coord_.insert({xy, id});
    return true;

}

Name Datastructures::get_stop_name(StopID id)
{
    auto it = stops_.find(id);

    if (it == stops_.end())
    {
        return NO_NAME;
    }

    return it->second.name;
}

Coord Datastructures::get_stop_coord(StopID id)
{
    auto it = stops_.find(id);

    if (it == stops_.end())
    {
        return NO_COORD;
    }

    return it->second.xy;
}

std::vector<StopID> Datastructures::stops_alphabetically()
{
    std::vector<StopID> result;
    result.reserve( stops_.size());

    for (const auto& stop: stops_by_name_)
    {
        result.push_back(stop.second);
    }

    return result;
}

std::vector<StopID> Datastructures::stops_coord_order()
{
    std::vector<StopID> result;
    result.reserve(stops_.size());
    for (const auto& stop : stops_by_coord_)
    {
        result.push_back(stop.second);
    }

    return result;
}

std::vector<StopID> Datastructures::find_stops(Name const& name)
{
    std::vector<StopID> result;

    auto it =stops_by_name_.lower_bound (
        {name, std::numeric_limits<StopID>::min()}
    );

    while (it != stops_by_name_.end() && it->first == name)
    {

        result.push_back(it->second);
        ++it;
    }


    return result;
}

bool Datastructures::change_stop_name(StopID id, const Name& newname)
{
    auto it = stops_.find(id);
    if (it == stops_.end())
    {
        return false;
    }

    stops_by_name_.erase({it->second.name, id});
    it->second.name  = newname;
    stops_by_name_.insert({newname, id});
    return true;
}

bool Datastructures::change_stop_coord(StopID id, Coord newcoord)
{
    auto it = stops_.find(id);
    if (it == stops_.end())
    {
        return false;
    }

    stops_by_coord_.erase({it->second.xy, id});
    it->second.xy = newcoord;
    stops_by_coord_.insert({newcoord, id});
    return true;
}

bool Datastructures::add_region(RegionID /*id*/, const Name& /*name*/)
{
    // replace with your implementation
    throw NotImplemented();
}

Name Datastructures::get_region_name(RegionID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<RegionID> Datastructures::all_regions()
{
    // replace with your implementation
    throw NotImplemented();
}

bool Datastructures::add_stop_to_region(StopID /*id*/, RegionID /*parentid*/)
{
    // replace with your implementation
    throw NotImplemented();
}

bool Datastructures::add_subregion_to_region(RegionID /*id*/, RegionID /*parentid*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<RegionID> Datastructures::stop_regions(StopID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<StopID> Datastructures::stops_closest_to(StopID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

bool Datastructures::remove_stop(StopID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::pair<Coord,Coord> Datastructures::region_bounding_box(RegionID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

RegionID Datastructures::stops_common_region(StopID /*id1*/, StopID /*id2*/)
{
    // replace with your implementation
    throw NotImplemented();
}


bool Datastructures::add_route(RouteID /*id*/, std::vector<StopID> /*stops*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<RouteID> Datastructures::all_routes()
{
    // replace with your implementation
    throw NotImplemented();
}

bool Datastructures::remove_route(RouteID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::pair<RouteID, StopID>> Datastructures::routes_from(StopID /*stopid*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<StopID> Datastructures::route_stops(RouteID /*id*/)
{
    // replace with your implementation
    throw NotImplemented();
}

void Datastructures::clear_routes()
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_any(StopID /*fromstop*/, StopID /*tostop*/)
{
    // replace with your implementation
    throw NotImplemented();

}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_least_stops(StopID /*fromstop*/, StopID /*tostop*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_with_cycle(StopID /*fromstop*/)
{
    // replace with your implementation
    throw NotImplemented();
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_shortest_distance(StopID /*fromstop*/, StopID /*tostop*/)
{
    // replace with your implementation
    throw NotImplemented();
}


