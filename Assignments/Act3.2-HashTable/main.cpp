#include <iostream>
#include <string>

// Funciones hash propias. Se sobrecargan para cada tipo de llave soportado.
// Regresan un numero sin signo; la tabla lo reduce con % capacidad.
unsigned long hashKey(int key) {
    // Se convierte a unsigned para que las llaves negativas no den un indice negativo
    return static_cast<unsigned long>(key);
}

unsigned long hashKey(const std::string& key) {
    // Hash polinomial: h = h * 31 + c para cada caracter
    unsigned long hash = 0;
    for (char c : key) hash = hash * 31 + static_cast<unsigned char>(c);
    return hash;
}

template <typename K, typename V>
class Node {
    public:
        Node(K key, V value, Node<K, V>* next) {
            m_key = key;
            m_value = value;
            m_next = next;
        }

        K m_key;
        V m_value;
        Node<K, V>* m_next;
};

// Tabla hash con encadenamiento: cada casilla guarda una lista ligada
// con todos los pares cuya llave cae en ese indice.
template <typename K, typename V>
class HashTable {
    public:
        HashTable(int capacity = 7) {
            m_capacity = capacity < 1 ? 1 : capacity;
            m_size = 0;
            m_table = createTable(m_capacity);
        }

        ~HashTable() {
            clear();
            delete[] m_table;
        }

        // Si la llave ya existe, solo se actualiza su valor
        void insert(K key, V value) {
            Node<K, V>* existing = findNode(key);
            if (existing != nullptr) {
                existing->m_value = value;
                return;
            }
            int index = indexOf(key, m_capacity);
            m_table[index] = new Node<K, V>(key, value, m_table[index]);
            m_size++;
            if (loadFactor() > MAX_LOAD_FACTOR) rehash(m_capacity * 2 + 1);
        }

        // Regresa true si se elimino, false si la llave no existia
        bool remove(K key) {
            int index = indexOf(key, m_capacity);
            Node<K, V>* current = m_table[index];
            Node<K, V>* previous = nullptr;
            while (current != nullptr) {
                if (current->m_key == key) {
                    if (previous == nullptr) m_table[index] = current->m_next;
                    else previous->m_next = current->m_next;
                    delete current;
                    m_size--;
                    return true;
                }
                previous = current;
                current = current->m_next;
            }
            return false;
        }

        bool contains(K key) {
            return findNode(key) != nullptr;
        }

        // Regresa true y deja el valor en "value" si la llave existe
        bool find(K key, V& value) {
            Node<K, V>* node = findNode(key);
            if (node == nullptr) return false;
            value = node->m_value;
            return true;
        }

        int size() {
            return m_size;
        }

        int capacity() {
            return m_capacity;
        }

        bool empty() {
            return m_size == 0;
        }

        double loadFactor() {
            return static_cast<double>(m_size) / m_capacity;
        }

        // Numero de llaves que comparten casilla con al menos otra llave
        int collisions() {
            int total = 0;
            for (int i = 0; i < m_capacity; i++) {
                int length = chainLength(i);
                if (length > 1) total += length - 1;
            }
            return total;
        }

        void print() {
            for (int i = 0; i < m_capacity; i++) {
                std::cout << "[" << i << "]";
                for (Node<K, V>* node = m_table[i]; node != nullptr; node = node->m_next) {
                    std::cout << " -> (" << node->m_key << ", " << node->m_value << ")";
                }
                std::cout << "\n";
            }
        }

        void clear() {
            for (int i = 0; i < m_capacity; i++) {
                Node<K, V>* current = m_table[i];
                while (current != nullptr) {
                    Node<K, V>* next = current->m_next;
                    delete current;
                    current = next;
                }
                m_table[i] = nullptr;
            }
            m_size = 0;
        }

    private:
        // Arriba de este factor de carga la tabla crece para mantener las listas cortas
        static constexpr double MAX_LOAD_FACTOR = 0.75;

        Node<K, V>** m_table;
        int m_capacity;
        int m_size;

        Node<K, V>** createTable(int capacity) {
            Node<K, V>** table = new Node<K, V>*[capacity];
            for (int i = 0; i < capacity; i++) table[i] = nullptr;
            return table;
        }

        int indexOf(K key, int capacity) {
            return static_cast<int>(hashKey(key) % capacity);
        }

        Node<K, V>* findNode(K key) {
            Node<K, V>* current = m_table[indexOf(key, m_capacity)];
            while (current != nullptr) {
                if (current->m_key == key) return current;
                current = current->m_next;
            }
            return nullptr;
        }

        int chainLength(int index) {
            int length = 0;
            for (Node<K, V>* node = m_table[index]; node != nullptr; node = node->m_next) length++;
            return length;
        }

        // Mueve los nodos existentes a una tabla mas grande, sin copiarlos
        void rehash(int newCapacity) {
            Node<K, V>** newTable = createTable(newCapacity);
            for (int i = 0; i < m_capacity; i++) {
                Node<K, V>* current = m_table[i];
                while (current != nullptr) {
                    Node<K, V>* next = current->m_next;
                    int index = indexOf(current->m_key, newCapacity);
                    current->m_next = newTable[index];
                    newTable[index] = current;
                    current = next;
                }
            }
            delete[] m_table;
            m_table = newTable;
            m_capacity = newCapacity;
        }
};

template <typename T>
T read(const std::string& message) {
    T value;
    std::cout << message;
    std::cin >> value;
    return value;
}

template <typename K>
void run() {
    HashTable<K, std::string> table;
    int option = 0;

    while (option != 7) {
        std::cout << "\n1. Insertar o actualizar (llave, valor)\n"
                  << "2. Eliminar llave\n"
                  << "3. Buscar llave\n"
                  << "4. Mostrar tabla\n"
                  << "5. Mostrar estadisticas\n"
                  << "6. Vaciar tabla\n"
                  << "7. Salir\n";
        option = read<int>("Opcion: ");

        if (option == 1) {
            K key = read<K>("Llave: ");
            std::string value = read<std::string>("Valor: ");
            table.insert(key, value);
        } else if (option == 2) {
            std::cout << (table.remove(read<K>("Llave: ")) ? "Eliminado\n" : "La llave no existe\n");
        } else if (option == 3) {
            std::string value;
            if (table.find(read<K>("Llave: "), value)) std::cout << "Valor: " << value << "\n";
            else std::cout << "No encontrado\n";
        } else if (option == 4) {
            table.print();
        } else if (option == 5) {
            std::cout << "Elementos:       " << table.size() << "\n"
                      << "Capacidad:       " << table.capacity() << "\n"
                      << "Factor de carga: " << table.loadFactor() << "\n"
                      << "Colisiones:      " << table.collisions() << "\n";
        } else if (option == 6) {
            table.clear();
        }
    }
}

int main() {
    int type = read<int>("Tipo de llave: 1) int  2) string: ");
    if (type == 1) run<int>();
    else run<std::string>();
    return 0;
}
