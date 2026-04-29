#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

// Structura pentru a reprezenta un arc in graf
struct Arc {
    int destinatie;
    int pondere;
};

// Structura pentru nodurile din priority_queue (distanta, nod)
struct NodDistanta {
    int dist;
    int nod;

    // Operator pentru a ordona descrescator (min-priority queue)
    bool operator>(const NodDistanta& altul) const {
        return dist > altul.dist;
    }
};

const int INF = INT_MAX;

int main(int argc, char* argv[]) {
    // Verificam daca am primit argumentele necesare in linia de comanda
    if (argc < 3) {
        return 1;
    }

    // Deschiderea fisierelor folosind argumentele din linia de comanda
    ifstream fin(argv[1]);
    ofstream fout(argv[2]);

    int V, E, S;
    if (!(fin >> V >> E >> S)) return 0; // Citire V, E, S

    // Folosim o lista de adiacenta pentru eficienta memoriei
    vector<vector<Arc>> graf(V);
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        fin >> u >> v >> w; // Citire arc x y w
        graf[u].push_back({ v, w });
    }

    // Algoritmul Dijkstra pentru drum minim
    vector<int> distante(V, INF);
    distante[S] = 0;

    priority_queue<NodDistanta, vector<NodDistanta>, greater<NodDistanta>> pq;
    pq.push({ 0, S });

    while (!pq.empty()) {
        int d = pq.top().dist;
        int u = pq.top().nod;
        pq.pop();

        if (d > distante[u]) continue;

        for (const auto& arc : graf[u]) {
            if (distante[u] + arc.pondere < distante[arc.destinatie]) {
                distante[arc.destinatie] = distante[u] + arc.pondere;
                pq.push({ distante[arc.destinatie], arc.destinatie });
            }
        }
    }

    // Scrierea rezultatelor in fisierul de iesire
    for (int i = 0; i < V; ++i) {
        if (distante[i] == INF) {
            fout << "INF";
        }
        else {
            fout << distante[i];
        }
        if (i < V - 1) fout << " ";
    }
    fout << endl;

    // Inchiderea fisierelor
    fin.close();
    fout.close();

    return 0;
}