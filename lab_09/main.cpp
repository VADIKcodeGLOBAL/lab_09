#include "Header.h"

void run_logic(Node *Singly_Linked_List) {
    std::cout << "List before reverse: " << std::endl;
    printList(Singly_Linked_List);

    reverse_between_min_max(Singly_Linked_List);

    std::cout << "\nList after reverse between min max: " << std::endl;
    printList(Singly_Linked_List);
}

int main() {
    Node *Singly_Linked_List = nullptr;

    /*int n, value;
    std::cout << "How many elements do you want to enter? ";
    std::cin >> n;

    for (int i = 0; i < n; ++i) {
        std::cout << "Enter value " << i + 1 << ": ";
        std::cin >> value;
        push(Singly_Linked_List, value);
    }
    */

    for (int v : {4, 1, 2, 3, 7, 5, 8, 9, 6}) push(Singly_Linked_List, v);

    run_logic(Singly_Linked_List);

    analysis(Singly_Linked_List);

    clearList(Singly_Linked_List);

    return 0;
}