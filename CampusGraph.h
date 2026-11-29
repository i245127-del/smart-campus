#ifndef CAMPUSGRAPH_H
#define CAMPUSGRAPH_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------------- MODULE 3: GRAPH + DIJKSTRA ----------------
// Buildings = nodes, walking paths = weighted edges (distance in metres).
// Stored as an ADJACENCY MATRIX (adj[u][v] = distance, 0 = no path).
// Undirected graph: a path can be walked both ways.

const int MAX_BUILDINGS = 20;
const int INF = 999999;

class CampusGraph
{
private:
    string names[MAX_BUILDINGS];
    int adj[MAX_BUILDINGS][MAX_BUILDINGS];
    int n;

    // recursively prints the path src -> ... -> v using parent[]
    void printPath(int parent[], int v)
    {
        if (parent[v] == -1)
        {
            cout << names[v];
            return;
        }
        printPath(parent, parent[v]);
        cout << " -> " << names[v];
    }

public:
    CampusGraph()
    {
        n = 0;
        for (int i = 0; i < MAX_BUILDINGS; i++)
            for (int j = 0; j < MAX_BUILDINGS; j++)
                adj[i][j] = 0;
    }

    int getCount()
    {
        return n;
    }

    bool addBuilding(string name)
    {
        if (n == MAX_BUILDINGS)
            return false;
        names[n] = name;
        n++;
        return true;
    }

    bool addPath(int u, int v, int distance)
    {
        if (u < 0 || v < 0 || u >= n || v >= n || u == v || distance <= 0)
            return false;
        adj[u][v] = distance;
        adj[v][u] = distance;
        return true;
    }

    void listBuildings()
    {
        for (int i = 0; i < n; i++)
            cout << "  " << setw(2) << i << ". " << names[i] << endl;
    }

    // shows each building with its neighbours (adjacency-list style view)
    void displayMap()
    {
        for (int i = 0; i < n; i++)
        {
            cout << "  " << left << setw(18) << names[i] << ": ";
            bool any = false;
            for (int j = 0; j < n; j++)
            {
                if (adj[i][j] != 0)
                {
                    cout << names[j] << "(" << adj[i][j] << "m)  ";
                    any = true;
                }
            }
            if (!any)
                cout << "(no paths)";
            cout << endl;
        }
    }

    // Dijkstra's algorithm, O(V^2) using the adjacency matrix
    void shortestRoute(int src, int dest)
    {
        int dist[MAX_BUILDINGS];
        bool visited[MAX_BUILDINGS];
        int parent[MAX_BUILDINGS];

        for (int i = 0; i < n; i++)
        {
            dist[i] = INF;
            visited[i] = false;
            parent[i] = -1;
        }
        dist[src] = 0;

        for (int count = 0; count < n; count++)
        {
            // pick the unvisited building with the smallest distance
            int u = -1;
            for (int i = 0; i < n; i++)
            {
                if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                    u = i;
            }
            if (u == -1 || dist[u] == INF)
                break;                 // remaining buildings unreachable
            visited[u] = true;

            // relax all edges going out of u
            for (int v = 0; v < n; v++)
            {
                if (adj[u][v] != 0 && !visited[v] && dist[u] + adj[u][v] < dist[v])
                {
                    dist[v] = dist[u] + adj[u][v];
                    parent[v] = u;
                }
            }
        }

        if (dist[dest] == INF)
        {
            cout << "  No route exists between " << names[src] << " and " << names[dest] << "." << endl;
            return;
        }
        cout << "\n  Shortest route : ";
        printPath(parent, dest);
        cout << "\n  Total distance : " << dist[dest] << " m" << endl;
        cout << "  Walking time   : about " << (dist[dest] + 79) / 80 << " min (at 80 m/min)" << endl;
    }

    // Breadth First Search: shows buildings level by level from a start point
    void bfs(int start)
    {
        bool visited[MAX_BUILDINGS];
        int level[MAX_BUILDINGS];
        int q[MAX_BUILDINGS];
        int qFront = 0, qRear = 0;

        for (int i = 0; i < n; i++)
            visited[i] = false;

        visited[start] = true;
        level[start] = 0;
        q[qRear++] = start;

        cout << "\n  BFS order (hops = number of paths away):\n";
        while (qFront < qRear)
        {
            int u = q[qFront++];
            cout << "   " << names[u] << "  [" << level[u] << " hop(s)]" << endl;
            for (int v = 0; v < n; v++)
            {
                if (adj[u][v] != 0 && !visited[v])
                {
                    visited[v] = true;
                    level[v] = level[u] + 1;
                    q[qRear++] = v;
                }
            }
        }
    }
    // Prim's Minimum Spanning Tree, O(V^2)
    // Use case: cheapest way to lay fibre-optic cable so EVERY building
    // is connected to the campus network.
    void primMST()
    {
        int key[MAX_BUILDINGS];
        int parent[MAX_BUILDINGS];
        bool inMST[MAX_BUILDINGS];

        for (int i = 0; i < n; i++)
        {
            key[i] = INF;
            parent[i] = -1;
            inMST[i] = false;
        }
        key[0] = 0;

        for (int count = 0; count < n; count++)
        {
            int u = -1;
            for (int i = 0; i < n; i++)
            {
                if (!inMST[i] && (u == -1 || key[i] < key[u]))
                    u = i;
            }
            if (key[u] == INF)
            {
                cout << "  Graph is not fully connected, MST not possible." << endl;
                return;
            }
            inMST[u] = true;

            for (int v = 0; v < n; v++)
            {
                if (adj[u][v] != 0 && !inMST[v] && adj[u][v] < key[v])
                {
                    key[v] = adj[u][v];
                    parent[v] = u;
                }
            }
        }

        int total = 0;
        cout << "\n  Cable connections to lay:" << endl;
        for (int v = 1; v < n; v++)
        {
            cout << "   " << left << setw(18) << names[parent[v]] << " <-> "
                 << setw(18) << names[v] << adj[parent[v]][v] << " m" << endl;
            total += adj[parent[v]][v];
        }
        cout << "\n  Total cable needed: " << total << " m" << endl;
    }
};


#endif
