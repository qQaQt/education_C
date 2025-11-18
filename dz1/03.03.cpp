#include <iostream>
#include <algorithm>
#include <vector>
#include <cmath>
#include <numbers>



class List {

    
public:
    List() : start(nullptr), finish(nullptr) {}
    
//    List(Node* start_, Node* finish_) : start(start_), finish(finish_) {}
    
bool empty() const {
    return start == nullptr;
}
    void show() const {
        Node* current = start;
        while (current != nullptr) {
            std::cout << current->value << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    void push_back(int new_el) {
        Node* newNode = new Node(new_el);
        if (empty()) {
            start = finish = newNode;
        } else {
            finish->next = newNode;
            finish = newNode;
        }
    }
    
    void push_front(int new_el) {
        Node* newNode = new Node(new_el);
        if (empty()) {
            start = finish = newNode;
        } else {
            newNode->next = start;
            start = newNode;
        }
    }
    
    void pop_front() {
        if (empty()) return;
        
        Node* temp = start;
        start = start->next;
        delete temp;
        
        if (start == nullptr) {
            finish = nullptr;
        }
    }

    void pop_back() {
        if (empty()) return;
        
        if (start == finish) {
            delete start;
            start = finish = nullptr;
            return;
        }
        
        Node* current = start;
        while (current->next != finish) {
            current = current->next;
        }
        
        delete finish;
        finish = current;
        finish->next = nullptr;
    }

    int get_median_value() {
        if (!empty()) {
            Node* slow = start;
            Node* fast = start;
            
            while (fast != nullptr && fast->next != nullptr) {
                slow = slow->next;
                fast = fast->next->next;
            }
            return slow->value;
        } else {
            return -1;
        }
    }

~List() {
    while (!empty()) {
        pop_front();
    }
}


private:

struct Node {
    int value;
    Node* next;
    Node(int val) : value(val), next(nullptr) {}
};
Node* finish;
Node* start;


};

int main() {
{
List list;

list.push_back(1);
list.push_back(2);
list.push_back(3);
list.push_back(4);
list.push_back(5);
list.push_back(5);

list.push_front(10);

list.empty();
list.show();
list.pop_back();
list.pop_front();
list.show();
std::cout << "Median value: " << list.get_median_value() << std::endl;


std::cout << "List contents: ";
list.show();
    std::cout << "Median value: " << list.get_median_value() << std::endl;
    
}
    
    return 0;
}