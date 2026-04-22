/*
 * Singly Linked List — Integer Container
 *
 * Features:
 *   - push_back  : add element to the end
 *   - remove_first: remove first occurrence of a value
 *   - print_list : print all elements
 *   - destroy_list: free all memory
 *
 * Individual task:
 *   reverse_between_min_max — reverse the elements located
 *   strictly between the minimum and maximum elements of the list.
 */

#include <iostream>
#include <stdexcept>
#include <vector>

 // ─────────────────────────────────────────────
 // Node structure
 // ─────────────────────────────────────────────
struct Node {
    int   data;
    Node* next;

    explicit Node(int value) : data(value), next(nullptr) {}
};

// ─────────────────────────────────────────────
// Add element to the END of the list
// ─────────────────────────────────────────────
void push_back(Node*& head, int value) {
    Node* new_node = new Node(value);

    if (head == nullptr) {
        head = new_node;
        return;
    }
    Node* cur = head;
    while (cur->next != nullptr)
        cur = cur->next;
    cur->next = new_node;
}

// ─────────────────────────────────────────────
// Remove the FIRST occurrence of value
// Returns true on success, false if not found
// ─────────────────────────────────────────────
bool remove_first(Node*& head, int value) {
    if (head == nullptr) return false;

    Node* cur = head;
    Node* prev = nullptr;

    while (cur != nullptr && cur->data != value) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;   // not found

    if (prev == nullptr)                // removing head
        head = cur->next;
    else
        prev->next = cur->next;

    delete cur;
    return true;
}

// ─────────────────────────────────────────────
// Print the entire list
// ─────────────────────────────────────────────
void print_list(const Node* head) {
    if (head == nullptr) {
        std::cout << "[ empty ]\n";
        return;
    }
    std::cout << "[ ";
    const Node* cur = head;
    while (cur != nullptr) {
        std::cout << cur->data;
        if (cur->next != nullptr) std::cout << " -> ";
        cur = cur->next;
    }
    std::cout << " ]\n";
}

// ─────────────────────────────────────────────
// Destroy the entire list and set head to nullptr
// ─────────────────────────────────────────────
void destroy_list(Node*& head) {
    Node* cur = head;
    while (cur != nullptr) {
        Node* tmp = cur->next;
        delete cur;
        cur = tmp;
    }
    head = nullptr;
}

// ─────────────────────────────────────────────
// Helper: find pointers to nodes with min and max values
// ─────────────────────────────────────────────
static void find_min_max(Node* head, Node*& min_node, Node*& max_node) {
    if (head == nullptr)
        throw std::invalid_argument("List is empty");

    min_node = head;
    max_node = head;

    for (Node* cur = head->next; cur != nullptr; cur = cur->next) {
        if (cur->data < min_node->data) min_node = cur;
        if (cur->data > max_node->data) max_node = cur;
    }
}

// ─────────────────────────────────────────────
// Individual task:
// Reverse the elements strictly BETWEEN the
// minimum and maximum nodes (the min/max nodes
// themselves stay in place; only the values of
// the inner nodes are swapped).
//
// Algorithm:
//   1. Find min_node and max_node.
//   2. Walk the list to determine which comes
//      first (left) and which comes second (right).
//   3. Collect raw pointers to all nodes between
//      left and right (exclusive) into a vector.
//   4. Reverse those nodes' data values in-place.
// ─────────────────────────────────────────────
void reverse_between_min_max(Node* head) {
    if (head == nullptr || head->next == nullptr) return;

    Node* min_node = nullptr;
    Node* max_node = nullptr;
    find_min_max(head, min_node, max_node);

    if (min_node == max_node) return;   // all values are equal

    // ── identify which extreme appears first in the list ──
    Node* left = nullptr;
    Node* right = nullptr;

    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur == min_node || cur == max_node) {
            if (left == nullptr) left = cur;
            else { right = cur; break; }
        }
    }

    // ── collect nodes strictly between left and right ──
    std::vector<Node*> between;
    for (Node* cur = left->next; cur != right; cur = cur->next)
        between.push_back(cur);

    if (between.size() < 2) return;   // nothing to reverse

    // ── reverse by swapping data values ──
    std::size_t lo = 0, hi = between.size() - 1;
    while (lo < hi) {
        std::swap(between[lo]->data, between[hi]->data);
        ++lo; --hi;
    }
}

// ─────────────────────────────────────────────
// Demo function
// ─────────────────────────────────────────────
static void run_demo() {
    // ── Example 1 ──────────────────────────────
    std::cout << "========================================\n";
    std::cout << "  Singly Linked List C++ Demo\n";
    std::cout << "========================================\n\n";

    Node* list = nullptr;
    int values[] = { 4, 7, 2, 9, 1, 5, 8, 3, 6 };

    std::cout << "Pushing: ";
    for (int v : values) {
        std::cout << v << " ";
        push_back(list, v);
    }
    std::cout << "\nList after push_back :  ";
    print_list(list);

    // ── remove ──
    int to_remove = 9;
    std::cout << "\nRemoving value " << to_remove << " ...\n";
    if (remove_first(list, to_remove))
        std::cout << "Value " << to_remove << " removed successfully.\n";
    else
        std::cout << "Value " << to_remove << " not found.\n";
    std::cout << "List after removal   :  ";
    print_list(list);

    // restore for the main task
    push_back(list, to_remove);
    std::cout << "Re-added " << to_remove << " (restore): ";
    print_list(list);

    // ── show min / max ──
    Node* mn = nullptr;
    Node* mx = nullptr;
    find_min_max(list, mn, mx);
    std::cout << "\nMin = " << mn->data << "   Max = " << mx->data << "\n";
    std::cout << "Reversing elements between min and max ...\n\n";

    std::cout << "List BEFORE reverse  :  ";
    print_list(list);

    reverse_between_min_max(list);

    std::cout << "List AFTER  reverse  :  ";
    print_list(list);

    destroy_list(list);

    // ── Example 2 ──────────────────────────────
    std::cout << "\n----------------------------------------\n";
    std::cout << "  Example 2\n";
    std::cout << "----------------------------------------\n";

    Node* list2 = nullptr;
    int vals2[] = { 10, 3, 7, 1, 8, 4, 15, 6, 2 };

    std::cout << "Pushing: ";
    for (int v : vals2) {
        std::cout << v << " ";
        push_back(list2, v);
    }
    std::cout << "\n";

    find_min_max(list2, mn, mx);
    std::cout << "Min = " << mn->data << "   Max = " << mx->data << "\n";

    std::cout << "List BEFORE reverse  :  ";
    print_list(list2);

    reverse_between_min_max(list2);

    std::cout << "List AFTER  reverse  :  ";
    print_list(list2);

    destroy_list(list2);

    // ── Example 3: min before max ──────────────
    std::cout << "\n----------------------------------------\n";
    std::cout << "  Example 3  (min comes before max)\n";
    std::cout << "----------------------------------------\n";

    Node* list3 = nullptr;
    int vals3[] = { 5, 1, 9, 2, 8, 3, 7, 4, 6 };   // min=1 at idx1, max=9 at idx2

    std::cout << "Pushing: ";
    for (int v : vals3) {
        std::cout << v << " ";
        push_back(list3, v);
    }
    std::cout << "\n";

    find_min_max(list3, mn, mx);
    std::cout << "Min = " << mn->data << "   Max = " << mx->data << "\n";

    std::cout << "List BEFORE reverse  :  ";
    print_list(list3);

    reverse_between_min_max(list3);

    std::cout << "List AFTER  reverse  :  ";
    print_list(list3);

    destroy_list(list3);

    std::cout << "\nAll lists destroyed. Memory freed.\n";
}

// ─────────────────────────────────────────────
// main — only calls user functions
// ─────────────────────────────────────────────
int main() {
    run_demo();
    return 0;
}