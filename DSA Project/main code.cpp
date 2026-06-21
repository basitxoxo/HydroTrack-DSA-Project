#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

const int inf = 9999;

struct Edge {
	int dest_id;
	int distance;
};

struct area {
	int id;
	string name;
	int consumption;
	bool is_active;
};

struct HeapNode {
	int zone_id;
	int distance;
};

class MinHeap {
private:
	vector<HeapNode> heap;
	void Build_heap(int index) {
		while (index > 0) {
			int parent = (index - 1) / 2;
			if (heap[index].distance < heap[parent].distance) {
				HeapNode temp = heap[index];
				heap[index] = heap[parent];
				heap[parent] = temp;
				index = parent;
			}
			else {
				break;
			}
		}
	}
	void Heapify(int index) {
		int size = heap.size();
		while (2 * index + 1 < size) {
			int left = 2 * index + 1;
			int right = 2 * index + 2;
			int smallest = left;
			if (right < size && heap[right].distance < heap[left].distance) {
				smallest = right;
			}
			if (heap[index].distance > heap[smallest].distance) {
				HeapNode temp = heap[index];
				heap[index] = heap[smallest];
				heap[smallest] = temp;
				index = smallest;
			}
			else {
				break;
			}
		}
	}
public:
	void push(HeapNode node) {
		heap.push_back(node);
		Build_heap(heap.size() - 1);
	}
	HeapNode pop() {
		HeapNode root = heap[0];
		heap[0] = heap.back();
		heap.pop_back();
		if (!heap.empty()) {
			Heapify(0);
		}
		return root;
	}
	bool isEmpty() {
		return heap.empty();
	}
};

struct QueNode {
	int data;
	QueNode* prev;
	QueNode* next;
};

class Queue {
public:
	QueNode* head = NULL;
	QueNode* tail = NULL;

	int pop() {
		if (head != NULL) {
			QueNode* temp = head;
			int val = temp->data;
			head = head->next;
			if (head != NULL) {
				head->prev = NULL;
			}
			else {
				tail = NULL;
			}
			delete temp;
			return val;
		}
		return -1;
	}

	void push(int val) {
		if (head == NULL) {
			QueNode* temp = new QueNode;
			temp->data = val;
			temp->next = NULL;
			temp->prev = NULL;

			head = temp;
			tail = head;
		}
		else {
			QueNode* temp = new QueNode;
			temp->data = val;
			temp->next = NULL;
			temp->prev = tail;

			tail->next = temp;
			tail = temp;
		}
	}

	bool empty() {
		return head == NULL;
	}

	int front() {
		if (head != NULL) {
			return head->data;
		}
		return -1;
	}
};

class CityGraph {
public:
	vector<Edge> adjList[100];
	area zones[100];
	bool zoneExists[100];
	int distances[100];
	int p_Nodes[100];

	CityGraph() {
		for (int i = 0; i < 100; i++) {
			zoneExists[i] = false;
			zones[i] = { i, "Null", 0, false };
			distances[i] = inf;
			p_Nodes[i] = -1;
		}
	}

	void MakeReport() {
		cout << "Water Consumption report" << endl;
		int total = 0;
		for (int i = 0; i < 100; i++) {
			if (zoneExists[i]) {
				cout << "Zone " << i << " (" << zones[i].name << ") : "
					<< zones[i].consumption << " liters" << endl;
				total += zones[i].consumption;
			}
		}
		cout << "Total consumption: " << total << " liters" << endl;
	}

	void add_area(int id, string name) {
		if (id < 0 || id >= 100) {
			return;
		}
		zones[id] = { id, name, 0, true };
		zoneExists[id] = true;
	}

	void addConnection(int u, int v, int weight) {
		if (u < 0 || u >= 100 || v < 0 || v >= 100) {
			return;
		}
		if (!zoneExists[u]) {
			cout << "Source Area does not exist" << endl;
			return;
		}
		if (!zoneExists[v]) {
			cout << "Destination Area does not exist" << endl;
			return;
		}
		adjList[u].push_back({ v, weight });
		adjList[v].push_back({ u, weight });
	}

	void removeConnection(int u, int v) {
		if (u < 0 || u >= 100 || v < 0 || v >= 100) {
			return;
		}
		for (auto it = adjList[u].begin(); it != adjList[u].end(); ++it) {
			if (it->dest_id == v) {
				adjList[u].erase(it);
				break;
			}
		}
		for (auto it = adjList[v].begin(); it != adjList[v].end(); ++it) {
			if (it->dest_id == u) {
				adjList[v].erase(it);
				break;
			}
		}
	}

	void BFS() {
		bool vis_table[100] = { false };
		Queue q;

		int start_node = -1;
		for (int i = 0; i < 100; i++) {
			if (zoneExists[i]) {
				start_node = i;
				break;
			}
		}
		if (start_node == -1) {
			cout << "No zones exist in the network" << endl;
			return;
		}
		q.push(start_node);
		vis_table[start_node] = true;

		cout << "BFS area Connectivity Check" << endl;
		cout << "Starting BFS from area " << start_node << zones[start_node].name;

		while (!q.empty()) {
			int node = q.front();
			q.pop();

			cout << node << " ";

			for (auto it = adjList[node].begin(); it != adjList[node].end(); it++) {
				int neighbor = it->dest_id;
				if (!vis_table[neighbor]) {
					vis_table[neighbor] = true;
					q.push(neighbor);
				}
			}
		}
		cout << endl;
	}

	void updateUsage(int zone_id, int amount) {
		if (zone_id >= 0 && zone_id < 100 && zoneExists[zone_id]) {
			zones[zone_id].consumption += amount;
		}
	}

	void printGraph() {
		cout << "Zone to all network connects" << endl;
		for (int v = 0; v < 100; v++) {
			if (zoneExists[v] || !adjList[v].empty()) {
				cout << "area " << v << " " << zones[v].name << ":" << endl;
				cout << "Head: ";
				for (auto i : adjList[v]) {
					cout << " -> (zone " << i.dest_id << ", " << i.distance << "km)";
				}
				cout << endl;
			}
		}
		cout << endl;
	}

	void DijkstraPath(int source_id) {
		if (source_id < 0 || source_id >= 100 || !zoneExists[source_id]) {
			cout << "Source not found." << endl;
			return;
		}
		for (int i = 0; i < 100; i++) {
			distances[i] = inf;
			p_Nodes[i] = -1;
		}

		MinHeap minHeap;
		distances[source_id] = 0;
		minHeap.push({ source_id, 0 });
		while (!minHeap.isEmpty()) {
			HeapNode temp = minHeap.pop();
			int u = temp.zone_id;
			if (temp.distance > distances[u]) {
				continue;
			}

			for (auto const& edge : adjList[u]) {
				int v = edge.dest_id;
				int weight = edge.distance;

				if (distances[u] + weight < distances[v]) {
					distances[v] = distances[u] + weight;
					p_Nodes[v] = u;
					minHeap.push({ v, distances[v] });
				}
			}
		}
		cout << "Routing optimized via ID: " << source_id << endl;
	}

	void PathTrace(int destination) {
		if (p_Nodes[destination] == -1) {
			cout << destination;
			return;
		}
		PathTrace(p_Nodes[destination]);
		cout << " -> " << destination;
	}

	void displayRoute(int v) {
		if (v < 0 || v >= 100 || !zoneExists[v]) {
			cout << "This area does not exist " << endl;
			return;
		}
		if (distances[v] == inf) {
			cout << "No pipe connection route available to area " << v << "." << endl;
		}
		else {
			cout << "Shortest path of pipe: ";
			PathTrace(v);
			cout << endl << "Total distance: " << distances[v] << "km" << endl;
		}
	}

	void detectFailures() {
		bool foundFailure = false;
		for (int i = 1; i < 100; i++) {
			if (zoneExists[i] && distances[i] == inf) {
				cout << "Area " << i << " " << zones[i].name << " is broken" << endl;
				foundFailure = true;
			}
		}
		if (!foundFailure) {
			cout << "All area are connected " << endl;
		}
	}

	void checkZoneStatus(int zone_id) {
		if (zone_id < 0 || zone_id >= 100 || !zoneExists[zone_id]) {
			cout << "Area does not exist." << endl;
			return;
		}
		if (distances[zone_id] == inf) {
			cout << "Water is not available for this area" << endl;
		}
		else {
			cout << "Water is available for area " << zone_id << endl;
			cout << "Shortest distance from source is: " << distances[zone_id] << " km" << endl;
			cout << "Path: ";
			PathTrace(zone_id);
			cout << endl;
		}
	}


	void saveNetwork() {
		string filename = "network_data.txt";
		ofstream file(filename);
		if (!file.is_open()) {
			cout << "File Not Created." << endl;
			return;
		}

		file << "zones" << endl;
		for (int i = 0; i < 100; i++) {
			if (zoneExists[i]) {
				file << zones[i].id << "," << zones[i].name << "," << zones[i].consumption << endl;
			}
		}

		file << "connections" << endl;
		for (int i = 0; i < 100; i++) {
			if (zoneExists[i]) {
				for (auto edge : adjList[i]) {
					if (i < edge.dest_id) {
						file << i << "," << edge.dest_id << "," << edge.distance << endl;
					}
				}
			}
		}

		file.close();
		cout << "File saved to " << filename << endl;
	}

	void loadNetwork() {
		string filename = "network_data.txt";
		ifstream file(filename);
		if (!file.is_open()) {
			cout << "No files found" << endl;
			return;
		}

		for (int i = 0; i < 100; i++) {
			zoneExists[i] = false;
			zones[i] = { i, "Null", 0, false };
			adjList[i].clear();
		}

		string line;
		int mode = 0;

		while (getline(file, line)) {
			if (line == "zones") {
				mode = 1;
				continue;
			}
			else if (line == "connections") {
				mode = 2;
				continue;
			}

			if (line.empty()) {
				continue;
			}

			stringstream ss(line);
			if (mode == 1) {
				int id, consumption;
				string name;
				char comma;

				ss >> id >> comma;
				getline(ss, name, ',');
				ss >> consumption;

				add_area(id, name);
				zones[id].consumption = consumption;
			}
			else if (mode == 2) {
				int u, v, dist;
				char comma1, comma2;

				ss >> u >> comma1 >> v >> comma2 >> dist;

				addConnection(u, v, dist);
			}
		}

		file.close();
		cout << "Network successfully loaded from " << filename << endl;
	}

};

void new_node(CityGraph& network) {
	int dstntion, km, u;

	cout << "Enter ID of the source: ";
	cin >> u;

	cout << "Enter ID of destination: ";
	cin >> dstntion;

	cout << "Enter distance towards destination: ";
	cin >> km;

	network.addConnection(u, dstntion, km);
	cout << "Pipe is added." << endl;
}

void new_admin() {
	string new_username, new_password;

	cout << "Enter new username: ";
	cin >> new_username;

	cout << "Enter password: ";
	cin >> new_password;

	ofstream file("admin.txt", ios::app);
	if (file.is_open()) {
		file << new_username << " " << new_password << endl;
		file.close();
		cout << "New admin is added" << endl;
	}
	else {
		cout << "Error in file" << endl;
	}
}

void customermodule(CityGraph& network) {
	int choice;
	do {
		cout << endl << "--- Customer Module ---" << endl;
		cout << "1. Display all networks" << endl;
		cout << "2. View shortest supply route" << endl;
		cout << "3. View Area Water Status" << endl;
		cout << "4. Exit" << endl;
		cout << "Enter choice: ";
		cin >> choice;

		switch (choice) {
		case 1:
			network.printGraph();
			break;
		case 2: {
			int dest;
			cout << "Enter destination area ID: ";
			cin >> dest;
			network.displayRoute(dest);
			break;
		}
		case 3:
		{
			int z;
			cout << "Enter area ID to check status: ";
			cin >> z;
			network.checkZoneStatus(z);
			break;
		}
		case 4:
			cout << "Exit" << endl;
			break;

		default:
			cout << "Invalid choice" << endl;
		}
	} while (choice != 4);
}

void adminmodule(CityGraph& network) {
	int admin_choice;
	do {
		cout << "\nAdmin Dashboard" << endl;
		cout << "1. Add Pipe Connection" << endl;
		cout << "2. Add Water Usage" << endl;
		cout << "3. Shortest Path between zones" << endl;
		cout << "4. Generate a report" << endl;
		cout << "5. Add new admin" << endl;
		cout << "6. Remove a Pipe" << endl;
		cout << "7. Add a new area" << endl;
		cout << "8. Save Network" << endl;
		cout << "9. Exit" << endl;
		cout << "Enter ur choice: ";
		cin >> admin_choice;

		string name;
		switch (admin_choice) {
		case 1:
			new_node(network);
			break;
		case 2: {
			int id, amount;
			cout << "Enter area ID: ";
			cin >> id;
			cout << "Enter water volume: ";
			cin >> amount;
			network.updateUsage(id, amount);
			break;
		}
		case 3: {
			int u, v;
			cout << "Enter Source Zone ID: ";
			cin >> u;
			cout << "Enter Destination Zone ID: ";
			cin >> v;
			network.DijkstraPath(u);
			network.displayRoute(v);
			break;
		}
		case 4: {
			network.MakeReport();
			network.detectFailures();
			break;
		}
		case 5:
		{
			new_admin();
			break;
		}
		case 6: {
			int u, v;
			cout << "Source zone ID of broken pipe: ";
			cin >> u;
			cout << "Destination zone ID of broken pipe: ";
			cin >> v;
			network.removeConnection(u, v);
			cout << "Pipe connection removed" << endl;
			break;
		}
		case 7: {
			int id;
			cout << "Enter new area ID: ";
			cin >> id;
			cout << "Enter area Name: ";
			cin.ignore();
			getline(cin, name);
			network.add_area(id, name);

			cout << "New area added." << endl;
			break;
		}
		case 8: {
			cout << "All networks are saved in file" << endl;
			network.saveNetwork();
			break;
		}
		case 9:
			cout << "Exiting" << endl;
			break;
		default:
			cout << "Wrong choice" << endl;
			break;
		}
	} while (admin_choice != 9);
}

void pre_assign_data(CityGraph& network) {
	network.add_area(1, "Gulshan Iqbal");
	network.add_area(2, "Saddi Town");
	network.add_area(3, "Dalmia");
	network.add_area(4, "Gulistan Johar");
	network.add_area(5, "Karsaz");
	network.add_area(6, "Clifton");
	network.add_area(7, "Saddar");
	network.add_area(8, "Malir");

	network.addConnection(1, 3, 20);
	network.addConnection(2, 1, 25);
	network.addConnection(3, 2, 30);
	network.addConnection(4, 2, 32);
	network.addConnection(5, 2, 18);
	network.addConnection(5, 4, 22);
	network.addConnection(6, 1, 15);
	network.addConnection(6, 5, 28);
	network.addConnection(7, 6, 12);
	network.addConnection(7, 3, 35);
	network.addConnection(8, 7, 10);
	network.addConnection(8, 2, 40);

	network.DijkstraPath(1);
}


int main() {
	CityGraph network;
	pre_assign_data(network);
	int choose;
	ofstream create_file("admin.txt", ios::app);
	if (create_file.is_open()) {
		create_file << "basit " << "1234" << endl;
		create_file.close();
	}
	do {
		cout << "Hydro track, Water management engine" << endl;
		cout << "1. Admin module" << endl;
		cout << "2. User module" << endl;
		cout << "3. Exit" << endl;
		cout << "Enter your choice: ";
		cin >> choose;

		switch (choose) {
		case 1: {
			ifstream file("admin.txt");
			string fileUser, filePass;
			string admin_username, admin_password;
			bool found = false;

			cout << endl << "ADMIN LOGIN" << endl;
			cout << "Enter username: ";
			cin >> admin_username;
			cout << "Enter password: ";
			cin >> admin_password;

			if (file.is_open()) {
				while (file >> fileUser >> filePass) {
					if (admin_username == fileUser && admin_password == filePass) {
						found = true;
						break;
					}
				}
				file.close();
			}

			if (found) {
				adminmodule(network);
			}
			else {
				cout << "Wrong username or password" << endl;
			}
			break;
		}
		case 2:
		{
			customermodule(network);
			break;
		}
		case 3:
		{
			cout << "Thanks for coming" << endl;
			break;
		}
		default:
		{
			cout << "Invalid choice" << endl;
			break;
		}
		}
	} while (choose != 3);
	system("pause");
	return 0;
}