#include "Graph.h"
#include <iostream>
using namespace std;

int main() {
    Graph g;
    g.load("data.txt");

    int ch;

    while (true) {
        cout << "\n1.Add User\n2.Add Interest\n3.Add Friend\n";
        cout << "4.Suggestions\n5.Search\n6.Popular\n";
        cout << "7.BFS\n8.Shortest Path\n9.Groups\n10.Cycle\n";
        cout << "11.Export Graph\n0.Exit\n";

        cin >> ch;

        if (ch == 0) {
            g.save("data.txt");
            break;
        }

        int u,v;
        string name;

        switch(ch) {
        case 1:
            cin >> u >> name;
            g.addUser(u,name);
            break;

        case 2:
            cin >> u >> name;
            g.addInterest(u,name);
            break;

        case 3:
            cin >> u >> v;
            g.addFriend(u,v);
            break;

        case 4:
            cin >> u;
            g.getSuggestions(u);
            break;

        case 5:
            cin >> name;
            g.findUser(name);
            break;

        case 6:
            g.printPopular();
            break;

        case 7:
            cin >> u;
            g.bfs(u);
            break;

        case 8:
            cin >> u >> v;
            g.shortestPath(u,v);
            break;

        case 9:
            g.printGroups();
            break;

        case 10:
            g.checkCycle();
            break;

        case 11:
            g.exportToDot("graph.dot");
            cout << "Exported\n";
            break;
        }
    }
}