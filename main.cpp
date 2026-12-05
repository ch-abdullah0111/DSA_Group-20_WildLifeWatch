#include "Person1.h"
#include "Person2.h"
#include "Gui.h"

void addSighting(Graph& g, BST& tree, HashTable& animals, Heap& alerts, int& nextId)
{
    char name[30];
    int loc, count;
    cout << "Animal name (one word): ";
    cin >> name;
    g.showLocations();
    cout << "Location number: ";
    cin >> loc;
    if (loc < 0 || loc >= g.getCount())
    {
        cout << "Invalid location" << endl;
        return;
    }
    cout << "Number of animals: ";
    cin >> count;
    AnimalNode* old = animals.find(name);
    if (old != nullptr && old->location != loc && !g.connected(old->location, loc))
        alerts.push(9, name, g.getName(loc), 1);
    if (count >= 10)
        alerts.push(count, name, g.getName(loc), 2);
    animals.record(name, loc, g.getName(loc));
    tree.add(nextId, name, g.getName(loc), count);
    cout << "Sighting saved with ID " << nextId << endl;
    nextId++;
}

int main()
{
    Graph g;
    BST tree;
    HashTable animals;
    Heap alerts;
    int nextId = 1;
    g.addLocation("Forest");
    g.addLocation("River");
    g.addLocation("Hills");
    g.addLocation("Lake");
    g.addLocation("Meadow");
    g.addPath(0, 1);
    g.addPath(1, 3);
    g.addPath(0, 2);
    g.addPath(2, 4);
    return runGui(g, tree, animals, alerts, nextId);
    int choice;
    do
    {
        system("cls");
        cout << "1. Add sighting" << endl;
        cout << "2. Show all sightings" << endl;
        cout << "3. Search sighting by ID" << endl;
        cout << "4. Show animal tracker" << endl;
        cout << "5. BFS from location" << endl;
        cout << "6. DFS from location" << endl;
        cout << "7. Show top alert" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        if (choice == 1)
            addSighting(g, tree, animals, alerts, nextId);
        else if (choice == 2)
            tree.display();
        else if (choice == 3)
        {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            tree.search(id);
        }
        else if (choice == 4)
            animals.display();
        else if (choice == 5 || choice == 6)
        {
            int start;
            g.showLocations();
            cout << "Start location: ";
            cin >> start;
            if (start < 0 || start >= g.getCount())
                cout << "Invalid location" << endl;
            else if (choice == 5)
                bfs(g, start);
            else
            {
                bool seen[10] = {false};
                dfs(g, start, seen);
                cout << endl;
            }
        }
        else if (choice == 7)
            alerts.pop();
        if (choice != 0)
        {
            cout << endl << "Press Enter to continue...";
            cin.ignore(1000, '\n');
            cin.get();
        }
    } while (choice != 0);
    return 0;
}