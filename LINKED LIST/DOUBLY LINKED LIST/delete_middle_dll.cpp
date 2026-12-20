#include <iostream>
#include <vector>

struct Node {
    int val;
    Node* prev;
    Node* next;

    explicit Node(int v) : val(v), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList {
public:
    Node* head = nullptr;

    ~DoublyLinkedList() {
        Node* curr = head;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
    }

    void append(int val) {
        Node* newNode = new Node(val);
        if (head == nullptr) {
            head = newNode;
            return;
        }

        Node* curr = head;
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        curr->next = newNode;
        newNode->prev = curr;
    }

    Node* deleteMiddle() {
        // Empty list or single node -> list becomes empty
        if (head == nullptr || head->next == nullptr) {
            delete head;
            head = nullptr;
            return head;
        }

        Node* slow = head;
        Node* fast = head;

        // For even lengths, slow lands on the second middle node (index n / 2)
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        if (slow->prev != nullptr) {
            slow->prev->next = slow->next;
        } else {
            head = slow->next;
        }

        if (slow->next != nullptr) {
            slow->next->prev = slow->prev;
        }

        delete slow;
        return head;
    }

    std::vector<int> toVectorForward() const {
        std::vector<int> result;
        Node* curr = head;
        while (curr != nullptr) {
            result.push_back(curr->val);
            curr = curr->next;
        }
        return result;
    }

    std::vector<int> toVectorBackward() const {
        std::vector<int> result;
        Node* curr = head;
        if (curr == nullptr) {
            return result;
        }
        while (curr->next != nullptr) {
            curr = curr->next;
        }
        while (curr != nullptr) {
            result.push_back(curr->val);
            curr = curr->prev;
        }
        return result;
    }
};

void printVector(const std::vector<int>& v) {
    std::cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << v[i];
    }
    std::cout << "]";
}

int main() {
    std::vector<std::vector<int>> testCases = {
        {},
        {10},
        {1, 2},
        {1, 2, 3},
        {1, 2, 3, 4},
        {10, 20, 30, 40, 50, 60},
    };

    for (const auto& values : testCases) {
        DoublyLinkedList dll;
        for (int v : values) {
            dll.append(v);
        }

        dll.deleteMiddle();

        std::cout << "Input: ";
        printVector(values);
        std::cout << " -> Forward: ";
        printVector(dll.toVectorForward());
        std::cout << ", Backward: ";
        printVector(dll.toVectorBackward());
        std::cout << "\n";
    }

    return 0;
}