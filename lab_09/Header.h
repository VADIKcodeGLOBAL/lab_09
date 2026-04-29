#ifndef HEADER_H
#define HEADER_H
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>


struct Node {
    int data;
    Node *next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

void push(Node *&head, int val);
void printList(Node *head);
void clearList(Node *&head);
void reverse_between_min_max(Node *head);

void analysis(Node *head);
void list_print_addresses(Node *&head);
void print_addresses(Node *head);


#endif