#include<iostream>
#include<list>
#include<vector>
#include<climits>
// You are not allowed to include additional libraries, either in shortestP2P.hpp or shortestP2P.cc

#define INF 1000000
#define SIZE 800

using namespace std;

class ShortestP2P {
public:
    ShortestP2P() {}

    /* Read the graph from stdin
    * The input has the following format:
    *
    * Firstline: 1 unsigned int, the total number of vertices, X.
    * Secondline: 1 unsigned int, the total number of edges between vertices, Y.
    * A set of Y lines, each line contains tuple of 2 unsigned int and 1 int (not unsigned int!), in the format of: A(point 1, unsigned) B(point 2, unsigned) dist(distance, int)
    *
    * Example:
    * 4
    * 4
    * 0 1 5
    * 1 2 -1
    * 2 3 4
    * 3 1 6
    *
    *
    *
    *
    * Vertices that are not connected have a infinitly large distance. You may use INF (previously defined at the top of this cope snippet) for infinitly large distance.
    *
    * Special: when the graph is not proper, where there exist any pair of vertices whose minimum distance does not exist, terminate immediately by printing:
    * cout << "Invalid graph. Exiting." << endl;
    *
    * Note: vertex pairs that are not connected, which have infinitely large distances are not considered cases where "minimum distances do not exist".
    */
    void readGraph() {
        int edgeNumber;
        cin >> verticeNumber >> edgeNumber;
        for (int i = 0; i < verticeNumber; i++) {
            for (int j = 0; j < verticeNumber; j++) {
                adjaMat[i][j] = INF;
            }
            adjaMat[i][i] = 0;
        }
	    int start, end, length;
	    for (int i = 0; i < edgeNumber; i++) {
	        cin >> start >> end >> length;
	        //if (start >= verticeNumber or end >= verticeNumber) { cout << "Invalid vertice. Exiting"; exit(0); }
	        adjaMat[start][end] = length;
	    }
	    if (!is_validGraph()) {
	        cout << "Invalid graph. Exiting.";
	        exit(0);
	    }

        reweight();
        //printMat();
        for (int i = 0; i < verticeNumber; i++) {
            for (int j = 0; j < verticeNumber; j++) {
                dist_all[i][j] = adjaMat[i][j];
            }
        }
        for (int i = 0; i < verticeNumber; i++) {
            is_calculated[i] = false;
        }
    }

    /* Input: 2 vertices A and B
    * Output: distance between them.
    * cout << dist << endl;
    *
    * When the A and B are not connected print INF:
    * cout << "INF" << endl;
    */
    void distance(unsigned int A, unsigned int B) {
        if (is_calculated[A]) {
            print(dist_all[A][B]);
        } else {
            int n = verticeNumber;
            int dist[SIZE];
            for (int i = 0; i < n; i++) {
                dist[i] = INF;
            }
            dist[A] = 0;
            bool visited[SIZE];
            for (int i = 0; i < n; i++) {
                visited[i] = false;
            }
            for (int i = 0; i < n; i++) {
                int x = -1;
                for (int y = 0; y < n; y++) {
                    if (!visited[y] and (x == -1 or dist[y] < dist[x])) {
                        x = y;
                    }
                }
                visited[x] = true;
                for (int y = 0; y < n; y++) {
                    if (!visited[y] and adjaMat[x][y] < 100000) {
                        dist[y] = min(dist[y], dist[x] + adjaMat[x][y]);
                    }
                }
            }
            for (int i = 0; i < n; i++) {
                dist[i] -= h[A] - h[i];
            }
            print(dist[B]);
            copy(begin(dist), end(dist), begin(dist_all[A]));
            is_calculated[A] = true;
        }
    }

private:
    int verticeNumber;
    int adjaMat[SIZE][SIZE];
    int h[SIZE];
    int dist_all[SIZE][SIZE];
    bool is_calculated[SIZE];

    bool is_validGraph() {
        int n = verticeNumber;
        vector<int> dist(n, INF);
        dist[0] = 0;
        vector<int> listed(n, 0);
        list<int> q;
        q.push_back(0);
        listed[0] = 1;
        vector<int> relaxCount(n, 0);
        while (!q.empty()) {
            int i = q.front();
            q.erase(q.begin());
            listed[i] = 0;
            for (int j = 0; j < n; ++j) {
                if (adjaMat[i][j] != INF and dist[i] != INF and dist[i] + adjaMat[i][j] < dist[j]) {
                    dist[j] = dist[i] + adjaMat[i][j];
                    if (++relaxCount[j] >= n) {
                        return false;
                    }
                    if (!listed[j]) {
                        q.push_back(j);
                        listed[j] = 1;
                    }
                }
            }
        }
        return true;
    }

    void reweight() {
        int n = verticeNumber;
        int reweightedGraph[SIZE][SIZE];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                reweightedGraph[i][j] = adjaMat[i][j];
            }
            reweightedGraph[i][n] = INF;
            reweightedGraph[n][i] = 0;
        }
        reweightedGraph[n][n] = 0;

        for (int i = 0; i < n + 1; i++) {
            h[i] = INF;
        }
        bellmanFord(reweightedGraph, n);

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; ++j) {
                adjaMat[i][j] += h[i] - h[j];
            }
        }
    }

    void bellmanFord(const int g[SIZE][SIZE], int source) {
        int n = verticeNumber + 1;
        h[source] = 0;
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < n; k++) {
                    if (h[j] != INF and h[j] + g[j][k] < h[k]) {
                        h[k] = h[j] + g[j][k];
                    }
                }
            }
        }
    }

    void printMat() {
        int n = verticeNumber;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << adjaMat[i][j] << " ";
            }
            cout << endl;
        }
    }

    static void print(int n) {
        if (n > 100000) {
            cout << "INF" << endl;
        } else {
            cout << n << endl;
        }
    }

};
