// Given a directed Eulerian graph, the task is to print an Euler circuit. 
// An Euler circuit is a path that traverses every edge of a graph exactly once, and the path ends on the starting vertex.

#include <bits/stdc++.h>
using namespace std;

void dfs(int currNode, vector<vector<int>>& adj, vector<int>& circuit) {
    while (!adj[currNode].empty()) {
        int nextNode = adj[currNode].back();
        adj[currNode].pop_back();
        dfs(nextNode, adj, circuit);
    }
    // No outgoing edges left -> add to circuit (post-order)
    circuit.push_back(currNode);
}

vector<int> printCircuit(vector<vector<int>>& adj) {
    if (adj.empty()) return {};

    vector<int> circuit;
    dfs(0, adj, circuit);

    reverse(circuit.begin(), circuit.end());
    return circuit;
}

int main() {
    vector<vector<int>> adj = {{2, 3}, {0}, {1}, {4}, {0}};
    vector<int> ans = printCircuit(adj);

    for (auto v : ans) cout << v << " ";
    cout << endl;
    return 0;
}
