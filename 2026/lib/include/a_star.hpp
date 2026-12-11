#ifndef A_STAR_HPP
#define A_STAR_HPP

#include <limits>
#include <cmath>
#include <algorithm>
#include <map>
#include <map>
#include <stdexcept>

#include "graph.hpp"

using namespace std;

class AStar{
    public:
        AStar(Graph g);
        void solve(cell sp, cell ep);
        pair<vector<cell>, float> reconstruct_path(cell sp, cell ep);

    private:
        float get_f_score(cell p);
        bool not_in_set(vector<cell> open_set, cell p);
        float distance(cell a, cell b);
        cell get_min_f(vector<cell> &s);

        Graph tree;
        map<cell, float> dist;
        map<cell, float> h;
        map<cell, float> f;
        map<cell, cell> parent;
        vector<cell> travelled;
};

#endif // A_STAR_HPP