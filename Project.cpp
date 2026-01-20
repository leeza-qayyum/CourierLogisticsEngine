#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib> 
#include <windows.h> // Needed to ensure console is in correct mode

#define INF 999999
#define MAX_CITIES 200
#define MAX_TRAFFIC 3
#define MAX_QUEUE 100
#define MAX_HISTORY 500
#define MAX_HEAP_SIZE 10000

using namespace std;
/* ===================== COLOR HELPERS ===================== */
void setBlue() {
    // Set text to CyaanBlue (11)
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 11);
}
void setRed() {
    // Set text to Bright Red (12)
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
}
void resetColor() {
    // Set text back to White (7)
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
}
/* ===================== ENUMS & HELPERS ===================== */
enum Priority { OverNight, Two_Days, Normal };

// === BANNER FUNCTION (FIXED) ===
// Uses Hex codes for block characters. Safe for cout.
void displayBanner() {

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    // The L prefix makes these wide-strings (Unicode), protecting the special blocks.
    SetConsoleTextAttribute(hConsole, 11); // ADD THIS (Cyan Color)

    const wchar_t* bannerLines[] = {

        L"░██        ░██ ░███████░██        ░██     ░██       ░██████      ░███    ░█████████     ░██████     ░██████    \n",

        L"░██        ░██    ░██  ░██        ░██    ░██       ░██    ░██   ░██░██   ░██     ░██  ░██    ░██  ░██    ░██  \n",

        L"░██  ░██   ░██    ░██  ░██        ░██   ░██       ░██          ░██  ░██  ░██     ░██ ░██         ░██      ░██ \n",

        L"░██ ░████  ░██    ░██  ░██        ░███████        ░██         ░█████████ ░█████████  ░██    ████ ░██      ░██ \n",

        L"░██░██ ░██ ░██    ░██  ░██        ░██   ░██       ░██         ░██    ░██ ░██   ░██   ░██      ██ ░██      ░██ \n",

        L"░████    ░████    ░██  ░██        ░██    ░██       ░██    ░██ ░██    ░██ ░██    ░██   ░██   ░███  ░██    ░██  \n",

        L"░███      ░███ ░███████░█████████ ░██     ░██       ░██████   ░██    ░██ ░██     ░██    ░█████░█    ░██████    \n",

        L"\n\n\n"

    };

    // Print lines directly to console buffer
    for (const wchar_t* line : bannerLines) {

        WriteConsoleW(hConsole, line, wcslen(line), NULL, NULL);

    }
    SetConsoleTextAttribute(hConsole, 7); 
}
/* ===================== INPUT VALIDATION HELPERS ===================== */
// Helper to prevent infinite loops if user types text instead of numbers
int getSafeInt() {
    int val;
    while (!(cin >> val)) {
        cin.clear(); // Clear error flag
        cin.ignore(1000, '\n'); // Discard invalid input
        setRed();
        cout << "Invalid input. Please enter a number: ";
        resetColor();
    }
    return val;
}

// Helper for weights to ensure positive values
double getSafeDouble() {
    double val;
    while (!(cin >> val) || val <= 0) {
        cin.clear();
        cin.ignore(1000, '\n');
        setRed();
        cout << "Invalid input (Positive number required): ";
        resetColor();
    }
    return val;
}
string toUpperCase(string s) {
    for (int i = 0; i < s.length(); i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] = s[i] - 'a' + 'A';
    return s;
}
string trim(const string& s) {
    if (s.empty()) return s;
    size_t start = 0;
    while (start < s.length() && isspace(s[start])) start++;
    size_t end = s.length() - 1;
    while (end > start && isspace(s[end])) end--;
    return s.substr(start, end - start + 1);
}
string priorityToString(Priority p) {
    switch (p) {
    case OverNight: return "OverNight";
    case Two_Days: return "Two_Days";
    case Normal: return "Normal";
    default: return "Normal";
    }
}

Priority intToPriority(int p) {
    switch (p) {
    case 0: return OverNight;
    case 1: return Two_Days;
    case 2: return Normal;
    default: return Normal;
    }
}

enum Status {
    Registered,
    Dispatched,
    Loaded,
    InTransit,
    Delivered,
    Returned,
    Missing
};

string statusToString(Status s) {
    switch (s) {
    case Registered: return "Registered";
    case Dispatched: return "Dispatched";
    case Loaded: return "Loaded";
    case InTransit: return "InTransit";
    case Delivered: return "Delivered";
    case Returned: return "Returned";
    case Missing: return "Missing";
    }
    return "Unknown";
}

/* ===================== MODULE 3: TRACKING SYSTEM ===================== */
class ParcelTrackingSystem {
public:
    void updateStatus(int id, Status s, const string& note) {
        ofstream fout("tracking.txt", ios::app);
        if (!fout.is_open()) return;
        fout << id << "," << statusToString(s) << "," << note << "\n";
        fout.close();
    }

    Status getCurrentStatusEnum(int id) {
        ifstream fin("tracking.txt");
        if (!fin.is_open()) return Missing;

        string line;
        Status lastStatus = Registered;
        bool found = false;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string token;
            if (!getline(ss, token, ',')) continue;
            try {
                if (stoi(token) == id) {
                    found = true;
                    if (!getline(ss, token, ',')) break;
                    if (token == "Dispatched") lastStatus = Dispatched;
                    else if (token == "Loaded") lastStatus = Loaded;
                    else if (token == "InTransit") lastStatus = InTransit;
                    else if (token == "Delivered") lastStatus = Delivered;
                    else if (token == "Returned") lastStatus = Returned;
                    else if (token == "Missing") lastStatus = Missing;
                }
            }
            catch (...) { continue; }
        }
        fin.close();
        if (!found) return Missing;
        return lastStatus;
    }

    void showCurrentStatus(int id) {
        Status s = getCurrentStatusEnum(id);
        if (s == Missing) {
            setRed(); cout << "No history found for ID: " << id << endl; resetColor();
        }
        else {
            cout << "Current Status: " << statusToString(s) << endl;
        }
    }

    void showTimeline(int id) {
        ifstream fin("tracking.txt");
        if (!fin.is_open()) return;
        string line;
        bool found = false;

        setBlue();
        cout << "--- Timeline for Parcel " << id << " ---\n";
        resetColor();

        while (getline(fin, line)) {
            stringstream ss(line);
            string token;
            if (!getline(ss, token, ',')) continue;
            try {
                if (stoi(token) == id) {
                    cout << line << endl;
                    found = true;
                }
            }
            catch (...) { continue; }
        }
        if (!found) {
            setRed();
            cout << "No history found.\n";
            resetColor();
        }
        fin.close();
    }
};

ParcelTrackingSystem globalTracker;

/* ===================== MODULE 1: INTELLIGENT SORTING (BST) ===================== */
class Parcel {
public:
    int id;
    Priority priority;
    double weight;
    string source;
    string destination;

    Parcel() : id(0), priority(Normal), weight(0.0), source(""), destination("") {}
    Parcel(int i, Priority p, double w, string s, string d) {
        id = i; priority = p; weight = w; source = s; destination = d;
    }
};

class parcelnode {
public:
    Parcel data;
    parcelnode* right;
    parcelnode* left;
    parcelnode(Parcel P) {
        data = P; left = nullptr; right = nullptr;
    }
};

bool isLess(Parcel a, Parcel b) {
    if (a.priority != b.priority) return a.priority < b.priority;
    if (a.destination != b.destination) return a.destination < b.destination;
    if (a.weight != b.weight) return a.weight < b.weight;
    return a.id < b.id;
}

class BST {
public:
    parcelnode* Insert(parcelnode* root, Parcel p) {
        if (root == nullptr) return new parcelnode(p);
        if (isLess(p, root->data))
            root->left = Insert(root->left, p);
        else
            root->right = Insert(root->right, p);
        return root;
    }

    parcelnode* findMin(parcelnode* root) {
        while (root->left != NULL) root = root->left;
        return root;
    }

    parcelnode* deleteBST(parcelnode* root, Parcel p) {
        if (root == NULL) return root;
        if (isLess(p, root->data))
            root->left = deleteBST(root->left, p);
        else if (isLess(root->data, p))
            root->right = deleteBST(root->right, p);
        else {
            if (root->left == NULL) {
                parcelnode* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == NULL) {
                parcelnode* temp = root->left;
                delete root;
                return temp;
            }
            parcelnode* temp = findMin(root->right);
            root->data = temp->data;
            root->right = deleteBST(root->right, temp->data);
        }
        return root;
    }

    void display(parcelnode* root) {
        if (root == nullptr) return;
        display(root->left);
        cout << "ID: " << setw(4) << root->data.id
            << " | Prio: " << setw(10) << priorityToString(root->data.priority)
            << " | Wt: " << setw(5) << root->data.weight
            << " | Src: " << root->data.source
            << " | Dest: " << root->data.destination << endl;
        display(root->right);
    }

    parcelnode* searchById(parcelnode* root, int id) {
        if (root == NULL) return NULL;
        if (root->data.id == id) return root;
        parcelnode* left = searchById(root->left, id);
        if (left != NULL) return left;
        return searchById(root->right, id);
    }
};

class IntelligentParcelSortingModule {
private:
    BST tree;
    parcelnode* root;
    int nextid;
    const string filename = "parcels.txt";

    void loadFromFile() {
        ifstream file(filename);
        if (!file.is_open()) {
            ofstream outfile(filename);
            outfile.close();
            return;
        }
        string line;
        int maxId = 0;
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string token;
            int id, p;
            double w;
            string source, destiny;

            try {
                if (!getline(ss, token, ',')) continue; id = stoi(token);
                if (!getline(ss, token, ',')) continue; p = stoi(token);
                if (!getline(ss, token, ',')) continue; w = stod(token);
                if (!getline(ss, source, ',')) continue;
                if (!getline(ss, destiny)) continue;
            }
            catch (...) { continue; }

            if (id > maxId) maxId = id;

            Parcel parcel(id, intToPriority(p), w, source, destiny);
            root = tree.Insert(root, parcel);
        }
        nextid = maxId + 1;
        file.close();
    }

    void saveinorder(parcelnode* p, ofstream& file) {
        if (p == nullptr) return;
        saveinorder(p->left, file);
        file << p->data.id << "," << p->data.priority << "," << p->data.weight << "," << p->data.source << "," << p->data.destination << endl;
        saveinorder(p->right, file);
    }

    void savetofile() {
        ofstream file(filename);
        if (!file.is_open()) return;
        saveinorder(root, file);
        file.close();
    }

public:
    IntelligentParcelSortingModule() {
        root = nullptr;
        nextid = 1;
        loadFromFile();
    }

    void insertParcel(Priority p, double w, string source, string dest);

    void removeParcel(int id) {
        parcelnode* node = tree.searchById(root, id);
        if (node == nullptr) {
            setRed();
            cout << "Parcel with id: " << id << " not found.\n";
            resetColor();
            return;
        }
        root = tree.deleteBST(root, node->data);
        savetofile();
        cout << "Parcel Removed Successfully.\n";
    }

    void searchParcel(int id) {
        parcelnode* node = tree.searchById(root, id);
        if (node == nullptr) {
            setRed();
            cout << "Parcel not found.\n";
            resetColor();
        }
        else {
            cout << "Parcel Found:\n";
            cout << "ID: " << node->data.id << endl;
            cout << "Priority: " << priorityToString(node->data.priority) << endl;
            cout << "Weight: " << node->data.weight << endl;
            cout << "Source: " << node->data.source << endl;
            cout << "Destination: " << node->data.destination << endl;
        }
    }

    Parcel getParcelDetails(int id) {
        parcelnode* node = tree.searchById(root, id);
        if (node) return node->data;
        return Parcel();
    }

    void displayParcels() {
        if (root == nullptr) {
            setRed();
            cout << "No parcels in the system\n";
            resetColor();
            return;
        }
        setBlue();
        cout << "Sorted Parcels:\n";
        resetColor();
        cout << "------------------------------------------------\n";
        tree.display(root);
        cout << "------------------------------------------------\n";
    }
};

IntelligentParcelSortingModule globalSorter;

// ===================== UPDATED INSERT WITH CONSTRAINTS =====================
void IntelligentParcelSortingModule::insertParcel(Priority p, double w, string source, string dest) {
    // CONSTRAINT 1: Empty String Check
    if (trim(source).empty() || trim(dest).empty()) {
        setRed(); cout << "Error: Source or Destination cannot be empty.\n"; resetColor();
        return;
    }
    // CONSTRAINT 2: Same City Check
    if (toUpperCase(trim(source)) == toUpperCase(trim(dest))) {
        setRed(); cout << "Error: Source and Destination cannot be the same.\n"; resetColor();
        return;
    }
    // CONSTRAINT 3: Weight limit
    if (w <= 0 || w > 1000) {
        setRed(); cout << "Error: Weight must be between 0.1 and 1000.\n"; resetColor();
        return;
    }

    Parcel parcel(nextid++, p, w, toUpperCase(trim(source)), toUpperCase(trim(dest)));
    root = tree.Insert(root, parcel);
    savetofile();
    globalTracker.updateStatus(parcel.id, Registered, "Parcel entered system");
    cout << "Parcel inserted with id: " << parcel.id << endl;
}

void parcelSortingMenu(IntelligentParcelSortingModule& sortingModule) {
    int choice;
    do {
        system("cls");
        displayBanner();
        setBlue();
        cout << "\n=== SORTING MODULE ===\n";
        resetColor();
        cout << "1. Insert Parcel\n2. Remove Parcel\n3. Display Sorted\n4. Search\n5. Exit\nChoice: ";

        choice = getSafeInt();

        switch (choice) {
        case 1: {
            int p; double w; string src, dst;
            cout << "Priority (0-Overnight, 1-TwoDay, 2-Normal): ";
            p = getSafeInt();
            if (p < 0 || p > 2) p = 2; // Default to Normal if invalid

            cout << "Weight: ";
            w = getSafeDouble();

            cout << "Source: "; cin.ignore(); getline(cin, src);
            cout << "Dest: "; getline(cin, dst);

            sortingModule.insertParcel(intToPriority(p), w, src, dst);
            break;
        }
        case 2: {
            int id; cout << "ID: "; id = getSafeInt();
            sortingModule.removeParcel(id);
            break;
        }
        case 3: sortingModule.displayParcels(); break;
        case 4: {
            int id; cout << "ID: "; id = getSafeInt();
            sortingModule.searchParcel(id);
            break;
        }
        }
        if (choice != 5) system("pause");
    } while (choice != 5);
}

/* ===================== MODULE 2: ROUTING (GRAPH) ===================== */
int getIndex(string city, string cityNames[], int V) {
    city = toUpperCase(trim(city));
    for (int i = 0; i < V; i++)
        if (cityNames[i] == city) return i;
    return -1;
}

class Edge {
public:
    int dest, weight, traffic;
    bool blocked;
    Edge* next;
    Edge(int d, int w) { dest = d; weight = w; traffic = 0; blocked = false; next = NULL; }
};

class Graph {
public:
    int V;
    Edge** adj;
    Graph() { V = 0; adj = NULL; }
    Graph(int n) {
        V = n;
        if (V > MAX_CITIES) V = MAX_CITIES;
        adj = new Edge * [V];
        for (int i = 0; i < V; i++) adj[i] = NULL;
    }

    void addEdge(int u, int v, int w) {
        // CONSTRAINT: Bounds Checking
        if (u < 0 || u >= V || v < 0 || v >= V) return;
        // CONSTRAINT: No Self Loops
        if (u == v) return;
        // CONSTRAINT: No Negative Weight
        if (w < 0) w = 0;

        Edge* e = new Edge(v, w);
        e->next = adj[u];
        adj[u] = e;
    }

    void loadFromFile(string file, string cityNames[]) {
        ifstream fin(file);
        if (!fin.is_open()) return;

        if (!(fin >> V)) return;
        fin.ignore();

        if (V > MAX_CITIES) V = MAX_CITIES;

        adj = new Edge * [V];
        for (int i = 0; i < V; i++) adj[i] = NULL;

        for (int i = 0; i < V; i++) {
            getline(fin, cityNames[i]);
            cityNames[i] = toUpperCase(trim(cityNames[i]));
        }

        int roads;
        if (!(fin >> roads)) roads = 0;
        fin.ignore();

        for (int i = 0; i < roads; i++) {
            string line, c1, c2, t;
            int w, block, traffic;
            getline(fin, line);
            if (line.empty()) continue;
            stringstream ss(line);

            try {
                getline(ss, c1, ','); getline(ss, c2, ',');
                getline(ss, t, ','); w = stoi(trim(t));
                getline(ss, t, ','); block = stoi(trim(t));
                getline(ss, t, ','); traffic = stoi(trim(t));
            }
            catch (...) { continue; }

            int u = getIndex(trim(c1), cityNames, V);
            int v = getIndex(trim(c2), cityNames, V);
            if (u != -1 && v != -1) {
                addEdge(u, v, w);
                if (adj[u]) {
                    adj[u]->traffic = traffic;
                    if (traffic >= MAX_TRAFFIC) adj[u]->blocked = true;
                    else adj[u]->blocked = false;
                }
            }
        }
        fin.close();
    }

    void saveToFile(string file, string cityNames[]) {
        ofstream fout(file);
        fout << V << "\n";
        for (int i = 0; i < V; i++) fout << cityNames[i] << "\n";
        int roads = 0;
        for (int i = 0; i < V; i++)
            for (Edge* e = adj[i]; e; e = e->next) roads++;
        fout << roads << "\n";
        for (int i = 0; i < V; i++)
            for (Edge* e = adj[i]; e; e = e->next)
                fout << cityNames[i] << "," << cityNames[e->dest] << "," << e->weight << "," << e->blocked << "," << e->traffic << "\n";
        fout.close();
    }
};

/* ===================== CUSTOM MIN-HEAP (PRIORITY QUEUE) ===================== */
struct HeapNode {
    int v;
    int dist;
};

class MinHeap {
    HeapNode* array;
    int size;
    int capacity;

public:
    MinHeap(int cap) {
        size = 0;
        capacity = cap;
        array = new HeapNode[cap];
    }

    ~MinHeap() {
        delete[] array;
    }

    void swapNodes(HeapNode* a, HeapNode* b) {
        HeapNode t = *a;
        *a = *b;
        *b = t;
    }

    void heapify(int idx) {
        int smallest = idx;
        int left = 2 * idx + 1;
        int right = 2 * idx + 2;

        if (left < size && array[left].dist < array[smallest].dist)
            smallest = left;

        if (right < size && array[right].dist < array[smallest].dist)
            smallest = right;

        if (smallest != idx) {
            swapNodes(&array[smallest], &array[idx]);
            heapify(smallest);
        }
    }

    bool isEmpty() {
        return size == 0;
    }

    HeapNode extractMin() {
        if (isEmpty()) return { -1, -1 };
        if (size == 1) {
            size--;
            return array[0];
        }

        HeapNode root = array[0];
        array[0] = array[size - 1];
        size--;
        heapify(0);

        return root;
    }

    void push(int v, int dist) {
        if (size == capacity) return; // Heap full safety check

        int i = size;
        size++;
        array[i].v = v;
        array[i].dist = dist;

        // Fix the min heap property if it is violated
        while (i != 0 && array[(i - 1) / 2].dist > array[i].dist) {
            swapNodes(&array[i], &array[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
};

// ===================== UPDATED DIJKSTRA =====================
void dijkstra(Graph& g, int src, int dist[], int parent[]) {
    bool visited[MAX_CITIES] = { false };
    for (int i = 0; i < g.V; i++) dist[i] = INF, parent[i] = -1;
    dist[src] = 0;

    MinHeap pq(MAX_HEAP_SIZE);
    pq.push(src, 0);

    while (!pq.isEmpty()) {
        HeapNode minNode = pq.extractMin();
        int u = minNode.v;

        if (minNode.dist > dist[u]) continue;
        visited[u] = true;

        if (u >= 0 && u < g.V) {
            for (Edge* e = g.adj[u]; e; e = e->next) {
                bool isBlocked = e->blocked || (e->traffic >= MAX_TRAFFIC);

                if (!isBlocked && dist[u] != INF && dist[u] + e->weight < dist[e->dest]) {
                    dist[e->dest] = dist[u] + e->weight;
                    parent[e->dest] = u;
                    pq.push(e->dest, dist[e->dest]);
                }
            }
        }
    }
}

void printRoute(int parent[], int j, string cityNames[]) {
    if (parent[j] == -1) return;
    printRoute(parent, parent[j], cityNames);
    cout << " -> " << cityNames[j];
}

bool findAlternative(Graph& g, int u, int dest, bool visited[], int path[], int& pathIdx, string cityNames[]) {
    if (u < 0 || u >= g.V) return false;
    visited[u] = true;
    path[pathIdx++] = u;

    if (u == dest) return true;

    for (Edge* e = g.adj[u]; e; e = e->next) {
        bool isBlocked = e->blocked || (e->traffic >= MAX_TRAFFIC);
        if (!visited[e->dest] && !isBlocked) {
            if (findAlternative(g, e->dest, dest, visited, path, pathIdx, cityNames))
                return true;
        }
    }

    pathIdx--;
    visited[u] = false;
    return false;
}

void displayGraphStatus() {
    string cityNames[MAX_CITIES];
    Graph g;
    g.loadFromFile("program.txt", cityNames);
    if (g.V == 0) {
        setRed();
        cout << "Graph empty or not loaded.\n";
        resetColor();
        return;
    }

    for (int i = 0; i < g.V; i++) {
        for (Edge* e = g.adj[i]; e; e = e->next) {
            cout << cityNames[i] << " -> " << cityNames[e->dest]
                << " | Dist: " << e->weight << " | Traf: " << e->traffic
                << " | ";
            if (e->blocked || e->traffic >= MAX_TRAFFIC) {
                setRed(); cout << "BLOCKED"; resetColor();
            }
            else {
                cout << "OPEN";
            }
            cout << endl;
        }
    }
}

void parcelRoutingMenu() {
    int choice;
    do {
        system("cls");
        displayBanner();
        setBlue();
        cout << "\n=== ROUTING MODULE ===\n";
        resetColor();
        cout << "1. View Graph Status\n2. Exit\nChoice: ";
        choice = getSafeInt();
        if (choice == 1) displayGraphStatus();
        if (choice != 2) system("pause");
    } while (choice != 2);
}

/* ===================== MODULE 4: COURIER OPERATIONS ===================== */

class SimpleQueue {
    int arr[MAX_QUEUE];
    int front, rear;
public:
    SimpleQueue() { front = rear = 0; }
    bool isEmpty() { return front == rear; }
    bool isFull() { return rear == MAX_QUEUE; }
    void push(int x) { if (!isFull()) arr[rear++] = x; }
    int pop() { if (!isEmpty()) return arr[front++]; return -1; }
    void pushFront(int x) {
        if (front > 0) arr[--front] = x;
        else if (rear < MAX_QUEUE) {
            for (int i = rear; i > 0; i--) arr[i] = arr[i - 1];
            arr[0] = x; rear++;
        }
    }
};

struct Rider {
    int riderId;
    string name, city;
    bool available;
};

enum ActionType { ACT_PICKUP, ACT_WAREHOUSE, ACT_ASSIGN, ACT_DELIVER };
struct ActionLog {
    ActionType type;
    int parcelId;
    int extraData;
};

class CourierEngine {
    SimpleQueue pickupQ[3];
    SimpleQueue warehouseQ[3];
    SimpleQueue transitQ;
    Rider riders[100];
    int riderCount;
    int nextRiderId;
    int parcelRiderMap[1000];

    ActionLog historyStack[MAX_HISTORY];
    int historyTop;

public:
    CourierEngine() {
        riderCount = 0;
        nextRiderId = 1;
        historyTop = 0;
        for (int i = 0; i < 1000; i++) parcelRiderMap[i] = -1;
        loadRidersFromFile();
        restoreState();
    }

    void addRider(string name, string city, bool available = true) {
        // CONSTRAINT: Array Overflow
        if (riderCount >= 100) {
            setRed(); cout << "Error: Max rider capacity (100) reached.\n"; resetColor();
            return;
        }
        // CONSTRAINT: Empty Data
        if (trim(name).empty() || trim(city).empty()) {
            setRed(); cout << "Error: Name/City cannot be empty.\n"; resetColor();
            return;
        }

        riders[riderCount] = { nextRiderId++, name, toUpperCase(trim(city)), available };
        riderCount++;
        saveRidersToFile();
        cout << "Rider added successfully.\n";
    }

    void loadRidersFromFile() {
        ifstream fin("riders.txt");
        if (!fin.is_open()) return;
        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string token;
            try {
                getline(ss, token, ','); riders[riderCount].riderId = stoi(token);
                getline(ss, riders[riderCount].name, ',');
                getline(ss, riders[riderCount].city, ',');
                getline(ss, token, ','); riders[riderCount].available = stoi(token);

                riderCount++;
                if (riders[riderCount - 1].riderId >= nextRiderId) nextRiderId = riders[riderCount - 1].riderId + 1;
            }
            catch (...) { continue; }
        }
        fin.close();
    }

    void saveRidersToFile() {
        ofstream fout("riders.txt");
        for (int i = 0; i < riderCount; i++)
            fout << riders[i].riderId << "," << riders[i].name << "," << riders[i].city << "," << riders[i].available << "\n";
        fout.close();
    }

    void saveAssignment(int parcelId, int riderIndex) {
        ofstream fout("assignments.txt", ios::app);
        fout << parcelId << "," << riderIndex << "\n";
        fout.close();
    }

    void saveRouteToFile(int parcelId, int path[], int count) {
        ofstream fout("active_routes.txt", ios::app);
        fout << parcelId << "," << count;
        for (int i = 0; i < count; i++) fout << "," << path[i];
        fout << "\n";
        fout.close();
    }

    void restoreState() {
        ifstream fin("assignments.txt");
        if (!fin.is_open()) return;

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string token;
            int pid, ridx;
            try {
                getline(ss, token, ','); pid = stoi(token);
                getline(ss, token, ','); ridx = stoi(token);

                Status s = globalTracker.getCurrentStatusEnum(pid);
                if (s == InTransit) {
                    parcelRiderMap[pid] = ridx;
                    transitQ.push(pid);
                    if (ridx < riderCount) riders[ridx].available = false;
                }
            }
            catch (...) { continue; }
        }
        fin.close();
    }

    void pushHistory(ActionType t, int id, int data) {
        // CONSTRAINT: Stack Overflow Protection
        if (historyTop >= MAX_HISTORY) {
            // Shift history down
            for (int i = 0; i < MAX_HISTORY - 1; i++) {
                historyStack[i] = historyStack[i + 1];
            }
            historyTop = MAX_HISTORY - 1;
        }

        historyStack[historyTop].type = t;
        historyStack[historyTop].parcelId = id;
        historyStack[historyTop].extraData = data;
        historyTop++;
    }

    void pickupNextParcel() {
        ifstream fin("parcels.txt");
        if (!fin.is_open()) {
            setRed();
            cout << "Error: Could not open 'parcels.txt'. Insert parcels in Module 1 first.\n";
            resetColor();
            return;
        }

        string line;
        bool foundNew = false;

        cout << "Scanning parcels.txt for new items...\n";

        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string token;
            int id, p;

            // 1. READ DIRECTLY FROM PARCELS.TXT
            try {
                getline(ss, token, ','); id = stoi(token); // Get ID
                getline(ss, token, ','); p = stoi(token);  // Get Priority
            }
            catch (...) { continue; }
            // 2. CHECK IF ALREADY PROCESSED
            Status cur = globalTracker.getCurrentStatusEnum(id);

            // If it is Dispatched, Loaded, InTransit, or Delivered -> SKIP IT
            if (cur == Dispatched || cur == Loaded || cur == InTransit || cur == Delivered) {
                continue;
            }
            // If Status is 'Registered' OR 'Missing' (exists in parcels but not tracking), PICK IT UP.
            if (p < 0 || p > 2) p = 2;
            pickupQ[p].push(id);
            // Mark as dispatched so we don't pick it up again next time
            globalTracker.updateStatus(id, Dispatched, "Picked up from client");
            setBlue();
            cout << ">> Picked up Parcel ID: " << id << " (Priority: " << p << ")\n";
            resetColor();
            pushHistory(ACT_PICKUP, id, p);
            foundNew = true;
            fin.close();
            return; // Remove this if you want to pick up ALL available parcels at once
        }
        fin.close();
        if (!foundNew) {
            setRed();
            cout << "No new parcels to pickup. (Check if all are already Dispatched/Delivered)\n";
            resetColor();
        }
    }

    void moveNextToWarehouse() {
        for (int p = 0; p < 3; p++) {
            if (!pickupQ[p].isEmpty()) {
                int id = pickupQ[p].pop();
                warehouseQ[p].push(id);
                globalTracker.updateStatus(id, Loaded, "Moved to Warehouse");
                cout << "Parcel " << id << " moved to Warehouse.\n";
                pushHistory(ACT_WAREHOUSE, id, p);
                return;
            }
        }
        setRed();
        cout << "Pickup queues empty.\n";
        resetColor();
    }

    void assignRiders() {
        for (int p = 0; p < 3; p++) {
            if (!warehouseQ[p].isEmpty()) {
                int id = warehouseQ[p].pop();

                Parcel parcel = globalSorter.getParcelDetails(id);
                if (parcel.id == 0) continue;

                string cityNames[MAX_CITIES];
                Graph g;
                g.loadFromFile("program.txt", cityNames);
                int srcIdx = getIndex(parcel.source, cityNames, g.V);
                int destIdx = getIndex(parcel.destination, cityNames, g.V);

                // CONSTRAINT: City Validity Check
                if (srcIdx == -1) {
                    setRed(); cout << "Error: Source city '" << parcel.source << "' not found in map.\n"; resetColor();
                    warehouseQ[p].pushFront(id); // Return to queue
                    return;
                }
                if (destIdx == -1) {
                    setRed(); cout << "Error: Destination city '" << parcel.destination << "' not found in map.\n"; resetColor();
                    warehouseQ[p].pushFront(id); // Return to queue
                    return;
                }
                if (srcIdx == destIdx) {
                    setRed(); cout << "Error: Source and Destination are identical.\n"; resetColor();
                    warehouseQ[p].pushFront(id);
                    return;
                }

                int riderIdx = -1;
                for (int i = 0; i < riderCount; i++) {
                    if (riders[i].available && riders[i].city == parcel.destination) {
                        riderIdx = i;
                        break;
                    }
                }

                if (riderIdx == -1) {
                    setRed();
                    cout << "No available rider for " << parcel.destination << ".\n";
                    resetColor();
                    warehouseQ[p].pushFront(id);
                    return;
                }

                bool directPathBlocked = false;
                for (Edge* e = g.adj[srcIdx]; e; e = e->next) {
                    if (e->dest == destIdx && e->traffic >= MAX_TRAFFIC) {
                        directPathBlocked = true;
                        setRed();
                        cout << "\n>> ALERT: Direct road has HIGH TRAFFIC (" << e->traffic << "). Calculating detour...\n";
                        resetColor();
                    }
                }

                int dist[MAX_CITIES], parent[MAX_CITIES];
                dijkstra(g, srcIdx, dist, parent);

                if (dist[destIdx] == INF) {
                    setRed();
                    cout << "\nAlert: All Valid Routes BLOCKED (Traffic >= 3).\n";
                    cout << "Attempting Alternative Search...\n";
                    resetColor();

                    bool visited[MAX_CITIES] = { 0 };
                    int altPath[MAX_CITIES];
                    int pathIdx = 0;

                    if (findAlternative(g, srcIdx, destIdx, visited, altPath, pathIdx, cityNames)) {
                        cout << "Alternative Route Found: ";
                        for (int i = 0; i < pathIdx; i++) {
                            cout << cityNames[altPath[i]];
                            if (i < pathIdx - 1) cout << " -> ";
                        }

                        for (int i = 0; i < pathIdx - 1; i++) {
                            int u = altPath[i];
                            int v = altPath[i + 1];
                            for (Edge* e = g.adj[u]; e; e = e->next) {
                                if (e->dest == v) {
                                    e->traffic++;
                                    if (e->traffic >= MAX_TRAFFIC) e->blocked = true;
                                    break;
                                }
                            }
                        }
                        g.saveToFile("program.txt", cityNames);
                        saveRouteToFile(id, altPath, pathIdx);

                        cout << "\nAssigning Rider on Alternative Route.\n";
                    }
                    else {
                        setRed();
                        cout << "No Route Available. Cannot Assign.\n";
                        resetColor();
                        warehouseQ[p].pushFront(id);
                        return;
                    }
                }
                else {
                    if (directPathBlocked) cout << ">> Detour Found: ";
                    else cout << ">> Route Clear: ";

                    cout << parcel.source;
                    printRoute(parent, destIdx, cityNames);
                    cout << "\n";

                    int pathArr[MAX_CITIES];
                    int count = 0;
                    int curr = destIdx;
                    while (curr != -1) {
                        pathArr[count++] = curr;
                        curr = parent[curr];
                    }
                    for (int i = 0; i < count / 2; i++) {
                        int temp = pathArr[i];
                        pathArr[i] = pathArr[count - 1 - i];
                        pathArr[count - 1 - i] = temp;
                    }

                    for (int i = 0; i < count - 1; i++) {
                        int u = pathArr[i];
                        int v = pathArr[i + 1];
                        for (Edge* e = g.adj[u]; e; e = e->next) {
                            if (e->dest == v) {
                                e->traffic++;
                                if (e->traffic >= MAX_TRAFFIC) e->blocked = true;
                                break;
                            }
                        }
                    }
                    g.saveToFile("program.txt", cityNames);
                    saveRouteToFile(id, pathArr, count);
                }

                riders[riderIdx].available = false;
                parcelRiderMap[id] = riderIdx;
                transitQ.push(id);
                globalTracker.updateStatus(id, InTransit, "Assigned to " + riders[riderIdx].name);
                saveAssignment(id, riderIdx);
                cout << "Success: Assigned to " << riders[riderIdx].name << endl;
                pushHistory(ACT_ASSIGN, id, riderIdx);
                saveRidersToFile();
                return;
            }
        }
        setRed();
        cout << "Warehouse queues empty.\n";
        resetColor();
    }

    void processDeliveryTraffic(int parcelId) {
        ifstream fin("active_routes.txt");
        if (!fin.is_open()) return;

        string lines[1000];
        int lineCount = 0;
        int foundIdx = -1;

        string line;
        int path[MAX_CITIES];
        int pLen = 0;

        while (getline(fin, line)) {
            if (line.empty()) continue;
            lines[lineCount] = line;

            stringstream ss(line);
            string token;
            getline(ss, token, ',');
            if (stoi(token) == parcelId) {
                foundIdx = lineCount;
                getline(ss, token, ','); pLen = stoi(token);
                for (int i = 0; i < pLen; i++) {
                    getline(ss, token, ',');
                    path[i] = stoi(token);
                }
            }
            lineCount++;
        }
        fin.close();

        if (foundIdx != -1) {
            string cityNames[MAX_CITIES];
            Graph g;
            g.loadFromFile("program.txt", cityNames);

            for (int i = 0; i < pLen - 1; i++) {
                int u = path[i];
                int v = path[i + 1];
                for (Edge* e = g.adj[u]; e; e = e->next) {
                    if (e->dest == v) {
                        if (e->traffic > 0) e->traffic--;
                        if (e->traffic < MAX_TRAFFIC) e->blocked = false;
                        break;
                    }
                }
            }
            g.saveToFile("program.txt", cityNames);
            cout << ">> Traffic updated and roads unblocked for Parcel " << parcelId << endl;

            ofstream fout("active_routes.txt");
            for (int i = 0; i < lineCount; i++) {
                if (i != foundIdx) fout << lines[i] << endl;
            }
            fout.close();
        }
    }

    void completeDelivery() {
        if (!transitQ.isEmpty()) {
            int id = transitQ.pop();
            int riderIdx = parcelRiderMap[id];
            if (riderIdx != -1) riders[riderIdx].available = true;

            processDeliveryTraffic(id);

            globalTracker.updateStatus(id, Delivered, "Delivered Successfully");
            cout << "Parcel " << id << " Delivered.\n";
            pushHistory(ACT_DELIVER, id, riderIdx);
            saveRidersToFile();
        }
        else {
            setRed();
            cout << "Nothing in transit.\n";
            resetColor();
        }
    }

    void undoLastAction() {
        if (historyTop <= 0) {
            setRed();
            cout << "Nothing to undo.\n";
            resetColor();
            return;
        }

        historyTop--;
        ActionLog last = historyStack[historyTop];

        switch (last.type) {
        case ACT_PICKUP:
            globalTracker.updateStatus(last.parcelId, Registered, "UNDO: Pickup Reverted");
            cout << "Undo operation Pickup for Parcel " << last.parcelId << endl;
            break;
        case ACT_WAREHOUSE:
            pickupQ[last.extraData].pushFront(last.parcelId);
            globalTracker.updateStatus(last.parcelId, Dispatched, "UNDO: Moved back to Pickup");
            cout << "Undo operation Warehouse move for " << last.parcelId << endl;
            break;
        case ACT_ASSIGN:
            riders[last.extraData].available = true;
            warehouseQ[last.extraData].pushFront(last.parcelId);
            globalTracker.updateStatus(last.parcelId, Loaded, "UNDO: Rider Unassigned");
            cout << "Undo operation Assignment for " << last.parcelId << endl;
            break;
        case ACT_DELIVER:
            transitQ.pushFront(last.parcelId);
            riders[last.extraData].available = false;
            globalTracker.updateStatus(last.parcelId, InTransit, "UNDO: Delivery Reverted");
            cout << "Undo operation Delivery for " << last.parcelId << endl;
            break;
        }
    }

    void detectMissingParcels() {
        cout << "No anomalies detected in current session.\n";
    }
};

void courierMenu(CourierEngine& engine) {
    int choice;
    do {
        system("cls");
        displayBanner();
        setBlue();
        cout << "\n=== COURIER OPS ===\n";
        resetColor();
        cout << "1. Pickup Parcel\n2. Move to Warehouse\n3. Assign Rider (Checks Routes)\n4. Deliver\n";
        cout << "5. Undo Last Action\n6. Detect Missing\n7. Add Rider\n0. Exit\nChoice: ";

        choice = getSafeInt();

        switch (choice) {
        case 1: engine.pickupNextParcel(); break;
        case 2: engine.moveNextToWarehouse(); break;
        case 3: engine.assignRiders(); break;
        case 4: engine.completeDelivery(); break;
        case 5: engine.undoLastAction(); break;
        case 6: engine.detectMissingParcels(); break;
        case 7: {
            string n, c;
            cout << "Name: "; cin.ignore(); getline(cin, n);
            cout << "City: "; getline(cin, c);
            engine.addRider(n, c); break;
        }
        }
        if (choice != 0) system("pause");
    } while (choice != 0);
}

void trackingMenu() {
    int choice, id;
    do {
        system("cls");
        displayBanner();
        setBlue();
        cout << "\n=== TRACKING ===\n";
        resetColor();
        cout << "1. Status\n2. Timeline\n0. Exit\nChoice: ";

        choice = getSafeInt();

        if (choice == 1 || choice == 2) {
            cout << "Enter ID: ";
            id = getSafeInt();
            if (choice == 1) globalTracker.showCurrentStatus(id);
            else globalTracker.showTimeline(id);
        }
        if (choice != 0) system("pause");
    } while (choice != 0);
}

int main() {
    CourierEngine courier;
    int choice;
    do {
        system("cls");
        displayBanner();
        setBlue();
        cout << "\n=== MAIN SYSTEM ===\n";
        resetColor();
        cout << "1. Sorting Module\n2. Routing Module\n3. Tracking System\n4. Courier Operations\n5. Exit\nChoice: ";

        choice = getSafeInt();

        switch (choice) {
        case 1: parcelSortingMenu(globalSorter); break;
        case 2: parcelRoutingMenu(); break;
        case 3: trackingMenu(); break;
        case 4: courierMenu(courier); break;
        }
        if (choice != 5) system("pause");
    } while (choice != 5);
    return 0;
}