// Function to analyze the linked list and defoult list
//======================================================================================

#include"Header.h"

void list_print_addresses(Node *&head) {

    Node *current = head;
    std::vector<int> defolt_list;

    while (current != nullptr) {
        defolt_list.push_back(current->data);
        current = current->next;
    }
    std::cout << "\n--- VECTOR ANALYSIS (Memory) ---" << std::endl;
    std::cout << "Addresses increment strictly by 4 bytes:" << std::endl;

    for (int i = 0; i < defolt_list.size(); ++i) {
        std::cout << "Index [" << i << "] Address: " << &defolt_list[i] << "  Value: " << defolt_list[i] << std::endl;
    }
}

void print_addresses(Node *head) {

    Node *current = head;

    if (current == nullptr) {
        std::cout << "list is empty" << std::endl;
        return;
    }
    std::cout << "\n--- SINGLY LINKED LIST ANALYSIS (Memory) ---" << std::endl;
    std::cout << "Addresses increment strictly by 4 bytes:" << std::endl;

    int i = 1;
    while (current != nullptr) {
        std::cout << "Index [" << i << "] Address: " << current << "  Value: " << current->data << std::endl;
        current = current->next;
        i++;
    }
}

void analysis(Node *head) {
    list_print_addresses(head);
    print_addresses(head);
}
