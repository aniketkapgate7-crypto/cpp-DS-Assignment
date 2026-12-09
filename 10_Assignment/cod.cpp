#include <iostream>
using namespace std;

struct FileNode {
    int fileId;
    char fileName[50];
    int priority;
    FileNode *left, *right;
};

FileNode* createNode(int id, const char name[], int prio) {
    FileNode* n = new FileNode;
    n->fileId = id;
    int i = 0;
    while (name[i] != '\0' && i < 49) {
        n->fileName[i] = name[i];
        i++;
    }
    n->fileName[i] = '\0';
    n->priority = prio;
    n->left = n->right = NULL;
    return n;
}

FileNode* insertBST(FileNode* root, int id, const char name[], int prio) {
    if (root == NULL) return createNode(id, name, prio);
    if (id < root->fileId)
        root->left = insertBST(root->left, id, name, prio);
    else if (id > root->fileId)
        root->right = insertBST(root->right, id, name, prio);
    return root;
}

FileNode* findMin(FileNode* root) {
    while (root && root->left != NULL) root = root->left;
    return root;
}

FileNode* deleteBST(FileNode* root, int id) {
    if (root == NULL) return root;
    if (id < root->fileId)
        root->left = deleteBST(root->left, id);
    else if (id > root->fileId)
        root->right = deleteBST(root->right, id);
    else {
        if (root->left == NULL) {
            FileNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            FileNode* temp = root->left;
            delete root;
            return temp;
        }
        FileNode* temp = findMin(root->right);
        root->fileId = temp->fileId;
        int i = 0;
        while (temp->fileName[i] != '\0') {
            root->fileName[i] = temp->fileName[i];
            i++;
        }
        root->fileName[i] = '\0';
        root->priority = temp->priority;
        root->right = deleteBST(root->right, temp->fileId);
    }
    return root;
}

FileNode* searchBST(FileNode* root, int id) {
    if (root == NULL || root->fileId == id) return root;
    if (id < root->fileId) return searchBST(root->left, id);
    return searchBST(root->right, id);
}

void inorder(FileNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << "[" << root->fileId << ": " << root->fileName << "] ";
    inorder(root->right);
}

void preorder(FileNode* root) {
    if (!root) return;
    cout << "[" << root->fileId << ": " << root->fileName << "] ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(FileNode* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << "[" << root->fileId << ": " << root->fileName << "] ";
}

void levelOrder(FileNode* root) {
    if (!root) return;
    FileNode* q[100];
    int front = 0, rear = 0;
    q[rear++] = root;
    while (front < rear) {
        FileNode* curr = q[front++];
        cout << "[" << curr->fileId << ": " << curr->fileName << "] ";
        if (curr->left) q[rear++] = curr->left;
        if (curr->right) q[rear++] = curr->right;
    }
}

// Max-Heap for high-priority system tasks
struct Task {
    int fileId;
    char fileName[50];
    int priority;
};

class MaxHeap {
    Task heap[100];
    int size;
public:
    MaxHeap() { size = 0; }

    void insert(int id, const char name[], int prio) {
        int i = size++;
        heap[i].fileId = id;
        int k = 0;
        while (name[k] != '\0') { heap[i].fileName[k] = name[k]; k++; }
        heap[i].fileName[k] = '\0';
        heap[i].priority = prio;

        while (i != 0 && heap[(i - 1) / 2].priority < heap[i].priority) {
            Task temp = heap[i];
            heap[i] = heap[(i - 1) / 2];
            heap[(i - 1) / 2] = temp;
            i = (i - 1) / 2;
        }
    }

    void extractMax() {
        if (size <= 0) {
            cout << "No scheduled tasks.\n";
            return;
        }
        cout << "Executing High-Priority File Task: " << heap[0].fileName
             << " (ID: " << heap[0].fileId << ", Priority: " << heap[0].priority << ")\n";
        heap[0] = heap[--size];
        int i = 0;
        while (true) {
            int largest = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < size && heap[l].priority > heap[largest].priority) largest = l;
            if (r < size && heap[r].priority > heap[largest].priority) largest = r;
            if (largest != i) {
                Task temp = heap[i];
                heap[i] = heap[largest];
                heap[largest] = temp;
                i = largest;
            } else break;
        }
    }
};

int main() {
    FileNode* root = NULL;
    MaxHeap scheduler;
    int choice, id, prio;
    char name[50];

    while (true) {
        cout << "\n--- Smart File & Folder System ---\n"
             << "1. Add File  2. Delete File  3. Search File\n"
             << "4. Traversals (In/Pre/Post/Level)  5. Execute Top Priority Task  6. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) {
            cout << "Enter File ID, Name, Priority: ";
            cin >> id >> name >> prio;
            root = insertBST(root, id, name, prio);
            scheduler.insert(id, name, prio);
        } else if (choice == 2) {
            cout << "Enter File ID to delete: ";
            cin >> id;
            root = deleteBST(root, id);
        } else if (choice == 3) {
            cout << "Enter File ID to search: ";
            cin >> id;
            FileNode* res = searchBST(root, id);
            if (res) cout << "Found: " << res->fileName << " (Priority: " << res->priority << ")\n";
            else cout << "File not found.\n";
        } else if (choice == 4) {
            cout << "Inorder: "; inorder(root); cout << "\n";
            cout << "Preorder: "; preorder(root); cout << "\n";
            cout << "Postorder: "; postorder(root); cout << "\n";
            cout << "Level-Order: "; levelOrder(root); cout << "\n";
        } else if (choice == 5) {
            scheduler.extractMax();
        } else break;
    }
    return 0;
}