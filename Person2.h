#pragma once
#include "common.h"

class Graph
{
    char* names[10];
    bool adj[10][10];
    int n;
public:
    Graph()
    {
        n = 0;
        for (int i = 0; i < 10; i++)
            for (int j = 0; j < 10; j++)
                adj[i][j] = false;
    }
    ~Graph()
    {
        for (int i = 0; i < n; i++)
            delete[] names[i];
    }
    void addLocation(const char* name)
    {
        if (n < 10)
            names[n++] = dupStr(name);
    }
    void addPath(int a, int b)
    {
        adj[a][b] = true;
        adj[b][a] = true;
    }
    bool connected(int a, int b)
    {
        return adj[a][b];
    }
    const char* getName(int i)
    {
        return names[i];
    }
    int getCount()
    {
        return n;
    }
    void showLocations()
    {
        for (int i = 0; i < n; i++)
            cout << i << ". " << names[i] << endl;
    }
};