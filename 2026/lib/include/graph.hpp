#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <limits>
#include <cmath>
#include <algorithm>
#include <unordered_map>
#include <map>
#include <stdexcept>

using namespace std;

typedef std::pair<int, int> cell;
typedef pair<cell,int> iw_cell; 

class Graph {
    public:    
        map<cell, vector<iw_cell>> g;           // Valid nodes
        vector<cell> obs;                       // Obstacle nodes 
        cell root = {0, 0};
        cell end = {0, 0};

        vector<pair<cell, int>> get_edges(cell parent){
            try{
                return g[parent];
            }
            catch(const std::out_of_range& oor){
                return vector<iw_cell>();
            }
        }

        vector<cell> get_edges_without_weights(cell parent){
            try{
                vector<cell> temp; 
                for(auto child: g[parent]){
                    temp.push_back(child.first);
                }
                return temp;
            }
            catch(const std::out_of_range& oor){
                return vector<cell>();
            }
        }

        bool is_node_valid(cell node){
            //if(g[node].size() > 0) return true;
            if(g.find(node) != g.end()) return true;
            else return false;
        }

        vector<cell> get_valid_nodes(){
            vector<cell> nodes;
            for(auto node: g) nodes.push_back(node.first);
            return nodes;
        }

        vector<cell> get_obstacle_nodes(){
            return obs;
        }

        void add_node(cell node){
            g[node] = vector<iw_cell>();
        }

        void add_edge(cell parent, cell child, int weight){
            g[parent].push_back({child, weight});
        }
        
        void add_obstacle_node(cell node){
            if (g.find(node)!=g.end()) obs.push_back(node);
        }

        int get_size(){
            return g.size();
        }
};

#endif // GRAPH_HPP