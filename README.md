Manufacturing Quality Desk

A console-based inventory and batch management application written in C++. This project demonstrates array-based implementations of fundamental data structures and classic algorithms.

Features & Data Structures

Stack (LIFO): Manages urgent batches with a fixed capacity. Supports push, pop, peek, and size checks.

Queue (FIFO): Handles incoming batches in arrival order. Supports enqueue, dequeue, front inspection, and size checks.

Singly Linked List: Array-backed linked list utilizing a custom free-list for node recycling. Supports full CRUD operations (insert, delete, update, search) and list traversal.

Binary Search Tree (BST): Array-backed BST with free-list memory management. Supports CRUD operations, step-counted search, and Inorder, Preorder, and Postorder traversals.

Integrated Inspection Flow: Dequeues the next incoming batch, pushes it onto the urgent stack, and records it in both the Linked List and BST.

Sorting & Searching: Extracts records from the Linked List, sorts them by Batch ID using Bubble Sort, and locates target IDs using Binary Search.

Getting Started

Prerequisites

A C++ compiler (g++) 

Compilation & Execution

Compile the program:

g++ "project-1.4.cpp" -o "project-1.4.exe"


Run the executable:

./project-1.4.exe
