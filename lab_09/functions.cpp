#include"Header.h"


void push(Node *&head, int val) {
    Node *newNode = new Node(val);

    if (head == nullptr) {
        head = newNode;
    }
    else {
        Node *current = head;

        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void printList(Node *head) {
    Node *current = head;
    while (current != nullptr) {
        std::cout << current->data;
        if (current->next != nullptr) {
            std::cout << " -> ";
        }
        current = current->next;
    }
    std::cout << std::endl;
}

void clearList(Node *&head) {
    Node *current = head;
    while (current != nullptr) {
        Node *temp = current->next;
        delete current;
        current = temp;
    }
    head = nullptr;
}

void reverse_between_min_max(Node *head) {
    if (head == nullptr || head->next == nullptr) {
        return;
    }

    Node *minNode = head;
    Node *maxNode = head;
    Node *current = head;

    while (current != nullptr) {
        if (current->data < minNode->data) {
            minNode = current;
        }
        if (current->data > maxNode->data) {
            maxNode = current;
        }
        current = current->next;
    }

    if (minNode == maxNode) {
        return;
    }

    Node *left = nullptr;
    Node *right = nullptr;
    current = head;

    while (current != nullptr) {
        if (current == minNode || current == maxNode) {
            if (left == nullptr) {
                left = current;
            }
            else {
                right = current;
                break;
            }
        }
        current = current->next;
    }

    std::vector<Node *> nodesBetween;
    current = left->next;
    while (current != right) {
        nodesBetween.push_back(current);
        current = current->next;
    }

    if (nodesBetween.size() > 1) {
        int start = 0;
        int end = nodesBetween.size() - 1;
        while (start < end) {
            std::swap(nodesBetween[start]->data, nodesBetween[end]->data);
            start = start + 1;
            end = end - 1;
        }
    }
}



