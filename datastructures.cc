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
    regions_.clear();
    routes_.clear();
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

bool Datastructures::add_region(RegionID id, const Name& name)
{
    if (regions_.find(id) !=  regions_.end())   
    {
        return false;
    } 

    regions_.emplace(id, Region{name,  NO_REGION, {}, {} });
    return true; 
}

Name Datastructures::get_region_name(RegionID id)
{


    auto it = regions_.find(id);
    if (it == regions_.end())
    {
        return NO_NAME;
    }

    return it->second.name;
}

std::vector<RegionID> Datastructures::all_regions()
{
    std::vector<RegionID> result;
    result.reserve(regions_.size());

    for (const auto& region : regions_ )
    {
        result.push_back(region.first);
    }
    return result;
}

bool Datastructures::add_stop_to_region(StopID id, RegionID parentid)
{
    auto stop_it =stops_.find(id);
    auto region_it = regions_.find(parentid);
    if (stop_it == stops_.end() ||
        region_it == regions_.end())
    {
        return false;
    }


    if (stop_it->second.region != NO_REGION)
    {
        return false;
    }

    stop_it->second.region =parentid;
    region_it->second.stops.insert(id);
    return true;

}

bool Datastructures::add_subregion_to_region(RegionID id, RegionID parentid)
{
    auto child_it = regions_.find(id);
    auto parent_it = regions_.find(parentid);
    if (child_it == regions_.end() ||   
        parent_it == regions_.end())    
    {
        return false;  
    }


    if (child_it->second.parent != NO_REGION)
    {
        return false;
    }

    child_it->second.parent =parentid;
    parent_it->second.subregions.push_back(id);
    return true;

}

std::vector<RegionID> Datastructures::stop_regions(StopID id)
{
    auto stop_it = stops_.find(id);
    if (stop_it == stops_.end())
    {
        return  {NO_REGION};
    }


    std::vector<RegionID> result;
    RegionID current = stop_it->second.region;

    while (current != NO_REGION)
    {
        result.push_back(current);
        current =  regions_.at(current).parent;
    }
    return result;

}

std::vector<StopID> Datastructures::stops_closest_to(StopID id)
{
    auto it=stops_.find(id);
    if (it == stops_.end())
    {
        return {NO_STOP};
    }

    Coord reference = it->second.xy;   
    
    using Candidate =std::tuple<
        std::pair<bool, unsigned long long>, int, StopID>;

    std::vector<Candidate> closest;
    closest.reserve(6);  
    for (const auto& stop : stops_)
    {
        if (stop.first==id)
        {   
            continue;
        }

        Coord xy = stop.second.xy;   
        auto distance = distance_squared(reference, xy); 


        closest.push_back({distance, xy.y, stop.first});
        std::sort(closest.begin(),  closest.end());  

        if (closest.size()>5)   
        {
            closest.pop_back( );
        }
    }

    std::vector<StopID> result;
    result.reserve(closest.size());

    for (const auto& candidate : closest)
    {
        result.push_back(std::get<2>(candidate));
    }

    return result;
}

bool Datastructures::remove_stop(StopID id)
{
    auto it = stops_.find(id);
    if (it == stops_.end()) 
    {

        return false;       
    }
    stops_by_name_.erase({it->second.name, id});
    stops_by_coord_.erase({it->second.xy, id});

    if (it->second.region !=NO_REGION)                          
    {
        regions_.at(it->second.region).stops.erase(id);
    }
    for (auto& route : routes_)
    {       
        std::erase(route.second,  id);
    }
    stops_.erase(it);

    return true;    
}

std::pair<Coord,Coord> Datastructures::region_bounding_box(RegionID id)
{
    if (regions_.find(id) == regions_.end())
    {
        return {NO_COORD, NO_COORD};
    }

    int min_x = std::numeric_limits<int>::max();
    int min_y = std::numeric_limits<int>::max();

    int max_x = std::numeric_limits<int>::min();
    int max_y = std::numeric_limits<int>::min();

    bool found_stop = false;

    std::vector<RegionID> pending;
    pending.push_back(id);

    while (!pending.empty())
    {

        RegionID current =pending.back();
        pending.pop_back( );
        const auto& region =regions_.at(current);
        for (StopID stop_id : region.stops)
        {
            Coord xy = stops_.at(stop_id).xy;
            min_x= std::min(min_x, xy.x);
            min_y= std::min(min_y, xy.y);
            max_x= std::max(max_x, xy.x);
            max_y = std::max(max_y, xy.y);
            found_stop = true;
        }

        

        for (const RegionID& subregion : region.subregions)
        {
            pending.push_back(subregion);
        }
    }
    if (!found_stop)
    {

        return {NO_COORD, NO_COORD};
    }
    return {{min_x, min_y}, {max_x, max_y}};
}

RegionID Datastructures::stops_common_region(StopID id1, StopID id2)
{
    std::vector<RegionID> regions1 = stop_regions(id1);          
    std::vector<RegionID> regions2 = stop_regions(id2);      

    if (regions1.empty() || regions2.empty())  
    {
        return NO_REGION;    
    }
    if (regions1.front() == NO_REGION ||
        regions2.front() ==NO_REGION)
    {

        return NO_REGION;  
    }
    std::unordered_set<RegionID> ancestors;
    for (const RegionID& region : regions1)
    {
        ancestors.insert(region);
    }


    for (const RegionID& region : regions2)
    {
        if (ancestors.find(region) != ancestors.end())
        {
            return region; }

    }
    return NO_REGION;

}


bool Datastructures::add_route(RouteID id, std::vector<StopID> stops)
{ 
    if (routes_.find(id) != routes_.end()) 
    {
        return false;  
    }        
    if (stops.size()<2)      
    {
        return false; 
    }
    for (StopID stop_id : stops)  
    {
        if (stops_.find(stop_id) == stops_.end())
        {
            return false; 
        }
    } 
    routes_.emplace(id, stops); 
    return true;   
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


