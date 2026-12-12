#include <iostream>
using namespace std;

const int stackmax = 2;
int stacktop = -1;

int idsstack[stackmax];
string productstack[stackmax];

bool stackisempty() {
    if (stacktop < 0) {
        return true;
    }
    else return false;
}

bool stackisfull() {
    if (stacktop == stackmax - 1) {
        return true;
    }
    else return false;
}

void stacksize() {
    if (stackisempty()) {
        cout << "stack is empty" << endl;
    }
    else {
        cout << "stack has " << stacktop + 1 << " items" << endl;
    }
}

void addbatch(int id, string product) {
    if (id < 0) {
        cout << "ID cant be negative" << endl;
    }
    else if (stackisfull()) {
        cout << "stack is full" << endl;
    }
    else {
        stacktop++;
        idsstack[stacktop] = id;
        productstack[stacktop] = product;
        cout << "batch id: " << id << " product: " << product << " has been added" << endl;
    }
}

void popbatch() {
    if (stackisempty()) {
        cout << "stack is empty" << endl;
    }
    else {
        cout << "batch id: " << idsstack[stacktop] << " product: " << productstack[stacktop] << " has been removed" << endl;
        stacktop--;
    }
}

void peekbatch() {
    if (stackisempty()) {
        cout << "stack is empty" << endl;
    }
    else {
        cout << "batch id: " << idsstack[stacktop] << " product: " << productstack[stacktop] << endl;
    }
}

const int queuemax = 10;
int front = -1;
int rear = -1;

int idqueue[queuemax];
string itemqueue[queuemax];

bool queueisempty() {
    if (front == -1 || front > rear) {
        return true;
    }
    else return false;
}

bool queueisfull() {
    if (rear == queuemax - 1) {
        return true;
    }
    else return false;
}

void queuesize() {
    if (queueisempty()) {
        cout << 0 << endl;
    }
    else cout << rear - front + 1 << endl;
}

void queuefront() {
    if (queueisempty()) {
        cout << "queue is empty" << endl;
    }
    else cout << "item id: " << idqueue[front] << " item: " << itemqueue[front] << endl;
}

void enqueue(int id, string item) {
    if (queueisfull()) {
        cout << "queue is full" << endl;
        return;
    }
    if (front == -1) {
        front = 0;
    }
    rear++;
    idqueue[rear] = id;
    itemqueue[rear] = item;
    cout << "item id: " << idqueue[rear] << " item: " << itemqueue[rear] << " has been queued" << endl;
}

void dequeue() {
    if (queueisempty()) {
        cout << "queue is empty" << endl;
    }
    else {
        cout << "item id: " << idqueue[front] << " item: " << itemqueue[front] << " has been dequeued" << endl;
        front++;
    }
}

const int listmax = 10;
int listhead = -1;
int listtail = -1;
int listfree = -1;
int listused = 0;
int listitems = 0;
int idslist[listmax];
string productslist[listmax];
int nextlist[listmax];
int nextfreelist[listmax];

bool listisempty() {
    return listhead == -1;
}

bool listisfull() {
    return listused == listmax && listfree == -1;
}

void listsize() {
    if (listisempty()) cout << "linked list is empty" << endl;
    else cout << "linked list has " << listitems << " batches" << endl;
}

int newlistnode() {
    int index;
    if (listfree != -1) {
        index = listfree;
        listfree = nextfreelist[index];
    }
    else {
        index = listused;
        listused++;
    }
    return index;
}

void freelistnode(int index) {
    nextfreelist[index] = listfree;
    listfree = index;
}

int findbatch(int id) {
    int current = listhead;
    while (current != -1) {
        if (idslist[current] == id) return current;
        current = nextlist[current];
    }
    return -1;
}

void insertbatch(int id, string product) {
    if (id < 0) {
        cout << "ID cant be negative" << endl;
        return;
    }
    if (product == "") {
        cout << "product name cant be empty" << endl;
        return;
    }
    if (listisfull()) {
        cout << "linked list is full" << endl;
        return;
    }
    if (findbatch(id) != -1) {
        cout << "batch id: " << id << " already exists in the linked list" << endl;
        return;
    }
    int index = newlistnode();
    idslist[index] = id;
    productslist[index] = product;
    nextlist[index] = -1;
    if (listisempty()) {
        listhead = index;
        listtail = index;
    }
    else {
        nextlist[listtail] = index;
        listtail = index;
    }
    listitems++;
    cout << "batch id: " << id << " product: " << product << " has been added to the linked list" << endl;
}

void deletebatch(int id) {
    if (listisempty()) {
        cout << "linked list is empty" << endl;
        return;
    }
    int current = listhead;
    int previous = -1;
    while (current != -1 && idslist[current] != id) {
        previous = current;
        current = nextlist[current];
    }
    if (current == -1) {
        cout << "batch id: " << id << " was not found in the linked list" << endl;
        return;
    }
    if (previous == -1) listhead = nextlist[current];
    else nextlist[previous] = nextlist[current];
    if (listtail == current) listtail = previous;
    cout << "batch id: " << idslist[current] << " product: " << productslist[current] << " has been removed from the linked list" << endl;
    freelistnode(current);
    listitems--;
}

void updatebatch(int id, string newproduct) {
    if (listisempty()) {
        cout << "linked list is empty" << endl;
        return;
    }
    if (newproduct == "") {
        cout << "product name cant be empty" << endl;
        return;
    }
    int index = findbatch(id);
    if (index == -1) {
        cout << "batch id: " << id << " was not found in the linked list" << endl;
        return;
    }
    productslist[index] = newproduct;
    cout << "batch id: " << id << " updated to product: " << newproduct << " in the linked list" << endl;
}

void searchbatch(int id) {
    if (listisempty()) {
        cout << "linked list is empty" << endl;
        return;
    }
    int current = listhead;
    int position = 1;
    while (current != -1 && idslist[current] != id) {
        current = nextlist[current];
        position++;
    }
    if (current == -1) cout << "batch id: " << id << " was not found in the linked list" << endl;
    else cout << "batch id: " << idslist[current] << " product: " << productslist[current] << " was found in position " << position << endl;
}

void displaylist() {
    if (listisempty()) {
        cout << "linked list is empty" << endl;
        return;
    }
    int current = listhead;
    cout << "linked list batches:" << endl;
    while (current != -1) {
        cout << "  node " << current << " -> batch id: " << idslist[current] << " product: " << productslist[current] << endl;
        current = nextlist[current];
    }
    cout << "total batches: " << listitems << endl;
}

const int treemax = 10;
int treeroot = -1;
int treefree = -1;
int treeused = 0;
int treeitems = 0;
int idstree[treemax];
string productstree[treemax];
int lefttree[treemax];
int righttree[treemax];
int nextfreetree[treemax];

bool treeisempty() {
    return treeroot == -1;
}

bool treeisfull() {
    return treeused == treemax && treefree == -1;
}

void treesize() {
    if (treeisempty()) cout << "binary search tree is empty" << endl;
    else cout << "binary search tree has " << treeitems << " batches" << endl;
}

int newtreenode() {
    int index;
    if (treefree != -1) {
        index = treefree;
        treefree = nextfreetree[index];
    }
    else {
        index = treeused;
        treeused++;
    }
    return index;
}

void freetreenode(int index) {
    nextfreetree[index] = treefree;
    treefree = index;
}

int findtree(int id) {
    int current = treeroot;
    while (current != -1) {
        if (idstree[current] == id) return current;
        else if (id < idstree[current]) {
            current = lefttree[current];
        }
        else current = righttree[current];
    }
    return -1;
}

void inserttree(int id, string product) {
    if (id < 0) {
        cout << "ID cant be negative" << endl;
        return;
    }
    if (product == "") {
        cout << "product name cant be empty" << endl;
        return;
    }
    if (treeisfull()) {
        cout << "binary search tree is full" << endl;
        return;
    }
    if (findtree(id) != -1) {
        cout << "batch id: " << id << " already exists in the tree, duplicates are not allowed" << endl;
        return;
    }
    int index = newtreenode();
    idstree[index] = id;
    productstree[index] = product;
    lefttree[index] = -1;
    righttree[index] = -1;
    if (treeisempty()) treeroot = index;
    else {
        int current = treeroot;
        while (true) {
            if (id < idstree[current]) {
                if (lefttree[current] == -1) {
                    lefttree[current] = index;
                    break;
                }
                else current = lefttree[current];
            }
            else {
                if (righttree[current] == -1) {
                    righttree[current] = index;
                    break;
                }
                else current = righttree[current];
            }
        }
    }
    treeitems++;
    cout << "batch id: " << id << " product: " << product << " has been added to the tree" << endl;
}

void updatetree(int id, string newproduct) {
    if (treeisempty()) {
        cout << "binary search tree is empty" << endl;
        return;
    }
    if (newproduct == "") {
        cout << "product name cant be empty" << endl;
        return;
    }
    int index = findtree(id);
    if (index == -1) {
        cout << "batch id: " << id << " was not found in the tree" << endl;
        return;
    }
    productstree[index] = newproduct;
    cout << "batch id: " << id << " updated to product: " << newproduct << " in the tree" << endl;
}

void deletetree(int id) {
    if (treeisempty()) {
        cout << "binary search tree is empty" << endl;
        return;
    }
    int current = treeroot;
    int previous = -1;
    while (current != -1 && idstree[current] != id) {
        previous = current;
        if (id < idstree[current]) current = lefttree[current];
        else current = righttree[current];
    }
    if (current == -1) {
        cout << "batch id: " << id << " was not found in the tree" << endl;
        return;
    }
    if (lefttree[current] == -1 || righttree[current] == -1) {
        int child;
        if (lefttree[current] != -1) child = lefttree[current];
        else child = righttree[current];
        if (previous == -1) treeroot = child;
        else if (lefttree[previous] == current) {
            lefttree[previous] = child;
        }
        else righttree[previous] = child;
        cout << "batch id: " << idstree[current] << " product: " << productstree[current] << " has been deleted from the tree" << endl;
        freetreenode(current);
        treeitems--;
        return;
    }
    int parentofnext = current;
    int nextnode = righttree[current];
    while (lefttree[nextnode] != -1) {
        parentofnext = nextnode;
        nextnode = lefttree[nextnode];
    }
    string deletedproduct = productstree[current];
    idstree[current] = idstree[nextnode];
    productstree[current] = productstree[nextnode];
    if (parentofnext == current) righttree[current] = righttree[nextnode];
    else lefttree[parentofnext] = righttree[nextnode];
    cout << "batch id: " << id << " product: " << deletedproduct << " has been deleted from the tree" << endl;
    freetreenode(nextnode);
    treeitems--;
}

void searchtree(int id) {
    if (treeisempty()) {
        cout << "binary search tree is empty" << endl;
        return;
    }
    int current = treeroot;
    int steps = 1;
    while (current != -1 && idstree[current] != id) {
        if (id < idstree[current]) current = lefttree[current];
        else current = righttree[current];
        steps++;
    }
    if (current == -1) cout << "batch id: " << id << " was not found in the tree" << endl;
    else cout << "batch id: " << idstree[current] << " product: " << productstree[current] << " was found in the tree after " << steps << " steps" << endl;
}

void inorderfrom(int index) {
    if (index == -1) return;
    inorderfrom(lefttree[index]);
    cout << "  batch id: " << idstree[index] << " product: " << productstree[index] << endl;
    inorderfrom(righttree[index]);
}

void preorderfrom(int index) {
    if (index == -1) return;
    cout << "  batch id: " << idstree[index] << " product: " << productstree[index] << endl;
    preorderfrom(lefttree[index]);
    preorderfrom(righttree[index]);
}

void postorderfrom(int index) {
    if (index == -1) return;
    postorderfrom(lefttree[index]);
    postorderfrom(righttree[index]);
    cout << "  batch id: " << idstree[index] << " product: " << productstree[index] << endl;
}

void inordertree() {
    if (treeisempty()) {
        cout << "binary search tree is empty" << endl;
        return;
    }
    cout << "inorder traversal (sorted by batch id):" << endl;
    inorderfrom(treeroot);
}

void preordertree() {
    if (treeisempty()) {
        cout << "binary search tree is empty" << endl;
        return;
    }
    cout << "preorder traversal:" << endl;
    preorderfrom(treeroot);
}

void postordertree() {
    if (treeisempty()) {
        cout << "binary search tree is empty" << endl;
        return;
    }
    cout << "postorder traversal:" << endl;
    postorderfrom(treeroot);
}

void sortandsearch(int targetid) {
    if (listisempty()) {
        cout << "linked list is empty, nothing to sort or search" << endl;
        return;
    }

    int count = 0;
    int tempids[listmax];
    string tempproducts[listmax];

    int current = listhead;
    while (current != -1) {
        tempids[count] = idslist[current];
        tempproducts[count] = productslist[current];
        count++;
        current = nextlist[current];
    }

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (tempids[j] > tempids[j + 1]) {
                int tmpid = tempids[j];
                tempids[j] = tempids[j + 1];
                tempids[j + 1] = tmpid;

                string tmpprod = tempproducts[j];
                tempproducts[j] = tempproducts[j + 1];
                tempproducts[j + 1] = tmpprod;
            }
        }
    }

    cout << "sorted batches (bubble sort by id):" << endl;
    for (int i = 0; i < count; i++) {
        cout << "  batch id: " << tempids[i] << " product: " << tempproducts[i] << endl;
    }

    int low = 0;
    int high = count - 1;
    int found = -1;
    int steps = 0;

    while (low <= high) {
        steps++;
        int mid = (low + high) / 2;
        if (tempids[mid] == targetid) {
            found = mid;
            break;
        }
        else if (tempids[mid] < targetid) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    if (found != -1) {
        cout << "binary search: batch id: " << tempids[found] << " product: " << tempproducts[found] << " found in " << steps << " steps" << endl;
    }
    else {
        cout << "binary search: batch id: " << targetid << " was not found after " << steps << " steps" << endl;
    }
}

void inspectnextbatch() {
    if (queueisempty()) {
        cout << "queue is empty, no batch to inspect" << endl;
        return;
    }

    int batchid = idqueue[front];
    string batchproduct = itemqueue[front];

    cout << "inspecting item id: " << batchid << " item: " << batchproduct << " from queue" << endl;
    front++;
    if (front > rear) {
        front = -1;
        rear = -1;
    }

    if (!stackisfull()) {
        stacktop++;
        idsstack[stacktop] = batchid;
        productstack[stacktop] = batchproduct;
        cout << "batch id: " << batchid << " pushed to urgent stack" << endl;
    }
    else {
        cout << "urgent stack is full, skipped pushing batch id: " << batchid << endl;
    }

    insertbatch(batchid, batchproduct);
    inserttree(batchid, batchproduct);
}

int main() {
    int mainchoice = -1;
    int subchoice = -1;
    int id;
    string product;
    string junk;

    while (mainchoice != 0) {
        cout << "----------------------------" << endl;
        cout << "        PROJECT MENU        " << endl;
        cout << "----------------------------" << endl;
        cout << "1. Stack (LIFO)" << endl;
        cout << "2. Queue (FIFO)" << endl;
        cout << "3. Linked List" << endl;
        cout << "4. Binary Search Tree (BST)" << endl;
        cout << "5. Inspect Next Batch (Integrated Flow)" << endl;
        cout << "6. Sort & Binary Search Batches" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> mainchoice;

        if (cin.fail()) {
            cin.clear();
            cin >> junk;
            cout << "Invalid input. Please enter a number." << endl;
            mainchoice = -1;
            continue;
        }

        if (mainchoice == 1) {
            subchoice = -1;
            while (subchoice != 0) {
                cout << "--- STACK MENU ---" << endl;
                cout << "1. Push batch" << endl;
                cout << "2. Pop batch" << endl;
                cout << "3. Peek top batch" << endl;
                cout << "4. Stack size" << endl;
                cout << "0. Back to main menu" << endl;
                cout << "Enter choice: ";
                cin >> subchoice;

                if (cin.fail()) {
                    cin.clear();
                    cin >> junk;
                    cout << "Invalid input. Please enter a number." << endl;
                    subchoice = -1;
                    continue;
                }

                if (subchoice == 1) {
                    cout << "Enter batch ID: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    cout << "Enter product name (no spaces): ";
                    cin >> product;
                    addbatch(id, product);
                }
                else if (subchoice == 2) popbatch();
                else if (subchoice == 3) peekbatch();
                else if (subchoice == 4) stacksize();
                else if (subchoice == 0) cout << "Returning to main menu..." << endl;
                else cout << "Invalid choice." << endl;
            }
        }
        else if (mainchoice == 2) {
            subchoice = -1;
            while (subchoice != 0) {
                cout << "--- QUEUE MENU ---" << endl;
                cout << "1. Enqueue batch" << endl;
                cout << "2. Dequeue batch" << endl;
                cout << "3. Front batch" << endl;
                cout << "4. Queue size" << endl;
                cout << "0. Back to main menu" << endl;
                cout << "Enter choice: ";
                cin >> subchoice;

                if (cin.fail()) {
                    cin.clear();
                    cin >> junk;
                    cout << "Invalid input. Please enter a number." << endl;
                    subchoice = -1;
                    continue;
                }

                if (subchoice == 1) {
                    cout << "Enter batch ID: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    cout << "Enter product name (no spaces): ";
                    cin >> product;
                    enqueue(id, product);
                }
                else if (subchoice == 2) dequeue();
                else if (subchoice == 3) queuefront();
                else if (subchoice == 4) queuesize();
                else if (subchoice == 0) cout << "Returning to main menu..." << endl;
                else cout << "Invalid choice." << endl;
            }
        }
        else if (mainchoice == 3) {
            subchoice = -1;
            while (subchoice != 0) {
                cout << "--- LINKED LIST MENU ---" << endl;
                cout << "1. Insert batch" << endl;
                cout << "2. Delete batch" << endl;
                cout << "3. Update batch product" << endl;
                cout << "4. Search batch" << endl;
                cout << "5. Display list" << endl;
                cout << "6. List size" << endl;
                cout << "0. Back to main menu" << endl;
                cout << "Enter choice: ";
                cin >> subchoice;

                if (cin.fail()) {
                    cin.clear();
                    cin >> junk;
                    cout << "Invalid input. Please enter a number." << endl;
                    subchoice = -1;
                    continue;
                }

                if (subchoice == 1) {
                    cout << "Enter batch ID: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    cout << "Enter product name (no spaces): ";
                    cin >> product;
                    insertbatch(id, product);
                }
                else if (subchoice == 2) {
                    cout << "Enter batch ID to delete: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    deletebatch(id);
                }
                else if (subchoice == 3) {
                    cout << "Enter batch ID to update: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    cout << "Enter new product name (no spaces): ";
                    cin >> product;
                    updatebatch(id, product);
                }
                else if (subchoice == 4) {
                    cout << "Enter batch ID to search: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    searchbatch(id);
                }
                else if (subchoice == 5) displaylist();
                else if (subchoice == 6) listsize();
                else if (subchoice == 0) cout << "Returning to main menu..." << endl;
                else cout << "Invalid choice." << endl;
            }
        }
        else if (mainchoice == 4) {
            subchoice = -1;
            while (subchoice != 0) {
                cout << "--- BST MENU ---" << endl;
                cout << "1. Insert batch" << endl;
                cout << "2. Delete batch" << endl;
                cout << "3. Update batch product" << endl;
                cout << "4. Search batch" << endl;
                cout << "5. Inorder traversal" << endl;
                cout << "6. Preorder traversal" << endl;
                cout << "7. Postorder traversal" << endl;
                cout << "8. Tree size" << endl;
                cout << "0. Back to main menu" << endl;
                cout << "Enter choice: ";
                cin >> subchoice;

                if (cin.fail()) {
                    cin.clear();
                    cin >> junk;
                    cout << "Invalid input. Please enter a number." << endl;
                    subchoice = -1;
                    continue;
                }

                if (subchoice == 1) {
                    cout << "Enter batch ID: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    cout << "Enter product name (no spaces): ";
                    cin >> product;
                    inserttree(id, product);
                }
                else if (subchoice == 2) {
                    cout << "Enter batch ID to delete: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    deletetree(id);
                }
                else if (subchoice == 3) {
                    cout << "Enter batch ID to update: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    cout << "Enter new product name (no spaces): ";
                    cin >> product;
                    updatetree(id, product);
                }
                else if (subchoice == 4) {
                    cout << "Enter batch ID to search: ";
                    cin >> id;
                    if (cin.fail()) {
                        cin.clear();
                        cin >> junk;
                        cout << "Invalid batch ID." << endl;
                        continue;
                    }
                    searchtree(id);
                }
                else if (subchoice == 5) inordertree();
                else if (subchoice == 6) preordertree();
                else if (subchoice == 7) postordertree();
                else if (subchoice == 8) treesize();
                else if (subchoice == 0) cout << "Returning to main menu..." << endl;
                else cout << "Invalid choice." << endl;
            }
        }
        else if (mainchoice == 5) {
            inspectnextbatch();
        }
        else if (mainchoice == 6) {
            cout << "Enter batch ID to search after sorting: ";
            cin >> id;
            if (cin.fail()) {
                cin.clear();
                cin >> junk;
                cout << "Invalid batch ID." << endl;
                continue;
            }
            sortandsearch(id);
        }
        else if (mainchoice == 0) {
            cout << "Exiting program..." << endl;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    }

    return 0;
}
