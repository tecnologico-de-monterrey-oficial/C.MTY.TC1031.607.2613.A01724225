#include <iostream>
#include <vector>

// Fila priorizada donde el dato mayor tiene la mayor prioridad
template <typename T>
class MaxHeap {
    public:
        // Agrega un dato a la fila priorizada. O(log n)
        void push(T value) {
            m_data.push_back(value);
            siftUp(m_data.size() - 1);
        }

        // Saca y regresa el dato con mayor prioridad. Precondicion: !empty(). O(log n)
        T pop() {
            T result = m_data.front();
            m_data.front() = m_data.back();
            m_data.pop_back();
            if (!m_data.empty()) siftDown(0);
            return result;
        }

        // Regresa el dato con mayor prioridad sin sacarlo. Precondicion: !empty(). O(1)
        T top() const {
            return m_data.front();
        }

        bool empty() const {
            return m_data.empty();
        }

        int size() const {
            return m_data.size();
        }

    private:
        std::vector<T> m_data;

        void siftUp(int i) {
            while (i > 0) {
                int parent = (i - 1) / 2;
                if (m_data[parent] >= m_data[i]) break;
                std::swap(m_data[parent], m_data[i]);
                i = parent;
            }
        }

        void siftDown(int i) {
            int n = m_data.size();
            while (true) {
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                int largest = i;
                if (left < n && m_data[left] > m_data[largest]) largest = left;
                if (right < n && m_data[right] > m_data[largest]) largest = right;
                if (largest == i) break;
                std::swap(m_data[i], m_data[largest]);
                i = largest;
            }
        }
};

// Fila priorizada donde el dato menor tiene la mayor prioridad
template <typename T>
class MinHeap {
    public:
        // Agrega un dato a la fila priorizada. O(log n)
        void push(T value) {
            m_data.push_back(value);
            siftUp(m_data.size() - 1);
        }

        // Saca y regresa el dato con mayor prioridad. Precondicion: !empty(). O(log n)
        T pop() {
            T result = m_data.front();
            m_data.front() = m_data.back();
            m_data.pop_back();
            if (!m_data.empty()) siftDown(0);
            return result;
        }

        // Regresa el dato con mayor prioridad sin sacarlo. Precondicion: !empty(). O(1)
        T top() const {
            return m_data.front();
        }

        bool empty() const {
            return m_data.empty();
        }

        int size() const {
            return m_data.size();
        }

    private:
        std::vector<T> m_data;

        void siftUp(int i) {
            while (i > 0) {
                int parent = (i - 1) / 2;
                if (m_data[parent] <= m_data[i]) break;
                std::swap(m_data[parent], m_data[i]);
                i = parent;
            }
        }

        void siftDown(int i) {
            int n = m_data.size();
            while (true) {
                int left = 2 * i + 1;
                int right = 2 * i + 2;
                int smallest = i;
                if (left < n && m_data[left] < m_data[smallest]) smallest = left;
                if (right < n && m_data[right] < m_data[smallest]) smallest = right;
                if (smallest == i) break;
                std::swap(m_data[i], m_data[smallest]);
                i = smallest;
            }
        }
};

// Heap Sort ascendente: se insertan todos en un MinHeap y se sacan en orden. O(n log n)
template <typename T>
std::vector<T> heapSortAscendente(const std::vector<T>& data) {
    MinHeap<T> heap;
    for (const T& value : data) heap.push(value);

    std::vector<T> sorted;
    while (!heap.empty()) sorted.push_back(heap.pop());
    return sorted;
}

// Heap Sort descendente: se insertan todos en un MaxHeap y se sacan en orden. O(n log n)
template <typename T>
std::vector<T> heapSortDescendente(const std::vector<T>& data) {
    MaxHeap<T> heap;
    for (const T& value : data) heap.push(value);

    std::vector<T> sorted;
    while (!heap.empty()) sorted.push_back(heap.pop());
    return sorted;
}

void imprimirLista(const std::vector<int>& data) {
    for (size_t i = 0; i < data.size(); i++) {
        std::cout << data[i] << (i + 1 < data.size() ? ", " : "\n");
    }
}

int main() {
    MaxHeap<int> maxHeap;
    MinHeap<int> minHeap;
    bool usandoMax = true;
    int opcion = 0;

    while (opcion != 8) {
        std::cout << "\n=== Heap activo: " << (usandoMax ? "MaxHeap" : "MinHeap") << " ===\n"
                  << "1. Insertar un valor\n"
                  << "2. Eliminar el tope\n"
                  << "3. Consultar el tope\n"
                  << "4. Verificar si esta vacio\n"
                  << "5. Obtener el tamano\n"
                  << "6. Heap Sort (ascendente y descendente)\n"
                  << "7. Cambiar de heap (MaxHeap / MinHeap)\n"
                  << "8. Salir\n"
                  << "Opcion: ";
        if (!(std::cin >> opcion)) break;
        std::cin.ignore(10000, '\n');

        bool vacio = usandoMax ? maxHeap.empty() : minHeap.empty();

        if (opcion == 1) {
            int valor;
            std::cout << "Valor: ";
            if (!(std::cin >> valor)) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Entrada invalida\n";
                continue;
            }
            std::cin.ignore(10000, '\n');
            if (usandoMax) maxHeap.push(valor);
            else minHeap.push(valor);
            std::cout << "Se inserto " << valor << "\n";
        } else if (opcion == 2) {
            if (vacio) {
                std::cout << "El heap esta vacio\n";
            } else {
                int valor = usandoMax ? maxHeap.pop() : minHeap.pop();
                std::cout << "Se elimino el tope: " << valor << "\n";
            }
        } else if (opcion == 3) {
            if (vacio) {
                std::cout << "El heap esta vacio\n";
            } else {
                std::cout << "Tope: " << (usandoMax ? maxHeap.top() : minHeap.top()) << "\n";
            }
        } else if (opcion == 4) {
            std::cout << (vacio ? "El heap esta vacio\n" : "El heap tiene datos\n");
        } else if (opcion == 5) {
            std::cout << "Tamano: " << (usandoMax ? maxHeap.size() : minHeap.size()) << "\n";
        } else if (opcion == 6) {
            int n;
            std::cout << "Cuantos numeros quieres ordenar? ";
            if (!(std::cin >> n) || n < 0) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Entrada invalida\n";
                continue;
            }

            std::vector<int> lista;
            std::cout << "Escribe los " << n << " numeros separados por espacios: ";
            for (int i = 0; i < n; i++) {
                int valor;
                if (!(std::cin >> valor)) {
                    std::cin.clear();
                    break;
                }
                lista.push_back(valor);
            }
            std::cin.ignore(10000, '\n');

            std::cout << "Original:    ";
            imprimirLista(lista);
            std::cout << "Ascendente:  ";
            imprimirLista(heapSortAscendente(lista));
            std::cout << "Descendente: ";
            imprimirLista(heapSortDescendente(lista));
        } else if (opcion == 7) {
            usandoMax = !usandoMax;
        } else if (opcion != 8) {
            std::cout << "Opcion invalida\n";
        }
    }

    return 0;
}
