#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
#include <stdexcept>

// Arco del grafo. Si no se da peso vale 1
template <typename T>
struct Edge {
    Edge(T from, T to, int weight = 1) {
        m_from = from;
        m_to = to;
        m_weight = weight;
    }

    T m_from;
    T m_to;
    int m_weight;
};

// Clase base: guarda los vertices y tiene los recorridos (BFS, DFS, Dijkstra),
// que son iguales sin importar si el grafo es matriz o lista.
// Cada representacion solo tiene que decir quienes son los vecinos de un vertice.
template <typename T>
class GraphBase {
    public:
        virtual ~GraphBase() {}

        virtual void addVertex(T vertex) = 0;
        virtual void addEdge(Edge<T> edge) = 0;
        virtual void removeVertex(T vertex) = 0;
        virtual void removeEdge(Edge<T> edge) = 0;
        virtual void print() = 0;

        // Recorrido a lo ancho. Solo visita lo alcanzable desde start
        void BFS(T start) {
            int s = requireIndex(start);
            std::vector<bool> visited(m_vertices.size(), false);
            std::queue<int> pending;

            visited[s] = true;
            pending.push(s);
            while (!pending.empty()) {
                int current = pending.front();
                pending.pop();
                std::cout << m_vertices[current] << " ";
                for (auto& n : neighbors(current)) {
                    if (!visited[n.first]) {
                        visited[n.first] = true;
                        pending.push(n.first);
                    }
                }
            }
            std::cout << "\n";
        }

        // Recorrido a profundidad. Solo visita lo alcanzable desde start
        void DFS(T start) {
            int s = requireIndex(start);
            std::vector<bool> visited(m_vertices.size(), false);
            dfs(s, visited);
            std::cout << "\n";
        }

        // Camino mas corto de start a todos los demas. Los pesos deben ser positivos
        void dijkstra(T start) {
            int s = requireIndex(start);
            int n = m_vertices.size();
            std::vector<int> dist(n, INT_MAX);
            std::vector<int> previous(n, -1);
            // (distancia, vertice), el de menor distancia sale primero
            std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pending;

            dist[s] = 0;
            pending.push({0, s});
            while (!pending.empty()) {
                int d = pending.top().first;
                int current = pending.top().second;
                pending.pop();
                if (d > dist[current]) continue; // ya se encontro un camino mejor

                for (auto& nb : neighbors(current)) {
                    int next = nb.first;
                    int newDist = d + nb.second;
                    if (newDist < dist[next]) {
                        dist[next] = newDist;
                        previous[next] = current;
                        pending.push({newDist, next});
                    }
                }
            }

            for (int i = 0; i < n; i++) {
                std::cout << m_vertices[s] << " -> " << m_vertices[i] << ": ";
                if (dist[i] == INT_MAX) {
                    std::cout << "no hay camino\n";
                    continue;
                }
                std::cout << "costo " << dist[i] << ", camino ";
                printPath(previous, i);
                std::cout << "\n";
            }
        }

    protected:
        std::vector<T> m_vertices;
        bool m_directed;

        // Regresa -1 si el vertice no existe
        int indexOf(const T& vertex) const {
            for (int i = 0; i < (int)m_vertices.size(); i++) {
                if (m_vertices[i] == vertex) return i;
            }
            return -1;
        }

        int requireIndex(const T& vertex) const {
            int i = indexOf(vertex);
            if (i == -1) throw std::invalid_argument("El vertice no existe en el grafo");
            return i;
        }

        // Lista de (indice del vecino, peso) de un vertice
        virtual std::vector<std::pair<int, int>> neighbors(int index) const = 0;

    private:
        void dfs(int current, std::vector<bool>& visited) {
            visited[current] = true;
            std::cout << m_vertices[current] << " ";
            for (auto& n : neighbors(current)) {
                if (!visited[n.first]) dfs(n.first, visited);
            }
        }

        void printPath(const std::vector<int>& previous, int index) {
            if (previous[index] != -1) {
                printPath(previous, previous[index]);
                std::cout << " -> ";
            }
            std::cout << m_vertices[index];
        }
};

// Grafo con lista de adyacencias
template <typename T>
class Graph : public GraphBase<T> {
    public:
        Graph(bool directed = false) {
            this->m_directed = directed;
        }

        Graph(std::vector<T> vertices, std::vector<Edge<T>> edges, bool directed = false) {
            this->m_directed = directed;
            for (auto& v : vertices) addVertex(v);
            for (auto& e : edges) addEdge(e);
        }

        void addVertex(T vertex) {
            if (this->indexOf(vertex) != -1) throw std::invalid_argument("El vertice ya existe");
            this->m_vertices.push_back(vertex);
            m_adj.push_back({});
        }

        // Si el arco ya existia se actualiza su peso
        void addEdge(Edge<T> edge) {
            int i = this->requireIndex(edge.m_from);
            int j = this->requireIndex(edge.m_to);
            if (edge.m_weight <= 0) throw std::invalid_argument("El peso debe ser mayor a 0");

            setEdge(i, j, edge.m_weight);
            if (!this->m_directed && i != j) setEdge(j, i, edge.m_weight);
        }

        // Elimina el vertice y todos los arcos que lo tocan
        void removeVertex(T vertex) {
            int k = this->requireIndex(vertex);

            m_adj.erase(m_adj.begin() + k);
            this->m_vertices.erase(this->m_vertices.begin() + k);
            for (auto& list : m_adj) {
                // quitar los arcos hacia k
                list.erase(std::remove_if(list.begin(), list.end(),
                    [k](const std::pair<int, int>& n) { return n.first == k; }), list.end());
                // los indices mayores a k bajaron una posicion
                for (auto& n : list) {
                    if (n.first > k) n.first--;
                }
            }
        }

        void removeEdge(Edge<T> edge) {
            int i = this->requireIndex(edge.m_from);
            int j = this->requireIndex(edge.m_to);
            if (!hasEdge(i, j)) throw std::invalid_argument("El arco no existe");

            eraseEdge(i, j);
            if (!this->m_directed && i != j) eraseEdge(j, i);
        }

        void print() {
            if (this->m_vertices.empty()) {
                std::cout << "El grafo esta vacio\n";
                return;
            }
            for (int i = 0; i < (int)this->m_vertices.size(); i++) {
                std::cout << this->m_vertices[i] << ":";
                for (auto& n : m_adj[i]) {
                    std::cout << " " << this->m_vertices[n.first] << "(" << n.second << ")";
                }
                std::cout << "\n";
            }
        }

    protected:
        std::vector<std::pair<int, int>> neighbors(int index) const {
            return m_adj[index];
        }

    private:
        // m_adj[i] = lista de (indice del vecino, peso)
        std::vector<std::vector<std::pair<int, int>>> m_adj;

        bool hasEdge(int i, int j) {
            for (auto& n : m_adj[i]) {
                if (n.first == j) return true;
            }
            return false;
        }

        void setEdge(int i, int j, int weight) {
            for (auto& n : m_adj[i]) {
                if (n.first == j) {
                    n.second = weight;
                    return;
                }
            }
            m_adj[i].push_back({j, weight});
        }

        void eraseEdge(int i, int j) {
            m_adj[i].erase(std::remove_if(m_adj[i].begin(), m_adj[i].end(),
                [j](const std::pair<int, int>& n) { return n.first == j; }), m_adj[i].end());
        }
};

// Grafo con matriz de adyacencias. 0 = no hay arco, por eso los pesos son > 0
template <typename T>
class GraphM : public GraphBase<T> {
    public:
        GraphM(bool directed = false) {
            this->m_directed = directed;
        }

        GraphM(std::vector<T> vertices, std::vector<Edge<T>> edges, bool directed = false) {
            this->m_directed = directed;
            for (auto& v : vertices) addVertex(v);
            for (auto& e : edges) addEdge(e);
        }

        void addVertex(T vertex) {
            if (this->indexOf(vertex) != -1) throw std::invalid_argument("El vertice ya existe");
            this->m_vertices.push_back(vertex);

            // nueva columna en cada fila y nueva fila
            for (auto& row : m_matrix) row.push_back(0);
            m_matrix.push_back(std::vector<int>(this->m_vertices.size(), 0));
        }

        // Si el arco ya existia se actualiza su peso
        void addEdge(Edge<T> edge) {
            int i = this->requireIndex(edge.m_from);
            int j = this->requireIndex(edge.m_to);
            if (edge.m_weight <= 0) throw std::invalid_argument("El peso debe ser mayor a 0");

            m_matrix[i][j] = edge.m_weight;
            if (!this->m_directed) m_matrix[j][i] = edge.m_weight;
        }

        // Elimina el vertice y todos los arcos que lo tocan
        void removeVertex(T vertex) {
            int k = this->requireIndex(vertex);

            m_matrix.erase(m_matrix.begin() + k);
            for (auto& row : m_matrix) row.erase(row.begin() + k);
            this->m_vertices.erase(this->m_vertices.begin() + k);
        }

        void removeEdge(Edge<T> edge) {
            int i = this->requireIndex(edge.m_from);
            int j = this->requireIndex(edge.m_to);
            if (m_matrix[i][j] == 0) throw std::invalid_argument("El arco no existe");

            m_matrix[i][j] = 0;
            if (!this->m_directed) m_matrix[j][i] = 0;
        }

        void print() {
            int n = this->m_vertices.size();
            if (n == 0) {
                std::cout << "El grafo esta vacio\n";
                return;
            }

            // ancho de columna segun el nombre mas largo
            int width = 4;
            for (auto& v : this->m_vertices) {
                width = std::max(width, (int)toText(v).size() + 2);
            }

            std::cout << std::setw(width) << " ";
            for (auto& v : this->m_vertices) std::cout << std::setw(width) << v;
            std::cout << "\n";
            for (int i = 0; i < n; i++) {
                std::cout << std::setw(width) << this->m_vertices[i];
                for (int j = 0; j < n; j++) std::cout << std::setw(width) << m_matrix[i][j];
                std::cout << "\n";
            }
        }

    protected:
        std::vector<std::pair<int, int>> neighbors(int index) const {
            std::vector<std::pair<int, int>> result;
            for (int j = 0; j < (int)m_matrix.size(); j++) {
                if (m_matrix[index][j] != 0) result.push_back({j, m_matrix[index][j]});
            }
            return result;
        }

    private:
        std::vector<std::vector<int>> m_matrix;

        // Para medir el ancho de impresion de cualquier tipo
        static std::string toText(const T& value) {
            std::ostringstream out;
            out << value;
            return out.str();
        }
};

// ---------------------------- Menu ----------------------------

std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;
    std::getline(std::cin, line);
    return line;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            return std::stoi(line);
        } catch (...) {
            std::cout << "Escribe un numero entero\n";
        }
    }
}

// Pide origen, destino y peso (el peso solo cuando se agrega)
Edge<std::string> readEdge(bool askWeight) {
    std::string from = readLine("Vertice origen: ");
    std::string to = readLine("Vertice destino: ");
    int weight = askWeight ? readInt("Peso: ") : 1;
    return Edge<std::string>(from, to, weight);
}

void showMenu() {
    std::cout << "\n===== MENU GRAFO =====\n";
    std::cout << "1. Agregar vertice\n";
    std::cout << "2. Agregar arco\n";
    std::cout << "3. Eliminar vertice\n";
    std::cout << "4. Eliminar arco\n";
    std::cout << "5. Imprimir grafo\n";
    std::cout << "6. BFS\n";
    std::cout << "7. DFS\n";
    std::cout << "8. Dijkstra\n";
    std::cout << "0. Salir\n";
}

void menu(GraphBase<std::string>& g) {
    int option = -1;
    while (option != 0) {
        showMenu();
        option = readInt("Opcion: ");
        try {
            if (option == 1) {
                g.addVertex(readLine("Vertice: "));
                std::cout << "Vertice agregado\n";
            } else if (option == 2) {
                g.addEdge(readEdge(true));
                std::cout << "Arco agregado\n";
            } else if (option == 3) {
                g.removeVertex(readLine("Vertice a borrar: "));
                std::cout << "Vertice eliminado\n";
            } else if (option == 4) {
                g.removeEdge(readEdge(false));
                std::cout << "Arco eliminado\n";
            } else if (option == 5) {
                g.print();
            } else if (option == 6) {
                g.BFS(readLine("Vertice inicial: "));
            } else if (option == 7) {
                g.DFS(readLine("Vertice inicial: "));
            } else if (option == 8) {
                g.dijkstra(readLine("Vertice inicial: "));
            } else if (option != 0) {
                std::cout << "Opcion no valida\n";
            }
        } catch (const std::invalid_argument& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}

int main() {
    std::cout << "Representacion del grafo:\n1. Lista de adyacencias (Graph)\n2. Matriz de adyacencias (GraphM)\n";
    int type = readInt("Opcion: ");
    while (type != 1 && type != 2) type = readInt("Elige 1 o 2: ");

    std::string directedAnswer = readLine("Es dirigido? (s/n): ");
    bool directed = (directedAnswer == "s" || directedAnswer == "S");

    std::string exampleAnswer = readLine("Cargar grafo de ejemplo con el constructor? (s/n): ");
    bool example = (exampleAnswer == "s" || exampleAnswer == "S");

    std::vector<std::string> vertices;
    std::vector<Edge<std::string>> edges;
    if (example) {
        vertices = {"A", "B", "C", "D", "E"};
        edges = {
            Edge<std::string>("A", "B", 4),
            Edge<std::string>("A", "C", 1),
            Edge<std::string>("C", "B", 2),
            Edge<std::string>("B", "D", 1),
            Edge<std::string>("C", "D", 5),
            Edge<std::string>("D", "E", 3)
        };
    }

    if (type == 1) {
        Graph<std::string> g(vertices, edges, directed);
        menu(g);
    } else {
        GraphM<std::string> g(vertices, edges, directed);
        menu(g);
    }
    return 0;
}
