// Graph_M.cpp - Implementation file for the Graph_M class
#include "Graph_M.h"

#include <queue>      // NOW ESSENTIAL for std::priority_queue
#include <limits>
#include <algorithm>  // For std::transform, std::sort
#include <sstream>    // For std::stringstream
#include <functional> // For std::greater in priority_queue

// Using namespace std for brevity in the implementation file
using namespace std;

// No global definition for Graph_M::vtces here anymore.
// It's now a non-static member, defined within each Graph_M object.

Graph_M::Graph_M() {
    // This constructor now correctly clears the 'vtces' map belonging to *this specific instance*
    // of Graph_M. This is the desired behavior for a non-static member.
    this->vtces.clear();
}

int Graph_M::numVetex() {
    // Access 'vtces' using 'this->' or directly, as it's a member of the current object.
    return this->vtces.size();
}

bool Graph_M::containsVertex(const string& vname) {
    // Access 'vtces' using 'this->' or directly.
    return this->vtces.count(vname) > 0;
}

void Graph_M::addVertex(const string& vname) {
    // Access 'vtces' using 'this->' or directly.
    if (this->vtces.find(vname) == this->vtces.end()) {
        this->vtces[vname] = Vertex();
    }
}

void Graph_M::removeVertex(const string& vname) {
    // Access 'vtces' using 'this->' or directly.
    auto it = this->vtces.find(vname);
    if (it == this->vtces.end()) {
        return;
    }

    // Get the vertex to be removed
    Vertex& vtx_to_remove = it->second;

    // Remove edges from its neighbors to this vertex
    for (const auto& pair : vtx_to_remove.nbrs) {
        const string& nbr_vname = pair.first;
        if (this->vtces.count(nbr_vname) > 0) { // Ensure neighbor exists
            this->vtces.at(nbr_vname).nbrs.erase(vname);
        }
    }

    // Finally, remove the vertex itself
    this->vtces.erase(it);
}

int Graph_M::numEdges() {
    int count = 0;
    // Access 'vtces' using 'this->' or directly.
    for (const auto& pair : this->vtces) {
        count += pair.second.nbrs.size();
    }
    return count / 2; // Each edge is stored twice (once for each vertex)
}

bool Graph_M::containsEdge(const string& vname1, const string& vname2) {
    // Access 'vtces' using 'this->' or directly.
    auto it1 = this->vtces.find(vname1);
    auto it2 = this->vtces.find(vname2);

    // Check if both vertices exist and if vname1 has vname2 as a neighbor
    return (it1 != this->vtces.end() && it2 != this->vtces.end() && it1->second.nbrs.count(vname2) > 0);
}

void Graph_M::addEdge(const string& vname1, const string& vname2, int value) {
    // Access 'vtces' using 'this->' or directly.
    auto it1 = this->vtces.find(vname1);
    auto it2 = this->vtces.find(vname2);

    // Check if both vertices exist and if edge doesn't already exist
    if (it1 == this->vtces.end() || it2 == this->vtces.end() || it1->second.nbrs.count(vname2) > 0) {
        return;
    }

    it1->second.nbrs[vname2] = value;
    it2->second.nbrs[vname1] = value;
}

void Graph_M::removeEdge(const string& vname1, const string& vname2) {
    // Access 'vtces' using 'this->' or directly.
    auto it1 = this->vtces.find(vname1);
    auto it2 = this->vtces.find(vname2);

    if (it1 == this->vtces.end() || it2 == this->vtces.end() || it1->second.nbrs.count(vname2) == 0) {
        return;
    }

    it1->second.nbrs.erase(vname2);
    it2->second.nbrs.erase(vname1);
}

void Graph_M::display_Map() {
    cout << "\t Delhi Metro Map" << endl;
    cout << "\t------------------" << endl;
    cout << "----------------------------------------------------\n" << endl;

    vector<string> keys;
    // Access 'vtces' using 'this->' or directly.
    for (const auto& pair : this->vtces) {
        keys.push_back(pair.first);
    }
    sort(keys.begin(), keys.end());

    for (const string& key : keys) {
        string str = key + " =>\n";
        // Access 'vtces' using 'this->' or directly.
        const Vertex& vtx = this->vtces.at(key);

        vector<string> vtx_nbrs_keys;
        for (const auto& nbr_pair : vtx.nbrs) {
            vtx_nbrs_keys.push_back(nbr_pair.first);
        }
        sort(vtx_nbrs_keys.begin(), vtx_nbrs_keys.end());

        for (const string& nbr : vtx_nbrs_keys) {
            str = str + "\t" + nbr + "\t";
            if (nbr.length() < 16)
                str = str + "\t";
            if (nbr.length() < 8)
                str = str + "\t";
            str = str + to_string(vtx.nbrs.at(nbr)) + "\n";
        }
        cout << str << endl;
    }
    cout << "\t------------------" << endl;
    cout << "---------------------------------------------------\n" << endl;
}

void Graph_M::display_Stations() {
    cout << "\n***********************************************************************\n" << endl;
    vector<string> keys;
    // Access 'vtces' using 'this->' or directly.
    for (const auto& pair : this->vtces) {
        keys.push_back(pair.first);
    }
    sort(keys.begin(), keys.end());

    int i = 1;
    for (const string& key : keys) {
        cout << i << ". " << key << endl;
        i++;
    }
    cout << "\n***********************************************************************\n" << endl;
}

bool Graph_M::hasPath(const string& vname1, const string& vname2, unordered_map<string, bool>& processed) {
    if (containsEdge(vname1, vname2)) {
        return true;
    }

    processed[vname1] = true;

    // Ensure vertex exists before trying to access its neighbors
    // Access 'vtces' using 'this->' or directly.
    auto it = this->vtces.find(vname1);
    if (it == this->vtces.end()) {
        return false; // Vertex not found
    }
    const Vertex& vtx = it->second;

    for (const auto& nbr_pair : vtx.nbrs) {
        const string& nbr = nbr_pair.first;
        if (processed.find(nbr) == processed.end()) { // If not processed
            if (hasPath(nbr, vname2, processed)) {
                return true;
            }
        }
    }
    return false;
}

// Dijkstra's algorithm for shortest distance (nan = false) or shortest time (nan = true)
int Graph_M::dijkstra(const string& src, const string& des, bool nan) {
    int final_cost = 0;

    std::priority_queue<DijkstraPair, std::vector<DijkstraPair>, std::greater<DijkstraPair>> pq;

    std::unordered_map<string, int> min_cost_to_node;
    std::unordered_map<string, string> path_string_to_node;


    // Access 'vtces' using 'this->' or directly.
    for (const auto& entry : this->vtces) {
        min_cost_to_node[entry.first] = numeric_limits<int>::max();
        path_string_to_node[entry.first] = "";
    }

    min_cost_to_node[src] = 0;
    path_string_to_node[src] = src;
    pq.push({src, src, 0});

    while (!pq.empty()) {
        DijkstraPair rp = pq.top();
        pq.pop();

        if (rp.cost > min_cost_to_node[rp.vname]) {
            continue;
        }

        if (rp.vname == des) {
            final_cost = rp.cost;
            break;
        }

        // Access 'vtces' using 'this->' or directly.
        const Vertex& v = this->vtces.at(rp.vname);
        for (const auto& nbr_pair : v.nbrs) {
            const string& nbr = nbr_pair.first;
            int edge_weight = nbr_pair.second;

            int new_calculated_cost;
            if (nan) {
                // Calculate time cost: travel time + interchange penalty (only if actual interchange)
                int travel_time = 40 * edge_weight; // 40 seconds per km
                int interchange_penalty = this->isInterchange(rp.vname, nbr) ? 120 : 0; // 2 minutes only for interchanges
                new_calculated_cost = rp.cost + travel_time + interchange_penalty;
            } else {
                new_calculated_cost = rp.cost + edge_weight;
            }

            if (new_calculated_cost < min_cost_to_node[nbr]) {
                min_cost_to_node[nbr] = new_calculated_cost;
                path_string_to_node[nbr] = rp.psf + "   " + nbr;
                pq.push({nbr, path_string_to_node[nbr], new_calculated_cost});
            }
        }
    }
    return final_cost;
}

string Graph_M::Get_Minimum_Distance(const string& src, const string& dst) {
    std::priority_queue<DijkstraPair, std::vector<DijkstraPair>, std::greater<DijkstraPair>> pq;
    std::unordered_map<string, int> min_cost_to_node;
    std::unordered_map<string, string> path_string_to_node;

    // Access 'vtces' using 'this->' or directly.
    for (const auto& entry : this->vtces) {
        min_cost_to_node[entry.first] = numeric_limits<int>::max();
        path_string_to_node[entry.first] = "";
    }

    min_cost_to_node[src] = 0;
    path_string_to_node[src] = src;
    pq.push({src, src, 0});

    while (!pq.empty()) {
        DijkstraPair rp = pq.top();
        pq.pop();

        if (rp.cost > min_cost_to_node[rp.vname]) {
            continue;
        }

        if (rp.vname == dst) {
            return rp.psf + "   " + to_string(rp.cost);
        }

        // Access 'vtces' using 'this->' or directly.
        const Vertex& v = this->vtces.at(rp.vname);
        for (const auto& nbr_pair : v.nbrs) {
            const string& nbr = nbr_pair.first;
            int edge_weight = nbr_pair.second;
            int new_calculated_cost = rp.cost + edge_weight;

            if (new_calculated_cost < min_cost_to_node[nbr]) {
                min_cost_to_node[nbr] = new_calculated_cost;
                path_string_to_node[nbr] = rp.psf + "   " + nbr;
                pq.push({nbr, path_string_to_node[nbr], new_calculated_cost});
            }
        }
    }
    return "No path found between " + src + " and " + dst + "   0";
}

string Graph_M::Get_Minimum_Time(const string& src, const string& dst) {
    std::priority_queue<DijkstraPair, std::vector<DijkstraPair>, std::greater<DijkstraPair>> pq;
    std::unordered_map<string, int> min_cost_to_node;
    std::unordered_map<string, string> path_string_to_node;

    // Access 'vtces' using 'this->' or directly.
    for (const auto& entry : this->vtces) {
        min_cost_to_node[entry.first] = numeric_limits<int>::max();
        path_string_to_node[entry.first] = "";
    }

    min_cost_to_node[src] = 0;
    path_string_to_node[src] = src;
    pq.push({src, src, 0});

    while (!pq.empty()) {
        DijkstraPair rp = pq.top();
        pq.pop();

        if (rp.cost > min_cost_to_node[rp.vname]) {
            continue;
        }

        if (rp.vname == dst) {
            double minutes = ceil(static_cast<double>(rp.cost) / 60);
            return rp.psf + "   " + to_string(static_cast<int>(minutes));
        }

        // Access 'vtces' using 'this->' or directly.
        const Vertex& v = this->vtces.at(rp.vname);
        for (const auto& nbr_pair : v.nbrs) {
            const string& nbr = nbr_pair.first;
            int edge_weight = nbr_pair.second;
            
            // Calculate time cost: travel time + interchange penalty (only if actual interchange)
            int travel_time = 40 * edge_weight; // 40 seconds per km
            int interchange_penalty = this->isInterchange(rp.vname, nbr) ? 120 : 0; // 2 minutes only for interchanges
            int new_calculated_cost = rp.cost + travel_time + interchange_penalty;

            if (new_calculated_cost < min_cost_to_node[nbr]) {
                min_cost_to_node[nbr] = new_calculated_cost;
                path_string_to_node[nbr] = rp.psf + "   " + nbr;
                pq.push({nbr, path_string_to_node[nbr], new_calculated_cost});
            }
        }
    }
    return "No path found between " + src + " and " + dst + "   0";
}

// Helper function to detect if moving between two stations requires an interchange
bool Graph_M::isInterchange(const string& station1, const string& station2) {
    // Extract line codes from station names
    size_t tilde_pos1 = station1.find('~');
    size_t tilde_pos2 = station2.find('~');
    
    if (tilde_pos1 == string::npos || tilde_pos2 == string::npos) {
        return false; // Invalid station format
    }
    
    string line_code1 = station1.substr(tilde_pos1 + 1);
    string line_code2 = station2.substr(tilde_pos2 + 1);
    
    // If line codes are the same, no interchange needed
    if (line_code1 == line_code2) {
        return false;
    }
    
    // Handle multi-line stations (e.g., Rajiv Chowk~BY)
    // Check if one line code contains the other (e.g., 'BY' contains 'B' and 'Y')
    if (line_code1.length() > 1 && line_code1.find(line_code2) != string::npos) {
        return false; // Moving within a combined line
    }
    if (line_code2.length() > 1 && line_code2.find(line_code1) != string::npos) {
        return false; // Moving within a combined line
    }
    
    // Different lines, interchange required
    return true;
}

std::vector<std::string> Graph_M::get_Interchanges(const std::string& str) {
    std::vector<std::string> arr;
    std::string s_copy = str;
    std::string token;
    size_t pos = 0;
    std::vector<std::string> res;
    std::string delimiter = "   "; // Three spaces as generated by DijkstraPair.psf

    while ((pos = s_copy.find(delimiter)) != std::string::npos) {
        token = s_copy.substr(0, pos);
        res.push_back(token);
        s_copy.erase(0, pos + delimiter.length());
    }
    res.push_back(s_copy); // Add the last token

    // The last element is the total cost/time. Extract it.
    std::string total_value_str = res.back();
    res.pop_back(); // Remove total value from res vector

    if (res.empty()) {
        arr.push_back(total_value_str); // Only total value available
        arr.push_back("0"); // No interchanges
        return arr;
    }

    // Add stations and interchange information
    arr.push_back(res[0]); // First station of the path
    int count = 0; // Interchange count

    for (size_t i = 1; i < res.size(); ++i) {
        std::string current_station_full = res[i];
        size_t tilde_pos_curr = current_station_full.find('~');
        std::string current_line_code = (tilde_pos_curr != std::string::npos) ? current_station_full.substr(tilde_pos_curr + 1) : "";

        if (i > 0) {
            std::string prev_station_full = res[i-1];
            size_t tilde_pos_prev = prev_station_full.find('~');
            std::string prev_line_code = (tilde_pos_prev != std::string::npos) ? prev_station_full.substr(tilde_pos_prev + 1) : "";

            if (!prev_line_code.empty() && !current_line_code.empty() && prev_line_code != current_line_code) {
                // Check for multi-line stations (e.g., Rajiv Chowk~BY)
                // If previous line code contains current line code, it's not a change (e.g., from 'BY' to 'Y')
                bool is_true_interchange = true;
                if (prev_line_code.length() > 1) { // Potentially a combined line code
                    if (prev_line_code.find(current_line_code) != std::string::npos) {
                        is_true_interchange = false; // Moving within a combined line, not an interchange
                    }
                }

                if (is_true_interchange) {
                    arr.push_back("Change from " + prev_line_code + " Line to " + current_line_code + " Line at " + current_station_full.substr(0, tilde_pos_curr));
                    count++;
                }
            }
        }
        arr.push_back(current_station_full); // Add the station itself
    }

    arr.push_back(std::to_string(count)); // Add interchange count
    arr.push_back(total_value_str); // Add total distance/time back

    return arr;
}

// Create_Metro_Map is now a non-static member function.
// It modifies the 'this' object's vtces.
void Graph_M::Create_Metro_Map() {
    // All calls now implicitly operate on 'this->' or directly on the object's members
    // e.g., 'addVertex' becomes 'this->addVertex' or simply 'addVertex'
    this->addVertex("Noida Sector 62~B");
    this->addVertex("Botanical Garden~B");
    this->addVertex("Yamuna Bank~B");
    this->addVertex("Rajiv Chowk~BY");
    this->addVertex("Vaishali~B");
    this->addVertex("Moti Nagar~B");
    this->addVertex("Janak Puri West~BO");
    this->addVertex("Dwarka Sector 21~B");
    this->addVertex("Huda City Center~Y");
    this->addVertex("Saket~Y");
    this->addVertex("Vishwavidyalaya~Y");
    this->addVertex("Chandni Chowk~Y");
    this->addVertex("New Delhi~YO");
    this->addVertex("AIIMS~Y");
    this->addVertex("Shivaji Stadium~O");
    this->addVertex("DDS Campus~O");
    this->addVertex("IGI Airport~O");
    this->addVertex("Rajouri Garden~BP");
    this->addVertex("Netaji Subhash Place~PR");
    this->addVertex("Punjabi Bagh West~P");

    this->addEdge("Noida Sector 62~B", "Botanical Garden~B", 8);
    this->addEdge("Botanical Garden~B", "Yamuna Bank~B", 10);
    this->addEdge("Yamuna Bank~B", "Rajiv Chowk~BY", 6);
    this->addEdge("Yamuna Bank~B", "Vaishali~B", 8); // Moved Vaishali after Yamuna Bank to make sense for adjacencies
    this->addEdge("Rajiv Chowk~BY", "Moti Nagar~B", 9);
    this->addEdge("Moti Nagar~B", "Janak Puri West~BO", 7);
    this->addEdge("Janak Puri West~BO", "Dwarka Sector 21~B", 6);
    this->addEdge("Huda City Center~Y", "Saket~Y", 15);
    this->addEdge("Saket~Y", "AIIMS~Y", 6);
    this->addEdge("AIIMS~Y", "Rajiv Chowk~BY", 7);
    this->addEdge("Rajiv Chowk~BY", "New Delhi~YO", 1);
    this->addEdge("New Delhi~YO", "Chandni Chowk~Y", 2);
    this->addEdge("Chandni Chowk~Y", "Vishwavidyalaya~Y", 5);
    this->addEdge("New Delhi~YO", "Shivaji Stadium~O", 2);
    this->addEdge("Shivaji Stadium~O", "DDS Campus~O", 7);
    this->addEdge("DDS Campus~O", "IGI Airport~O", 8);
    this->addEdge("Moti Nagar~B", "Rajouri Garden~BP", 2);
    this->addEdge("Punjabi Bagh West~P", "Rajouri Garden~BP", 2);
    this->addEdge("Punjabi Bagh West~P", "Netaji Subhash Place~PR", 3);
}

int main() {
    Graph_M g;
    // Call Create_Metro_Map on the 'g' instance directly, no longer passing 'g' as an argument
    g.Create_Metro_Map(); 

    std::cout << "\n\t\t\t****WELCOME TO THE METRO APP*****" << std::endl;

    std::string line;
    while (true) {
        std::cout << "\t\t\t\t~~LIST OF ACTIONS~~\n\n" << std::endl;
        std::cout << "1. LIST ALL THE STATIONS IN THE MAP" << std::endl;
        std::cout << "2. SHOW THE METRO MAP" << std::endl;
        std::cout << "3. GET SHORTEST DISTANCE (KM) BETWEEN TWO STATIONS" << std::endl;
        std::cout << "4. GET SHORTEST TIME (MINUTES) BETWEEN TWO STATIONS" << std::endl;
        std::cout << "5. GET SHORTEST PATH (DISTANCE WISE) BETWEEN TWO STATIONS" << std::endl;
        std::cout << "6. GET SHORTEST PATH (TIME WISE) BETWEEN TWO STATIONS" << std::endl;
        std::cout << "7. EXIT THE MENU" << std::endl;
        std::cout << "\nENTER YOUR CHOICE FROM THE ABOVE LIST (1 to 7) : ";

        int choice = -1;
        std::getline(std::cin, line);
        try {
            choice = std::stoi(line);
        } catch (const std::invalid_argument& e) {
            // Handled by default case
        } catch (const std::out_of_range& e) {
            // Handled by default case
        }

        std::cout << "\n***********************************************************\n" << std::endl;

        if (choice == 7) {
            exit(0);
        }

        switch (choice) {
            case 1:
                g.display_Stations();
                break;

            case 2:
                g.display_Map();
                break;

            case 3: {
                std::string st1 = "", st2 = "";
                std::cout << "ENTER THE SOURCE STATION (e.g., Rajiv Chowk~BY): "; // Simplified prompt
                std::getline(std::cin, st1);
                
                std::cout << "ENTER THE DESTINATION STATION (e.g., Noida Sector 62~B): "; // Simplified prompt
                std::getline(std::cin, st2);

                std::unordered_map<std::string, bool> processed_dist;
                if (!g.containsVertex(st1) || !g.containsVertex(st2) || !g.hasPath(st1, st2, processed_dist)) {
                    std::cout << "THE INPUTS ARE INVALID (Station not found or no path exists)." << std::endl;
                } else {
                    std::cout << "SHORTEST DISTANCE FROM " << st1 << " TO " << st2 << " IS " << g.dijkstra(st1, st2, false) << "KM\n" << std::endl;
                }
                break;
            }
            case 4: {
                std::cout << "ENTER THE SOURCE STATION: ";
                std::string sat1;
                std::getline(std::cin, sat1);
                std::cout << "ENTER THE DESTINATION STATION: ";
                std::string sat2;
                std::getline(std::cin, sat2);

                std::unordered_map<std::string, bool> processed1;
                if (!g.containsVertex(sat1) || !g.containsVertex(sat2) || !g.hasPath(sat1, sat2, processed1)) {
                    std::cout << "THE INPUTS ARE INVALID (Station not found or no path exists)." << std::endl;
                } else {
                    std::cout << "SHORTEST TIME FROM (" << sat1 << ") TO (" << sat2 << ") IS " << g.dijkstra(sat1, sat2, true) / 60 << " MINUTES\n\n" << std::endl;
                }
                break;
            }
            case 5: {
                std::cout << "ENTER THE SOURCE STATION: ";
                std::string s1;
                std::getline(std::cin, s1);
                std::cout << "ENTER THE DESTINATION STATION: ";
                std::string s2;
                std::getline(std::cin, s2);

                std::unordered_map<std::string, bool> processed2;
                if (!g.containsVertex(s1) || !g.containsVertex(s2) || !g.hasPath(s1, s2, processed2)) {
                    std::cout << "THE INPUTS ARE INVALID (Station not found or no path exists)." << std::endl;
                } else {
                    std::string path_with_cost = g.Get_Minimum_Distance(s1, s2);
                    std::vector<std::string> str_path = g.get_Interchanges(path_with_cost);

                    size_t len = str_path.size();
                    std::cout << "SOURCE STATION : " << s1 << std::endl;
                    std::cout << "DESTINATION STATION : " << s2 << std::endl;
                    // The last element is the total distance/time. The second to last is interchange count.
                    std::cout << "DISTANCE : " << str_path[len - 1] << " KM" << std::endl;
                    std::cout << "NUMBER OF INTERCHANGES : " << str_path[len - 2] << std::endl;
                    std::cout << "~~~~~~~~~~~~~" << std::endl;

                    // Iterate through the path elements to display them
                    for (size_t i = 0; i < len - 2; ++i) { // Exclude last two elements (count, total value)
                        if (i == 0) {
                            std::cout << "START   ==>   " << str_path[i] << std::endl;
                        } else {
                            std::cout << "        ==>   " << str_path[i] << std::endl;
                        }
                    }
                    std::cout << "        ==>   END" << std::endl;
                    std::cout << "\n~~~~~~~~~~~~~" << std::endl;
                }
                break;
            }
            case 6: {
                std::cout << "ENTER THE SOURCE STATION: ";
                std::string ss1;
                std::getline(std::cin, ss1);
                std::cout << "ENTER THE DESTINATION STATION: ";
                std::string ss2;
                std::getline(std::cin, ss2);

                std::unordered_map<std::string, bool> processed3;
                if (!g.containsVertex(ss1) || !g.containsVertex(ss2) || !g.hasPath(ss1, ss2, processed3)) {
                    std::cout << "THE INPUTS ARE INVALID (Station not found or no path exists)." << std::endl;
                } else {
                    std::string path_with_cost = g.Get_Minimum_Time(ss1, ss2);
                    std::vector<std::string> str_path = g.get_Interchanges(path_with_cost);

                    size_t len = str_path.size();
                    std::cout << "SOURCE STATION : " << ss1 << std::endl;
                    std::cout << "DESTINATION STATION : " << ss2 << std::endl;
                    // The last element is the total distance/time. The second to last is interchange count.
                    std::cout << "TIME : " << str_path[len - 1] << " MINUTES" << std::endl;
                    std::cout << "NUMBER OF INTERCHANGES : " << str_path[len - 2] << std::endl;
                    std::cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
                    for (size_t i = 0; i < len - 2; ++i) { // Exclude last two elements (count, total value)
                        if (i == 0) {
                            std::cout << "START   ==>   " << str_path[i] << std::endl;
                        } else {
                            std::cout << "        ==>   " << str_path[i] << std::endl;
                        }
                    }
                    std::cout << "        ==>   END" << std::endl;
                    std::cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" << std::endl;
                }
                break;
            }
            default:
                std::cout << "Please enter a valid option! " << std::endl;
                std::cout << "The options you can choose are from 1 to 7." << std::endl; // Corrected line
                break;
        }
    }
    return 0;
}