// Datastructures.cc

#include <cstdlib>
#include <cassert>
#include <utility>

#include "datastructures.hh"

#include <random>

#include <cmath>
#include <queue>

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

Distance Datastructures::segment_distance(Coord a, Coord b)
{
    long double dx = static_cast<long double>(a.x) -b.x;
    long double dy = static_cast<long double>(a.y) - b.y;
    return static_cast<Distance>(std::sqrt(dx*dx + dy*dy));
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
    clear_routes();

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

    // Update all data structures to add the new stop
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

    // The stops are already stored alphabetically in the set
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
    // The stops are already stored by coord order in the set
    for (const auto& stop : stops_by_coord_)
    {
        result.push_back(stop.second);
    }

    return result;
}

std::vector<StopID> Datastructures::find_stops(Name const& name)
{
    std::vector<StopID> result;

    // Finds the first stop with the matching name
    auto it =stops_by_name_.lower_bound (
        {name, std::numeric_limits<StopID>::min()} 
    );

    //Look through the entries with the needed name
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
    //Update the name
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
    // Update the coordinates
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

    // A stop can only belong to one region
    if (stop_it->second.region != NO_REGION)
    {
        return false;
    }
    //Add region to stop and stop to region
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
    // Add the parent id and add the subregion to the list of children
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
    // Follow parents from direct parent to root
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
    //Use squared distance, y-coord, and stop id
    using Candidate =std::tuple<
        std::pair<bool, unsigned long long>, int, StopID>;

    // Keep 5 nearest candidates and one temporary entry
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

        //Store at most 6 candidates. Remove the farthest one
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
    auto it =  stops_.find(id);

    if (it == stops_.end())
    {
        return false;
    }
    //Remove the stops from both sets
    stops_by_name_.erase({it->second.name, id});
    stops_by_coord_.erase({it->second.xy, id});
    //Remove the stop from its region
    if (it->second.region != NO_REGION)
    {
        regions_.at(it->second.region).stops.erase(id);
    }
    // Remove it from routes
    for (auto& route : routes_)
    {
        std::erase(route.second, id); }

    //Rebuild direct connections after changing routes
    outgoing_.clear();
    for (const auto& route : routes_)
    {
        index_route(route.first, route.second);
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

    //Initializing extremes to find the box
    int min_x = std::numeric_limits<int>::max();
    int min_y = std::numeric_limits<int>::max();
    int max_x = std::numeric_limits<int>::min();
    int max_y = std::numeric_limits<int>::min();

    bool found_stop = false;
    //Use vector as a LIFO stack for DFS over the region hierarchy
    std::vector<RegionID> pending;
    pending.push_back(id);

    while (!pending.empty())
    {

        RegionID current =pending.back();
        pending.pop_back( );
        const auto& region =regions_.at(current);
        //Update the box using stops directly in the region
        for (StopID stop_id : region.stops)
        {
            Coord xy = stops_.at(stop_id).xy;
            min_x= std::min(min_x, xy.x);
            min_y= std::min(min_y, xy.y);
            max_x= std::max(max_x, xy.x);
            max_y = std::max(max_y, xy.y);
            found_stop = true;
        }

        
        //Check subregions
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
    //Store ancestors of the first stop
    std::unordered_set<RegionID> ancestors;
    for (const RegionID& region : regions1)
    {
        ancestors.insert(region);
    }

    //Checking with the second stops ancestors 
    for (const RegionID& region : regions2)
    {
        if (ancestors.find(region) != ancestors.end())
        {
            return region; }

    }
    return NO_REGION;

}

void Datastructures::index_route(RouteID const& id, std::vector<StopID> const& stops)
{
    //Insert one directed edge for each consecutive pair of stops
    for (std::size_t i = 1; i < stops.size(); ++i)
    {
        StopID from = stops[i - 1];
        StopID to = stops[i];

        outgoing_[from].emplace(id, to);
    }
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
    //Update adjacency list and the route sequence
    index_route(id, stops);
    routes_.emplace(id, stops); 
    return true;   
}

std::vector<RouteID> Datastructures::all_routes()
{
    std::vector<RouteID> result;
    result.reserve(routes_.size());
    for (const auto& route : routes_)
    {
        result.push_back(route.first);
    }
    return result;
}

bool Datastructures::remove_route(RouteID id)
{
    auto it = routes_.find(id);
    if (it == routes_.end())
    {
        return false;
    }

    const auto& stops = it->second;
    // Remove the route's outgoing edges at every source stop
    for (std::size_t i = 1; i < stops.size(); ++i)
    {
        StopID from = stops[i - 1];
        auto outgoing_it = outgoing_.find(from);

        if (outgoing_it !=outgoing_.end())  
        {
            //Erase all edges with this route id
            outgoing_it->second.erase(id);


            if (outgoing_it->second.empty()) {
                outgoing_.erase(outgoing_it);
            }
        }
    }
    routes_.erase(it);
    return true;
}

std::vector<std::pair<RouteID, StopID>> Datastructures::routes_from(StopID stopid)
{
    std::vector<std::pair<RouteID, StopID>> result;
    auto it = outgoing_.find(stopid);



    if (stops_.find(stopid) == stops_.end())
    {
        return {{NO_ROUTE, NO_STOP}};
    }
    if (it == outgoing_.end())
    {
        return result;
    }

    result.reserve(it->second.size());
    for (const auto& connection: it->second)
    {
        result.push_back({
            connection.first,
            connection.second
        }
    );
    }

    
    return result;
}

std::vector<StopID> Datastructures::route_stops(RouteID id)
{
    auto it = routes_.find(id);


    if (it  == routes_.end())
    {
        return {NO_STOP};
    }
    return it->second;
}

void Datastructures::clear_routes()
{
    routes_.clear();
    outgoing_.clear();
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_any(StopID fromstop, StopID tostop)
{
    if (stops_.find(fromstop) == stops_.end() || stops_.find(tostop) == stops_.end())
    {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE }};
    }
    //FIFO queue processes stops in breadth first order 
    // Predecessor map used to store visited stops 
    std::queue<StopID> queue;
    std::unordered_map<StopID, std::pair<StopID, RouteID>> previous;
    previous.emplace(fromstop, std::make_pair(fromstop, NO_ROUTE));
    queue.push(fromstop);
    while (!queue.empty())
    {
        StopID current = queue.front();
        queue.pop();
        if (current== tostop)
        {
            break; }
        auto it = outgoing_.find(current);

        if (it ==outgoing_.end())
        {
             continue;
        }

        for (const auto& connection: it->second)
        {
            const RouteID& route = connection.first;
            StopID next = connection.second;

            // Skip stops that were already discovered
            if (previous.find(next) != previous.end())
            {
                continue;
            }
            //Record predecessor and the route used to reach next stop
            previous.emplace(next, std::make_pair(current, route));

             queue.push(next);
        }
    }

    if (previous.find(tostop) ==previous.end())
    {
        return {};
    }
    //Reconstruct the jurney using predecessor information
    std::vector<std::tuple<StopID, RouteID, Distance>> result;
    StopID current =tostop;

    result.emplace_back(current, NO_ROUTE,  0);
    while (current!= fromstop)
    {
        const auto& parent = previous.at(current);
        result.emplace_back(
            parent.first, parent.second, 0
        );
        current = parent.first;
    }
    std::reverse(result.begin(), result.end());

    Distance total = 0;
    for (std::size_t i = 1; i < result.size(); ++i)
    {
        Coord a = stops_.at(std::get<0>(result[i - 1])).xy;
        Coord b = stops_.at(std::get<0>(result[i])).xy;

        total += segment_distance(a, b);
        std::get<2>(result[i]) = total;
    }

    return result;

}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_least_stops(StopID fromstop, StopID tostop)
{
    return journey_any(fromstop, tostop);
}


//helper function for journey_with_cycle

bool Datastructures::find_cycle(
    StopID current,
    Distance distance,
    std::unordered_set<StopID>& visited,
    std::unordered_set<StopID>& active,
    std::vector<std::tuple<StopID, RouteID, Distance>>& path)
{
    //mark the stop as discovered and active 
    visited.insert(current);
    active.insert(current);

    //Append the stop with its cumulative distance
    path.emplace_back(current, NO_ROUTE, distance);

    auto it = outgoing_.find(current);

    if (it != outgoing_.end())
    {
        for (const auto& connection : it->second)
        {
            RouteID route =connection.first;
            StopID next = connection.second;
            //An edge to an active stop closes a directed cycle
            bool closes_cycle= active.find(next) != active.end();
            if (!closes_cycle && visited.find(next) != visited.end())
            {
                continue;
            }
            // Calculate cumulative distance to the next stop
            Distance next_distance = distance + segment_distance(
                stops_.at(current).xy,
                stops_.at(next).xy );
            std::get<1>(path.back()) = route;
            if (closes_cycle)
            {
                path.emplace_back(next, NO_ROUTE, next_distance);
                return true;
            }
            //Continue DFS recursively
            if (find_cycle(next, next_distance,  visited, active, path))
            {
                 return true;
            }}
    }
    active.erase(current);
    path.pop_back();

    return false;
}



std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_with_cycle(StopID fromstop)
{
    if (stops_.find(fromstop) == stops_.end())
    {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }
    //Tracks all discovered stops
    std::unordered_set<StopID> visited;
    //Tracks stops currenctly active
    std::unordered_set<StopID> active;
    //Preserves journey order 
    std::vector<std::tuple<StopID, RouteID, Distance>> path;

    if (find_cycle(fromstop, 0, visited, active, path))
    {
        return  path;
    }

    return {};  
}

std::vector<std::tuple<StopID, RouteID, Distance>> Datastructures::journey_shortest_distance(StopID fromstop, StopID tostop)
{
    if (stops_.find(fromstop) == stops_.end() ||
        stops_.find(tostop) ==stops_.end())
    {
        return {{NO_STOP, NO_ROUTE, NO_DISTANCE}};
    }
    //Min-priority queue orders entries by cunulative distance, then stop id
    using QueueEntry = std::pair<long long, StopID>;
    std::priority_queue<
        QueueEntry,
        std::vector<QueueEntry>,
        std::greater<QueueEntry>
    > pending;

    //Store the best distances 
    std::unordered_map<StopID, long long> distances;
    // Stores predecessor stops and incoming routes for reconstruction
    std::unordered_map<StopID, std::pair<StopID, RouteID>> previous;
    distances.emplace(fromstop, 0);
    pending.emplace(0, fromstop);

    while (!pending.empty())
    {
        auto [current_distance, current] = pending.top();
        pending.pop();
        // Skip outdated priority queue entries
        if (current_distance != distances.at(current))
        {
            continue;
        }
        if (current == tostop)
        {
            break;}

        auto it = outgoing_.find(current);
        if (it == outgoing_.end())
        {
            continue;
        }
        //Calculate edge weights from current stop coords 
        Coord a = stops_.at(current).xy;
        for (const auto& connection : it->second)
        {
            const RouteID& route =connection.first;
            StopID next = connection.second;

            Coord b = stops_.at(next).xy;

            long long candidate = current_distance+segment_distance(a, b);
            auto known =distances.find(next);
            //Update the distance and predecessor if there is improvement
            if (known == distances.end() ||
                candidate< known->second)
            {
                distances[next] = candidate;

                previous.insert_or_assign(next, std::make_pair(current, route));
                //Insert improved distance 
                pending.emplace(candidate, next);
            }
        }
    }
    if (distances.find(tostop) == distances.end())
    {
        return {};
    }
    std::vector<std::tuple<StopID, RouteID, Distance>> result;

    StopID current = tostop;
    result.emplace_back(
        current,
        NO_ROUTE,
        static_cast<Distance>(distances.at(current))
    );

    while (current != fromstop)
    {
        const auto& parent = previous.at(current);
        current = parent.first;
        result.emplace_back(
            current,
            parent.second,
            static_cast<Distance>(distances.at(current))

        );
    }
    // Reverse the chain to get travel order 
    std::reverse(result.begin(), result.end());
    return result;
}


