#include <iostream>  
#include <string>   
#include <limits>    

using namespace std;

#define MAX_CITIES 20         
#define MAX_FLIGHTS_PER_CITY 10 

struct Edge {
    int destinationCityIndex; 
    int cost;                 
};

struct CityNode {
    string name;                      
    Edge flights[MAX_FLIGHTS_PER_CITY]; 
    int numFlights;                     
};

class Graph {
private:
    CityNode cities[MAX_CITIES]; 
    int cityCount;               

    int getCityIndex(const string& cityName) const {
        for (int i = 0; i < cityCount; ++i) {
            if (cities[i].name == cityName) {
                return i;
            }
        }
        return -1; 
    }

   
    void dfs(int currentCityIndex, bool visited[]) const {
        visited[currentCityIndex] = true;

        for (int i = 0; i < cities[currentCityIndex].numFlights; ++i) {
            int neighborIndex = cities[currentCityIndex].flights[i].destinationCityIndex;
            
            if (!visited[neighborIndex]) {
                dfs(neighborIndex, visited);
            }
        }
    }

public:
   
    Graph() : cityCount(0) {
        for(int i = 0; i < MAX_CITIES; ++i) {
            cities[i].numFlights = 0;
        }
        cout << "Flight Path Graph initialized." << endl;
    }

    void addCity(const string& city) {
        if (cityCount >= MAX_CITIES) {
            cout << "Error: Maximum number of cities reached (" << MAX_CITIES << ")." << endl;
            return;
        }
        if (getCityIndex(city) != -1) {
            cout << "City '" << city << "' already exists." << endl;
            return;
        }
        cities[cityCount].name = city;
        cities[cityCount].numFlights = 0; 
        cityCount++;
        cout << "City '" << city << "' added to the graph." << endl;
    }

    void addEdge(const string& city1, const string& city2, int cost) {
        int index1 = getCityIndex(city1);
        int index2 = getCityIndex(city2);

        if (index1 == -1) {
            cout << "Error: Origin city '" << city1 << "' does not exist. Add it first." << endl;
            return;
        }
        if (index2 == -1) {
            cout << "Error: Destination city '" << city2 << "' does not exist. Add it first." << endl;
            return;
        }

        if (cities[index1].numFlights >= MAX_FLIGHTS_PER_CITY) {
            cout << "Error: Maximum outgoing flights reached for city '" << city1 << "'." << endl;
            return;
        }

        cities[index1].flights[cities[index1].numFlights].destinationCityIndex = index2;
        cities[index1].flights[cities[index1].numFlights].cost = cost;
        cities[index1].numFlights++;
        cout << "Flight path added: " << city1 << " -> " << city2 << " (Cost: " << cost << ")" << endl;
    }

    
    void displayGraph() const {
        if (cityCount == 0) {
            cout << "\nGraph is empty. No cities or flight paths to display." << endl;
            return;
        }

        cout << "\n--- Flight Paths (Adjacency List) ---" << endl;
      
        for (int i = 0; i < cityCount; ++i) {
            cout << cities[i].name << ":"; 
            
            if (cities[i].numFlights == 0) {
                cout << " (No outgoing flights)";
            } else {
                for (int j = 0; j < cities[i].numFlights; ++j) {
                    cout << " -> " << cities[cities[i].flights[j].destinationCityIndex].name
                         << " (Cost: " << cities[i].flights[j].cost << ")";
                }
            }
            cout << endl;
        }
    }

    bool isConnected() const {
        if (cityCount == 0) {
            cout << "\nGraph is empty, considered connected." << endl;
            return true; 
        }
        if (cityCount == 1) {
            cout << "\nGraph has only one city, considered connected." << endl;
            return true; 
        }

        bool visited[MAX_CITIES];
        
        for (int i = 0; i < cityCount; ++i) {
            visited[i] = false;
        }

        dfs(0, visited);

        for (int i = 0; i < cityCount; ++i) {
            if (!visited[i]) {
                cout << "\nGraph is NOT connected. City '" << cities[i].name << "' is unreachable from '"
                     << cities[0].name << "'." << endl;
                return false; 
            }
        }

        cout << "\nGraph is connected (all cities reachable from starting city)." << endl;
        return true;
    }
};

void displayMenu() {
    cout << "\n--- Flight Path Graph Operations ---" << endl;
    cout << "1. Add a new City" << endl;
    cout << "2. Add a Flight Path (Edge)" << endl;
    cout << "3. Display Graph" << endl;
    cout << "4. Check if Graph is Connected" << endl;
    cout << "5. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    Graph flightGraph;
    int choice;
    string city1, city2;
    int cost;

    do {
        displayMenu();
        cin >> choice;

        while (cin.fail()) {
            cout << "Invalid input. Please enter a number from the menu: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin >> choice;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 

        switch (choice) {
            case 1: 
                cout << "Enter city name to add: ";
                getline(cin, city1); 
                flightGraph.addCity(city1);
                break;
            case 2: 
                cout << "Enter origin city name: ";
                getline(cin, city1);
                cout << "Enter destination city name: ";
                getline(cin, city2);
                cout << "Enter flight cost (time/fuel): ";
                cin >> cost;
               
                while (cin.fail() || cost < 0) {
                    cout << "Invalid input. Please enter a non-negative integer for cost: ";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin >> cost;
                }
                
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
                flightGraph.addEdge(city1, city2, cost);
                break;
            case 3: 
                flightGraph.displayGraph();
                break;
            case 4: 
                flightGraph.isConnected();
                break;
            case 5: 
                cout << "Exiting Flight Path Graph program. Goodbye!" << endl;
                break;
            default: 
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 5); 

    return 0; 
}