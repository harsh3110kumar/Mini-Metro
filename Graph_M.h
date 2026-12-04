// Graph_M.h - Header file for the Graph_M class
#ifndef GRAPH_M_H
#define GRAPH_M_H

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <list>
#include <algorithm>
#include <limits>
#include <cmath>
#include <sstream> // For StringTokenizer equivalent

class Graph_M {
public:
    class Vertex {
    public:
        std::unordered_map<std::string, int> nbrs;
    };

    // DijkstraPair needs operator> for std::priority_queue (min-heap with std::greater)
    class DijkstraPair {
    public:
        std::string vname;
        std::string psf;
        int cost;

        // Custom comparison for std::priority_queue (min-heap based on cost)
        // std::priority_queue is a max-heap by default. To make it a min-heap,
        // we use std::greater<DijkstraPair> as the comparator.
        // std::greater expects operator> to be defined, where 'a > b' means 'a' has higher priority.
        // For a min-heap, an element with *lower cost* has *higher priority*.
        // So, `t > other` should return true if `t`'s cost is LESS than `other`'s cost.
        // This makes `std::greater` effectively order by minimum cost.
        bool operator>(const DijkstraPair& other) const {
            return this->cost > other.cost; // Correct for `std::greater` to create min-heap
        }
    };

    class Pair { // Moved Pair definition here for consistency and access
    public:
        std::string vname;
        std::string psf;
        int min_dis;
        int min_time;
    };

    // vtces is now a non-static member, each Graph_M object will have its own map
    std::unordered_map<std::string, Vertex> vtces;

    Graph_M();

    int numVetex();
    bool containsVertex(const std::string& vname);
    void addVertex(const std::string& vname);
    void removeVertex(const std::string& vname);
    int numEdges();
    bool containsEdge(const std::string& vname1, const std::string& vname2);
    void addEdge(const std::string& vname1, const std::string& vname2, int value);
    void removeEdge(const std::string& vname1, const std::string& vname2);
    void display_Map();
    void display_Stations();
    bool hasPath(const std::string& vname1, const std::string& vname2, std::unordered_map<std::string, bool>& processed);
    int dijkstra(const std::string& src, const std::string& des, bool nan);
    std::string Get_Minimum_Distance(const std::string& src, const std::string& dst);
    std::string Get_Minimum_Time(const std::string& src, const std::string& dst);
    std::vector<std::string> get_Interchanges(const std::string& str);

    // These methods are now non-static, as they operate on the instance's vtces
    void Create_Metro_Map(); // Modified: No longer takes Graph_M& g, operates on 'this'
    std::vector<std::string> printCodelist(); // Modified: No longer static

    // Helper function to detect interchanges
    bool isInterchange(const std::string& station1, const std::string& station2);

};

// No global definition for vtces here anymore, as it's a non-static member.

#endif // GRAPH_M_H