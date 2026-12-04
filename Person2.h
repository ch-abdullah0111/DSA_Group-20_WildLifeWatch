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


void dfs(Graph& g, int u, bool seen[])
{
    seen[u] = true;
    cout << g.getName(u) << " ";
    for (int v = 0; v < g.getCount(); v++)
        if (g.connected(u, v) && !seen[v])
            dfs(g, v, seen);
}

struct Alert
{
    int priority;
    char* animal;
    char* locName;
    int type;
};

class Heap
{
    Alert data[30];
    int size;
public:
    Heap()
    {
        size = 0;
    }
    ~Heap()
    {
        for (int i = 0; i < size; i++)
        {
            delete[] data[i].animal;
            delete[] data[i].locName;
        }
    }
    void push(int p, const char* animal, const char* locName, int type)
    {
        if (size == 30)
            return;
        int i = size++;
        data[i].priority = p;
        data[i].animal = dupStr(animal);
        data[i].locName = dupStr(locName);
        data[i].type = type;
        while (i > 0 && data[(i - 1) / 2].priority < data[i].priority)
        {
            Alert t = data[i];
            data[i] = data[(i - 1) / 2];
            data[(i - 1) / 2] = t;
            i = (i - 1) / 2;
        }
    }
    void pop()
    {
        if (size == 0)
        {
            cout << "No alerts" << endl;
            return;
        }
        Alert top = data[0];
        cout << "[Priority " << top.priority << "] " << top.animal << " at " << top.locName;
        if (top.type == 1)
            cout << " - unusual movement" << endl;
        else
            cout << " - large group" << endl;
        delete[] top.animal;
        delete[] top.locName;
        data[0] = data[--size];
        int i = 0;
        while (true)
        {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int big = i;
            if (l < size && data[l].priority > data[big].priority)
                big = l;
            if (r < size && data[r].priority > data[big].priority)
                big = r;
            if (big == i)
                break;
            Alert t = data[i];
            data[i] = data[big];
            data[big] = t;
            i = big;
        }
    }
};