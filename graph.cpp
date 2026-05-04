#include "Graph.h"
#include <iostream>
#include <queue>
#include <fstream>
#include <algorithm>
#include <sstream>

using namespace std;

Graph::~Graph() {
    for (auto &u : users) {
        delete u.second;
    }
}

// ---------------- USER ----------------

void Graph::addUser(int id, string name) {
    if (users.count(id)) {
        cout << "User already exists\n";
        return;
    }
    users[id] = new User(id, name);
}

void Graph::addInterest(int id, string interest) {
    if (!users.count(id)) return;
    users[id]->interests.insert(interest);
}

// ---------------- FRIENDS ----------------

void Graph::addFriend(int u, int v) {
    if (!users.count(u) || !users.count(v) || u == v) {
        cout << "Invalid users\n";
        return;
    }

    friends[u].insert(v);
    friends[v].insert(u);
}

void Graph::removeUser(int id) {
    if (!users.count(id)) return;

    for (auto &p : friends) {
        p.second.erase(id);
    }

    friends.erase(id);
    delete users[id];
    users.erase(id);
}

void Graph::removeFriend(int u, int v) {
    friends[u].erase(v);
    friends[v].erase(u);
}

// ---------------- DISPLAY ----------------

void Graph::printFriends(int id) {
    if (!users.count(id)) return;

    cout << "Friends of " << users[id]->name << ":\n";

    for (int f : friends[id]) {
        cout << "- " << users[f]->name << "\n";
    }
}

void Graph::printMutual(int u, int v) {
    if (!users.count(u) || !users.count(v)) return;

    cout << "Mutual friends:\n";

    for (int f : friends[u]) {
        if (friends[v].count(f)) {
            cout << users[f]->name << "\n";
        }
    }
}

// ---------------- SUGGESTIONS ----------------

void Graph::getSuggestions(int id) {
    unordered_map<int, int> score;

    for (int f1 : friends[id]) {
        for (int f2 : friends[f1]) {
            if (f2 == id || friends[id].count(f2)) continue;

            int s = 1;

            for (auto &i : users[id]->interests) {
                if (users[f2]->interests.count(i)) {
                    s += 2;
                }
            }

            score[f2] += s;
        }
    }

    vector<pair<int,int>> res(score.begin(), score.end());
    sort(res.rbegin(), res.rend());

    cout << "Suggestions:\n";
    for (auto &p : res) {
        cout << users[p.first]->name
             << " (" << p.second << ")\n";
    }
}

// ---------------- SEARCH ----------------

void Graph::findUser(string name) {
    cout << "Search results:\n";

    for (auto &u : users) {
        if (u.second->name.find(name) != string::npos) {
            cout << u.second->name << "\n";
        }
    }
}

// ---------------- POPULAR ----------------

void Graph::printPopular() {
    vector<pair<int,int>> v;

    for (auto &p : friends) {
        v.push_back({p.second.size(), p.first});
    }

    sort(v.rbegin(), v.rend());

    cout << "Popular users:\n";
    for (int i = 0; i < min(5, (int)v.size()); i++) {
        cout << users[v[i].second]->name
             << " (" << v[i].first << " friends)\n";
    }
}

// ---------------- BFS ----------------

void Graph::bfs(int start) {
    unordered_set<int> vis;
    queue<int> q;

    q.push(start);
    vis.insert(start);

    while (!q.empty()) {
        int cur = q.front(); q.pop();
        cout << users[cur]->name << " ";

        for (int n : friends[cur]) {
            if (!vis.count(n)) {
                vis.insert(n);
                q.push(n);
            }
        }
    }
    cout << "\n";
}

// ---------------- DFS ----------------

void Graph::dfsHelper(int node, unordered_set<int>& vis) {
    vis.insert(node);
    cout << users[node]->name << " ";

    for (int n : friends[node]) {
        if (!vis.count(n)) dfsHelper(n, vis);
    }
}

void Graph::dfs(int start) {
    unordered_set<int> vis;
    dfsHelper(start, vis);
    cout << "\n";
}

// ---------------- SHORTEST PATH ----------------

void Graph::shortestPath(int src, int dest) {
    unordered_map<int,int> parent;
    unordered_set<int> vis;
    queue<int> q;

    q.push(src);
    vis.insert(src);
    parent[src] = -1;

    while (!q.empty()) {
        int node = q.front(); q.pop();

        if (node == dest) break;

        for (int n : friends[node]) {
            if (!vis.count(n)) {
                vis.insert(n);
                parent[n] = node;
                q.push(n);
            }
        }
    }

    vector<int> path;
    for (int v = dest; v != -1; v = parent[v]) {
        path.push_back(v);
    }

    reverse(path.begin(), path.end());

    for (int x : path) {
        cout << users[x]->name << " -> ";
    }
    cout << "END\n";
}

// ---------------- GROUPS ----------------

void Graph::printGroups() {
    unordered_set<int> vis;

    for (auto &u : users) {
        if (!vis.count(u.first)) {
            queue<int> q;
            q.push(u.first);
            vis.insert(u.first);

            while (!q.empty()) {
                int n = q.front(); q.pop();
                cout << users[n]->name << " ";

                for (int x : friends[n]) {
                    if (!vis.count(x)) {
                        vis.insert(x);
                        q.push(x);
                    }
                }
            }
            cout << "\n";
        }
    }
}

// ---------------- CYCLE ----------------

bool Graph::cycleHelper(int node, int parent,
    unordered_set<int>& vis) {

    vis.insert(node);

    for (int n : friends[node]) {
        if (!vis.count(n)) {
            if (cycleHelper(n, node, vis)) return true;
        }
        else if (n != parent) {
            return true;
        }
    }
    return false;
}

void Graph::checkCycle() {
    unordered_set<int> vis;

    for (auto &u : users) {
        if (!vis.count(u.first)) {
            if (cycleHelper(u.first, -1, vis)) {
                cout << "Cycle detected\n";
                return;
            }
        }
    }
    cout << "No cycle\n";
}

// ---------------- FILE ----------------

void Graph::save(string file) {
    ofstream out(file);

    for (auto &u : users) {
        out << u.first << " " << u.second->name;

        for (auto &i : u.second->interests) {
            out << " " << i;
        }

        out << "\n";
    }

    out << "#\n";

    for (auto &p : friends) {
        for (int v : p.second) {
            out << p.first << " " << v << "\n";
        }
    }
}

void Graph::load(string file) {
    ifstream in(file);
    if (!in) return;

    string line;

    while (getline(in, line)) {
        if (line == "#") break;

        stringstream ss(line);
        int id; string name;
        ss >> id >> name;

        users[id] = new User(id, name);

        string interest;
        while (ss >> interest) {
            users[id]->interests.insert(interest);
        }
    }

    int u,v;
    while (in >> u >> v) {
        friends[u].insert(v);
    }
}

// ---------------- EXPORT ----------------

void Graph::exportToDot(string file) {
    ofstream out(file);
    out << "graph G {\n";

    for (auto &p : friends) {
        for (int v : p.second) {
            out << p.first << " -- " << v << ";\n";
        }
    }

    out << "}";
}