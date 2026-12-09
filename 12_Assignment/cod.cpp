#include <iostream>
using namespace std;

struct Product {
    int productId;
    char name[50];
    int stockQty;
    Product *left, *right;
};

Product* createProduct(int id, const char name[], int qty) {
    Product* p = new Product;
    p->productId = id;
    int i = 0;
    while (name[i] != '\0' && i < 49) { p->name[i] = name[i]; i++; }
    p->name[i] = '\0';
    p->stockQty = qty;
    p->left = p->right = NULL;
    return p;
}

Product* insertProduct(Product* root, int id, const char name[], int qty) {
    if (!root) return createProduct(id, name, qty);
    if (id < root->productId)
        root->left = insertProduct(root->left, id, name, qty);
    else if (id > root->productId)
        root->right = insertProduct(root->right, id, name, qty);
    return root;
}

void inorder(Product* r) {
    if (!r) return;
    inorder(r->left);
    cout << "[ID:" << r->productId << " " << r->name << " Qty:" << r->stockQty << "] ";
    inorder(r->right);
}

void preorder(Product* r) {
    if (!r) return;
    cout << "[ID:" << r->productId << " " << r->name << " Qty:" << r->stockQty << "] ";
    preorder(r->left);
    preorder(r->right);
}

void postorder(Product* r) {
    if (!r) return;
    postorder(r->left);
    postorder(r->right);
    cout << "[ID:" << r->productId << " " << r->name << " Qty:" << r->stockQty << "] ";
}

void levelOrder(Product* r) {
    if (!r) return;
    Product* q[100];
    int f = 0, b = 0;
    q[b++] = r;
    while (f < b) {
        Product* curr = q[f++];
        cout << "[ID:" << curr->productId << " " << curr->name << " Qty:" << curr->stockQty << "] ";
        if (curr->left) q[b++] = curr->left;
        if (curr->right) q[b++] = curr->right;
    }
}

// Min-Heap: lowest stock quantity = highest restocking urgency
struct RestockItem {
    int id;
    char name[50];
    int stockQty;
};

class MinHeap {
    RestockItem heap[100];
    int size;
public:
    MinHeap() { size = 0; }
    void addRestockAlert(int id, const char name[], int qty) {
        int i = size++;
        heap[i].id = id;
        int k = 0;
        while (name[k] != '\0') { heap[i].name[k] = name[k]; k++; }
        heap[i].name[k] = '\0';
        heap[i].stockQty = qty;

        while (i > 0 && heap[(i - 1) / 2].stockQty > heap[i].stockQty) {
            RestockItem t = heap[i]; heap[i] = heap[(i - 1) / 2]; heap[(i - 1) / 2] = t;
            i = (i - 1) / 2;
        }
    }
    void processMostUrgent() {
        if (size == 0) { cout << "No pending restock items.\n"; return; }
        cout << "Urgent Restock Needed -> " << heap[0].name
             << " (ID: " << heap[0].id << ", Remaining Stock: " << heap[0].stockQty << ")\n";
        heap[0] = heap[--size];
        int i = 0;
        while (true) {
            int smallest = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < size && heap[l].stockQty < heap[smallest].stockQty) smallest = l;
            if (r < size && heap[r].stockQty < heap[smallest].stockQty) smallest = r;
            if (smallest != i) {
                RestockItem t = heap[i]; heap[i] = heap[smallest]; heap[smallest] = t;
                i = smallest;
            } else break;
        }
    }
};

int main() {
    Product* root = NULL;
    MinHeap restockQueue;
    int ch, id, qty;
    char name[50];

    while (true) {
        cout << "\n--- Smart Warehouse Inventory ---\n"
             << "1. Add Product  2. Inventory Reports (4 Traversals)  3. Process Urgent Restock  4. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter Product ID, Name, Stock Quantity: ";
            cin >> id >> name >> qty;
            root = insertProduct(root, id, name, qty);
            restockQueue.addRestockAlert(id, name, qty);
        } else if (ch == 2) {
            cout << "Inorder: "; inorder(root); cout << "\n";
            cout << "Preorder: "; preorder(root); cout << "\n";
            cout << "Postorder: "; postorder(root); cout << "\n";
            cout << "Level-Order: "; levelOrder(root); cout << "\n";
        } else if (ch == 3) {
            restockQueue.processMostUrgent();
        } else break;
    }
    return 0;
}