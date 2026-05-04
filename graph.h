#pragma once
#include "User.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Graph {
private:
    std::unordered_map<int, std::unordered_set<int>> friends;
    std::unordered_map<int, User*> users;

public:
    ~Graph();

    // Core
    void addUser(int id, std::string name);
    void addInterest(int id, std::string interest);
    void addFriend(int u, int v);
    void removeUser(int id);
    void removeFriend(int u, int v);

    // Social
    void printFriends(int id);
    void printMutual(int u, int v);
    void getSuggestions(int id);
    void findUser(std::string name);
    void printPopular();

    // Graph
    void bfs(int start);
    void dfs(int start);
    void shortestPath(int src, int dest);
    void printGroups();
    void checkCycle();

    // File
    void save(std::string file);
    void load(std::string file);

    // Extra
    void exportToDot(std::string file);

private:
    void dfsHelper(int node, std::unordered_set<int>& visited);
    bool cycleHelper(int node, int parent,
        std::unordered_set<int>& visited);
};