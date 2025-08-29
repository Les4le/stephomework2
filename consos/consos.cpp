// consos.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <list>
#include <string>
using namespace std;

struct Node {
    string carNumber;          
    list<string> violations;   
    Node* left;
    Node* right;

    Node(const string& number, const string& violation)
        : carNumber(number), left(nullptr), right(nullptr) {
        violations.push_back(violation);
    }
};

class TrafficDB {
private:
    Node* root;

    Node* insert(Node* node, const string& number, const string& violation) {
        if (!node) {
            return new Node(number, violation);
        }
        if (number == node->carNumber) {
            node->violations.push_back(violation);
        }
        else if (number < node->carNumber) {
            node->left = insert(node->left, number, violation);
        }
        else {
            node->right = insert(node->right, number, violation);
        }
        return node;
    }

    void printAll(Node* node) const {
        if (!node) return;
        printAll(node->left);
        cout << "Машина " << node->carNumber << ":\n";
        for (const auto& v : node->violations) {
            cout << "  - " << v << endl;
        }
        printAll(node->right);
    }

    Node* search(Node* node, const string& number) const {
        if (!node) return nullptr;
        if (number == node->carNumber) return node;
        if (number < node->carNumber) return search(node->left, number);
        return search(node->right, number);
    }

    void printRange(Node* node, const string& low, const string& high) const {
        if (!node) return;
        if (low < node->carNumber) printRange(node->left, low, high);
        if (low <= node->carNumber && node->carNumber <= high) {
            cout << "Машина " << node->carNumber << ":\n";
            for (const auto& v : node->violations) {
                cout << "  - " << v << endl;
            }
        }
        if (high > node->carNumber) printRange(node->right, low, high);
    }

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    TrafficDB() : root(nullptr) {}
    ~TrafficDB() { clear(root); }

    void addTicket(const string& number, const string& violation) {
        root = insert(root, number, violation);
    }

    void printAll() const {
        cout << "=== Повна база даних ===\n";
        printAll(root);
    }

    void printByNumber(const string& number) const {
        Node* res = search(root, number);
        if (!res) {
            cout << "Машина " << number << " не знайдена.\n";
            return;
        }
        cout << "Дані по машині " << number << ":\n";
        for (const auto& v : res->violations) {
            cout << "  - " << v << endl;
        }
    }

    void printByRange(const string& low, const string& high) const {
        cout << "=== Дані по діапазону " << low << " - " << high << " ===\n";
        printRange(root, low, high);
    }
};

int main() {
    TrafficDB db;

    db.addTicket("AA1234BB", "Перевищення швидкості");
    db.addTicket("AA1234BB", "Паркування у недозволеному місці");
    db.addTicket("BC5678CC", "Проїзд на червоне світло");
    db.addTicket("AK9999AK", "Несправність фар");

    db.printAll();

    cout << "\n--- Запит по номеру ---\n";
    db.printByNumber("AA1234BB");

    cout << "\n--- Запит по діапазону ---\n";
    db.printByRange("AA0000AA", "BB9999ZZ");

    return 0;
}