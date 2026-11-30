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