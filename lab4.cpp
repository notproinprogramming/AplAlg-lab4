#include "graph.h"
#include <iostream>
#include <ostream>
#include <queue>
#include <vector>
class UnionFind {
    private:
        int n;
        std::vector<int> R;
        std::vector<int> List;
        std::vector<int> Next;
        std::vector<int> Size;
        std::vector<int> InternalNames;
        std::vector<int> ExternalNames;

    public:
        UnionFind(int number)
            : n(number),
              R(0),
              List(0),
              Next(0),
              Size(0),
              InternalNames(0),
              ExternalNames(0) {
            Reset();
        }

        void Reset() {
            R.clear();
            R.resize(n + 1);
            List.clear();
            List.resize(n + 1);
            Next.clear();
            Next.resize(n + 1);
            Size.clear();
            Size.resize(n + 1);
            InternalNames.clear();
            InternalNames.resize(n + 1);
            ExternalNames.clear();
            ExternalNames.resize(n + 1);

            for (int i = 1; i <= n; i++) {
                InternalNames[i] = i;
                ExternalNames[i] = i;
                R[i] = i;
                Next[i] = 0;
                List[i] = i;
                Size[i] = 1;
            }
        }
        int Find(int x) {
            if (x <= n && x > 0) {
                return ExternalNames[R[x]];
            } else {
                return 0;
            }
        }

        bool Union(int x, int y) // ExternalNames[x,y]
        {
            if (x <= n && x > 0 && y <= n && y > 0) {
                int A, B, x_1, z, last;
                if (Size[InternalNames[x]] > Size[InternalNames[y]]) {
                    A = InternalNames[y];
                    B = InternalNames[x];
                    x_1 = y;
                } else {
                    A = InternalNames[x];
                    B = InternalNames[y];
                    x_1 = x;
                }
                z = List[A];

                while (z != 0) {
                    R[z] = B;
                    last = z;
                    z = Next[z];
                }
                Next[last] = List[B];
                List[B] = List[A];
                List[A] = 0;
                Size[B] = Size[B] + Size[A];
                InternalNames[x_1] = B;
                ExternalNames[B] = x_1;
                return true;
            } else {
                return false;
            }
        }
        void Print() {
            int z = 0;
            std::cout << "========================\n";
            for (int i = 1; i <= n; i++) {
                if (List[i] != 0) {
                    std::cout << "[" << ExternalNames[i] << "," << i
                              << "] = { ";
                    z = List[i];
                    do {
                        if (Next[z] != 0) {
                            std::cout << z << " , ";
                        } else {
                            std::cout << z << " }\n";
                        }
                        z = Next[z];
                    } while (z != 0);
                }
            }
        }

        WNorGraph Kruskal(WNorGraph G) {

            WNorGraph MST(G.GetN());
            std::priority_queue<
                std::pair<double, std::vector<int>>,
                std::vector<std::pair<double, std::vector<int>>>,
                std::greater<std::pair<double, std::vector<int>>>>
                pq = G.AdjMatrToPQ();
            while (!pq.empty()) {
                int x = pq.top().second[0];
                int y = pq.top().second[1];

                double top = pq.top().first;
                if (Find(x) != Find(y)) {
                    Union(x, y);
                    MST.AddEdge(x, y, top);
                }
                pq.pop();
            }
            return MST;
        }
};

int main() {
    /*  UnionFind U(10);
      U.Print();
      U.Union(2, 4);
      U.Union(3, 5);
      U.Union(6, 7);
      U.Union(2, 5);
      U.Union(3, 6);
      U.Print();
  */
    WNorGraph G(5, 0.5, 1, 20);
    G.Print();
    if (G.IfConnectivity()) {
        std::cout << "Graph is connected\n";
    } else {
        std::cout << "Graph is NOT connected\n";
    }

    WNorGraph G_1(G.GetN());

    UnionFind U(G.GetN());
    G_1 = U.Kruskal(G);
    G_1.Print();
}
