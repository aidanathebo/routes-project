// Datastructures.hh

#ifndef DATASTRUCTURES_HH
#define DATASTRUCTURES_HH

#include <string>
#include <vector>
#include <tuple>
#include <utility>
#include <limits>
#include <algorithm>
#include <functional>
#include <source_location>

// Omat includet
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <cstddef>
#include <set>

// Types for IDs
using StopID = long int;
using RegionID = std::string;
using RouteID = std::string;
using Name = std::string;

// Return values for cases where required thing was not found
RouteID const NO_ROUTE = "!!NO_ROUTE!!";
StopID const NO_STOP = -1;
RegionID const NO_REGION = "!!NO_REGION!!";

// Return value for cases where integer values were not found
int const NO_VALUE = std::numeric_limits<int>::min();

// Return value for cases where name values were not found
Name const NO_NAME = "!!NO_NAME!!";

// Type for a coordinate (x, y)
struct Coord
{
    int x = NO_VALUE;
    int y = NO_VALUE;
};

// Example: Defining == and hash function for Coord so that it can be used
// as key for std::unordered_map/set, if needed
inline bool operator==(Coord c1, Coord c2) { return c1.x == c2.x && c1.y == c2.y; }
inline bool operator!=(Coord c1, Coord c2) { return !(c1==c2); } // Not strictly necessary

struct CoordHash
{
    std::size_t operator()(Coord xy) const
    {
        auto hasher = std::hash<int>();
        auto xhash = hasher(xy.x);
        auto yhash = hasher(xy.y);
        // Combine hash values (magic!)
        return xhash ^ (yhash + 0x9e3779b9 + (xhash << 6) + (xhash >> 2));
    }
};

// Example: Defining < for Coord so that it can be used
// as key for std::map/set
inline bool operator<(Coord c1, Coord c2)
{
    if (c1.y < c2.y) { return true; }
    else if (c2.y < c1.y) { return false; }
    else { return c1.x < c2.x; }
}

// Return value for cases where coordinates were not found
Coord const NO_COORD = {NO_VALUE, NO_VALUE};

// Type for a distance (in metres)
using Distance = int;

// Return value for cases where Distance is unknown
Distance const NO_DISTANCE = NO_VALUE;


// This exception class is there just so that the user interface can notify
// about operations which are not (yet) implemented
class NotImplemented : public std::exception
{
public:
    explicit NotImplemented(std::string const msg = "",
                            const std::source_location location = std::source_location::current())
        : msg_{}
    {
        std::string funcname = location.function_name();
        if (auto namestart = funcname.find_last_of(':'); namestart != std::string::npos)
        { funcname.erase(0, namestart+1); }
        if (auto nameend = funcname.find_first_of('('); nameend != std::string::npos)
        { funcname.erase(nameend, std::string::npos); }
        msg_ = (!msg.empty() ? msg+" in " : "")+funcname+"()";
    }
    virtual const char* what() const noexcept override
    {
        return msg_.c_str();
    }
private:
    std::string msg_;
};

// ---------------------------------------------------------------------------------------
// This is the class you are supposed to implement

class Datastructures
{
public:
    Datastructures();
    ~Datastructures();

    // Estimate of performance: O(1)
    // Short rationale for estimate: Unordered map keeps its size internally, 
    // so no iteration is needed
    int stop_count();

    // Estimate of performance:O(n+r+q+t)
    // Short rationale for estimate: All n stops must be removed
    // from the unordered map and the two sets, and every region also has to be removed, 
    // every route q also has to be removed and all the route entries must be removed
    void clear_all();

    // Estimate of performance: O(n)
    // Short rationale for estimate: Every stop is visited once and appended to the vector
    std::vector<StopID> all_stops();

    // Estimate of performance: O(Log n) on average, O(n) worst case
    // Short rationale for estimate: Checks if the id already exists
    // and inserts it into a hash. Inserting into sets takes O(Log n)
    bool add_stop(StopID id, Name const& name, Coord xy);

    // Estimate of performance: O(1) on average
    // Short rationale for estimate: Finds the stop using its id and 
    // accesses its name 
    Name get_stop_name(StopID);

    // Estimate of performance: O(1) on average
    // Short rationale for estimate:Finds the stop using its id and 
    // acesses its coordinates. Similar to the previous function
    Coord get_stop_coord(StopID id);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(n)
    // Short rationale for estimate: All stops are already stored
    // alphabetically in the set. The function visits every stop once and
    // appends it to the result vector
    std::vector<StopID> stops_alphabetically();

    // Estimate of performance: O(n)
    // Short rationale for estimate: All stops are already stored
    // in coordinate order in the set. The function visits every stop once and
    // appends it to the result vector. Similar to the previous function
    std::vector<StopID> stops_coord_order();

    // Estimate of performance: O(Log n+k), where k is the number of stops with the needed name
    // Short rationale for estimate: The first stop with the needed name is found using lower_bound in O(Log n)
    // and then k stops are visited 
    std::vector<StopID> find_stops(Name const& name);

    // Estimate of performance: O(Log n)
    // Short rationale for estimate: Finding the stop in unordered map
    // takes O(1) and then removing the old name and id takes O(Log n) and 
    // insering the new name and id takes O(log n) 
    bool change_stop_name(StopID id, Name const& newname);

    // Estimate of performance: O(Log n)
    // Short rationale for estimate: Finding the stop in unordered map
    // takes O(1) and then removing the old coordinate and id takes O(Log n) and 
    // insering the new coordinate and id takes O(log n) 
    bool change_stop_coord(StopID id, Coord newcoord);

    // We recommend you implement the operations below only after implementing the ones above

    // Estimate of performance: O(1) 
    // Short rationale for estimate: Checks if the id already exists
    // and inserts it into unordered map. 
    bool add_region(RegionID id, Name const& name);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Finds the region using its id and 
    // accesses its name 
    Name get_region_name(RegionID id);

    // Estimate of performance: O(r), r is the number of regions
    // Short rationale for estimate: Every region is visited once and appended to the vector
    std::vector<RegionID> all_regions();

    // Estimate of performance: O(1)
    // Short rationale for estimate: Finding stops and regions in unordered maps takes O(1),
    // updating parent ID and inserting the stop ID into unordered set also takes O(1)
    bool add_stop_to_region(StopID id, RegionID parentid);

    // Estimate of performance: O(1)
    // Short rationale for estimate: Finding the regions in unordered maps takes O(1),
    // assigning parent ID and appending a subregion into vector also takes O(1)
    bool add_subregion_to_region(RegionID id, RegionID parentid);

    // Estimate of performance: O(1 + h),  h
    // is the number of regions to which a stop belongs
    // Short rationale for estimate: Finding the stop takes O(1) 
    // and visiting each of its regions takes O(h)
    std::vector<RegionID> stop_regions(StopID id);

    // Estimate of performance: O(n)
    // Short rationale for estimate: Every stop is visited once. Calculating distance 
    // takes constant time and sorting 6 elements takes constant time. 
    std::vector<StopID> stops_closest_to(StopID id);

    // Estimate of performance: O(Log n + q + t)
    // Short rationale for estimate: Finding the stop and removing it from unordered map 
    // takes O(1). Removing it from the two sorted sets takes O(Log n) and cupdating all routes 
    // and rebuilding adjacency list takes O(q + t)
    bool remove_stop(StopID id);

    // Estimate of performance: O(s+k), s is the number of regions in the subtree 
    // and k is the number of stops in these regions
    // Short rationale for estimate: DFS visits each of the regions once and each stop within
    // these regions also once. 
    std::pair<Coord, Coord> region_bounding_box(RegionID id);

    // Estimate of performance: O(1+h1+h2)
    // Short rationale for estimate: I use stop_regions to find all the regions that both stops 
    // belong to. Then, I store the regions of the first stop in unordered set and check the 
    // second stop's regions until I find the first common region
    RegionID stops_common_region(StopID id1, StopID id2);

    // Estimate of performance: O(m) 
    // Short rationale for estimate: Checking the route id takes O(1) and checking each of the 
    // stops takes in the route O(m) and inserts them into the adjacency list. 
    bool add_route(RouteID id, std::vector<StopID> stops);

    // Estimate of performance: O(q), where q is the number of routes
    // Short rationale for estimate: Visits each route once 
    // and appends each route ID to the result vector
    std::vector<RouteID> all_routes();

    // Estimate of performance: O(l + 1) where l is the number of stops in the route
    // Short rationale for estimate: Finding the route takes O(1). 
    // Iterating throught the route and removing its outgoing 
    // connections from the adjacency list with routeID takes O(l)
    bool remove_route(RouteID id);

    // Estimate of performance: O(d + 1), where d is the 
    // number of outgoing connections from the stop
    // Short rationale for estimate: Finding stop and adjacencies takes O(1), 
    // and copying d outgoing connections takes O(d)
    std::vector<std::pair<RouteID, StopID>> routes_from(StopID stopid);

    // Estimate of performance: O(l + 1) where l is the number of stops in the route
    // Short rationale for estimate: Finding the route takes O(1) and 
    // copying the stored vector takes O(l)
    std::vector<StopID> route_stops(RouteID id);

    // Estimate of performance: O(q + t), where q is the number of routes
    // and t is the total number of stops  across all routes
    // Short rationale for estimate: clears all routes and their
    // outgoing connections.
    void clear_routes();

    // Estimate of performance: O(V+E) for BFS,
    // where V (vertices) is the number of distinct stops discovered
    // during the BFS and E (edges) is the number of directed connections
    // between consecutive stops examined during the BFS.
    // Short rationale for estimate: BFS discovers each stop at most one time
    // and checks its outgoing connections. Hash table lookups take O(1) and 
    // path reconstruction and distance calculating take at most O(V) 
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_any(StopID fromstop, StopID tostop);

//    // Non-compulsory operations

    // Estimate of performance: O(V+E) for BFS
    // Short rationale for estimate: Reuses journey_any which uses BFS 
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_least_stops(StopID fromstop, StopID tostop);

    // Estimate of performance: O(V+E) 
    // Short rationale for estimate: Recursive DFS visits each stop
    // and examines each outgoing edge at most once. Lookup in unordered sets
    // takes O(1). Insertion and removal take O(1)
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_with_cycle(StopID fromstop);

    // Estimate of performance: O((V+E)log(1 + E))
    // Short rationale for estimate: Dijkstra examines each outgoing
    // edge at most once. Inserting an entry into the priority queue takes O(log(1 + E)). 
    // Hash table lookups take O(1) on average. Reconstructing path takes O(V).
    std::vector<std::tuple<StopID, RouteID, Distance>> journey_shortest_distance(StopID fromstop, StopID tostop);

private:
    // I chose struct because it groups 
    // all information about a single stop together
    // and it easy to access and modify
    struct Stop
    {
        Name name;
        Coord xy;
        RegionID region = NO_REGION;
    };

    



struct CoordOrder
{
    static unsigned long long squared_distance(Coord c)
    {
        long long x = c.x;
        long long y = c.y;

        return static_cast<unsigned long long>(x * x)
            + static_cast<unsigned long long>(y * y);
        }

    bool operator()(const std::pair<Coord, StopID>& a,
                    const std::pair<Coord, StopID>& b) const
    {
        auto d1 = squared_distance(a.first);
        auto d2 = squared_distance(b.first);

        if (d1 != d2)
        {
            return d1 < d2;
        }

        if (a.first.y != b.first.y)
        {
            return a.first.y < b.first.y;
        }

        return a.second < b.second;
    }
 };



    // I use unordered_map because stops have unique IDs
    // and most of the operations access stops using their IDs.
    // Searching and inserting have an average time complexity
    // of O(1). The stops do not need to be stored in any order.
    std::unordered_map<StopID, Stop> stops_;

    // I use a set to keeps stops stored in alphabetical 
    // order. Pairs allow stops to have the same name because 
    // each stop has a unique ID. All stops can be returned 
    // in O(n) time. Insertions and removal take O(Log n) time. 
    std::set<std::pair<Name, StopID>> stops_by_name_;

    // I use a set to keeps stops stored in order by coordinates. 
    // Pairs allow stops to have the same coordinates because 
    // each stop has a unique ID. All stops can be returned 
    // in O(n) time. Insertions and removal take O(Log n) time.
    std::set<std::pair<Coord, StopID>, CoordOrder> stops_by_coord_;


    


    // I use struct to store all the information about regions
    struct Region
        {
            Name name;
            RegionID parent = NO_REGION;
            // insertion, removal and membership lookup O(1) 
            std::unordered_set<StopID> stops;
            // O(1) insertion and O(k) sequential traversal
            std::vector<RegionID> subregions;
};

// I use unordered_map because regions have unique IDs
// and most of the operations access regions using their IDs.
// Searching and inserting have an average time complexity
// of O(1). The stops do not need to be stored in any order.
std::unordered_map<RegionID, Region> regions_;
    
// I use unordered map to store routes because each route 
// can be accessed with its unique id. I use vector for routes because the order of  the stops 
// must be preserved. 
std::unordered_map<RouteID, std::vector<StopID>> routes_;

static std::pair<bool, unsigned long long>
distance_squared(Coord a, Coord b)
{
    long long dx  = static_cast<long long>(a.x) - b.x;
    long long dy = static_cast<long long >(a.y) -  b.y;
    unsigned long long x = dx < 0 ? -dx : dx;
    unsigned long long y =dy < 0 ? -dy : dy;
    unsigned long long x_squared = x*x;
    unsigned long long y_squared = y*y;
    unsigned long long sum = x_squared+ y_squared;
    return {sum<x_squared, sum};

}


// I used an adjacency list to represent the directed transport graph
// Outer unordered map provides O(1) avg lookup by stop ID nd
// the inner unordered multimap supports many outgoing edges with
// the same route ID, since we need to allow for a route to revisit a stop
// Unordered multimap was chosen because it has avg O(1+k) removal
// by route id where k is the number of matching edges
std::unordered_map<StopID, std::unordered_multimap<RouteID, StopID>> outgoing_;


// helper function that adds the directed connections of a route to
// the adjacency list in O(s) avg amortized time. s is the number of 
// stops in the route
void index_route(RouteID const& id, std::vector<StopID> const& stops);


// helper function for journey_any()
static Distance segment_distance(Coord a, Coord b);

bool find_cycle(
    StopID current,
    Distance distance,
    std::unordered_set<StopID>& visited,
    std::unordered_set<StopID>& active,
    std::vector<std::tuple<StopID, RouteID, Distance>>& path
);

};

#endif // DATASTRUCTURES_HH
