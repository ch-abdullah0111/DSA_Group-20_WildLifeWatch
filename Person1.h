#pragma once
#include "common.h"
#include "Person2.h"

class Queue
{
    int data[20];
    int front, rear, count;
public:
    Queue()
    {
        front = 0;
        rear = 0;
        count = 0;
    }
    void enqueue(int x)
    {
        data[rear] = x;
        rear = (rear + 1) % 20;
        count++;
    }
    int dequeue()
    {
        int x = data[front];
        front = (front + 1) % 20;
        count--;
        return x;
    }
    bool isEmpty()
    {
        return count == 0;
    }
};

struct AnimalNode
{
    char* name;
    int location;
    char* locName;
    int sightings;
    AnimalNode* next;
};

class HashTable
{
    AnimalNode* table[7];
    int hash(const char* s)
    {
        int sum = 0;
        for (int i = 0; s[i] != '\0'; i++)
            sum += s[i];
        return sum % 7;
    }
public:
    HashTable()
    {
        for (int i = 0; i < 7; i++)
            table[i] = nullptr;
    }
    ~HashTable()
    {
        for (int i = 0; i < 7; i++)
        {
            AnimalNode* cur = table[i];
            while (cur != nullptr)
            {
                AnimalNode* temp = cur;
                cur = cur->next;
                delete[] temp->name;
                delete[] temp->locName;
                delete temp;
            }
        }
    }
    AnimalNode* find(const char* name)
    {
        AnimalNode* cur = table[hash(name)];
        while (cur != nullptr)
        {
            if (strcmp(cur->name, name) == 0)
                return cur;
            cur = cur->next;
        }
        return nullptr;
    }
    void record(const char* name, int loc, const char* locName)
    {
        AnimalNode* node = find(name);
        if (node == nullptr)
        {
            int h = hash(name);
            node = new AnimalNode;
            node->name = dupStr(name);
            node->sightings = 0;
            node->locName = nullptr;
            node->next = table[h];
            table[h] = node;
        }
        node->location = loc;
        delete[] node->locName;
        node->locName = dupStr(locName);
        node->sightings++;
    }
    void display()
    {
        for (int i = 0; i < 7; i++)
        {
            AnimalNode* cur = table[i];
            while (cur != nullptr)
            {
                cout << cur->name << " - last seen at " << cur->locName << " - sightings: " << cur->sightings << endl;
                cur = cur->next;
            }
        }
    }
};

struct SightNode
{
    int id;
    char* animal;
    char* locName;
    int count;
    SightNode* left;
    SightNode* right;
};

class BST
{
    SightNode* root;
    SightNode* insert(SightNode* r, SightNode* n)
    {
        if (r == nullptr)
            return n;
        if (n->id < r->id)
            r->left = insert(r->left, n);
        else
            r->right = insert(r->right, n);
        return r;
    }
    void inorder(SightNode* r)
    {
        if (r == nullptr)
            return;
        inorder(r->left);
        cout << "ID " << r->id << ": " << r->animal << " x" << r->count << " at " << r->locName << endl;
        inorder(r->right);
    }
    void clear(SightNode* r)
    {
        if (r == nullptr)
            return;
        clear(r->left);
        clear(r->right);
        delete[] r->animal;
        delete[] r->locName;
        delete r;
    }
public:
    BST()
    {
        root = nullptr;
    }
    ~BST()
    {
        clear(root);
    }
    void add(int id, const char* animal, const char* locName, int count)
    {
        SightNode* n = new SightNode;
        n->id = id;
        n->animal = dupStr(animal);
        n->locName = dupStr(locName);
        n->count = count;
        n->left = nullptr;
        n->right = nullptr;
        root = insert(root, n);
    }
    void display()
    {
        if (root == nullptr)
            cout << "No sightings yet" << endl;
        else
            inorder(root);
    }
    void search(int id)
    {
        SightNode* cur = root;
        while (cur != nullptr && cur->id != id)
        {
            if (id < cur->id)
                cur = cur->left;
            else
                cur = cur->right;
        }
        if (cur == nullptr)
            cout << "Sighting not found" << endl;
        else
            cout << "ID " << cur->id << ": " << cur->animal << " x" << cur->count << " at " << cur->locName << endl;
    }
};

void bfs(Graph& g, int start)
{
    bool seen[10] = {false};
    Queue q;
    q.enqueue(start);
    seen[start] = true;
    while (!q.isEmpty())
    {
        int u = q.dequeue();
        cout << g.getName(u) << " ";
        for (int v = 0; v < g.getCount(); v++)
            if (g.connected(u, v) && !seen[v])
            {
                seen[v] = true;
                q.enqueue(v);
            }
    }
    cout << endl;
}