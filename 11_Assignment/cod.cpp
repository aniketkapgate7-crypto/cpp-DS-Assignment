#include <iostream>
using namespace std;

struct Candidate {
    int candidateId;
    char name[50];
    int score;
    Candidate *left, *right;
};

Candidate* newCandidate(int id, const char name[], int score) {
    Candidate* c = new Candidate;
    c->candidateId = id;
    int i = 0;
    while (name[i] != '\0' && i < 49) { c->name[i] = name[i]; i++; }
    c->name[i] = '\0';
    c->score = score;
    c->left = c->right = NULL;
    return c;
}

Candidate* insertCandidate(Candidate* root, int id, const char name[], int score) {
    if (!root) return newCandidate(id, name, score);
    if (id < root->candidateId)
        root->left = insertCandidate(root->left, id, name, score);
    else if (id > root->candidateId)
        root->right = insertCandidate(root->right, id, name, score);
    else
        root->score = score; // Update score if ID exists
    return root;
}

Candidate* minValueNode(Candidate* node) {
    Candidate* current = node;
    while (current && current->left != NULL) current = current->left;
    return current;
}

Candidate* removeCandidate(Candidate* root, int id) {
    if (!root) return root;
    if (id < root->candidateId) root->left = removeCandidate(root->left, id);
    else if (id > root->candidateId) root->right = removeCandidate(root->right, id);
    else {
        if (!root->left) {
            Candidate* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            Candidate* temp = root->left;
            delete root;
            return temp;
        }
        Candidate* temp = minValueNode(root->right);
        root->candidateId = temp->candidateId;
        int i = 0;
        while (temp->name[i] != '\0') { root->name[i] = temp->name[i]; i++; }
        root->name[i] = '\0';
        root->score = temp->score;
        root->right = removeCandidate(root->right, temp->candidateId);
    }
    return root;
}

Candidate* searchCandidate(Candidate* root, int id) {
    if (!root || root->candidateId == id) return root;
    if (id < root->candidateId) return searchCandidate(root->left, id);
    return searchCandidate(root->right, id);
}

void inorder(Candidate* r) {
    if (!r) return;
    inorder(r->left);
    cout << "(" << r->candidateId << ", " << r->name << ", Score:" << r->score << ") ";
    inorder(r->right);
}

void preorder(Candidate* r) {
    if (!r) return;
    cout << "(" << r->candidateId << ", " << r->name << ", Score:" << r->score << ") ";
    preorder(r->left);
    preorder(r->right);
}

void postorder(Candidate* r) {
    if (!r) return;
    postorder(r->left);
    postorder(r->right);
    cout << "(" << r->candidateId << ", " << r->name << ", Score:" << r->score << ") ";
}

void levelOrder(Candidate* r) {
    if (!r) return;
    Candidate* q[100];
    int f = 0, b = 0;
    q[b++] = r;
    while (f < b) {
        Candidate* curr = q[f++];
        cout << "(" << curr->candidateId << ", " << curr->name << ", Score:" << curr->score << ") ";
        if (curr->left) q[b++] = curr->left;
        if (curr->right) q[b++] = curr->right;
    }
}

struct RankItem {
    int id;
    char name[50];
    int score;
};

class CandidateHeap {
    RankItem arr[100];
    int n;
public:
    CandidateHeap() { n = 0; }
    void push(int id, const char name[], int score) {
        int i = n++;
        arr[i].id = id;
        int k = 0;
        while (name[k] != '\0') { arr[i].name[k] = name[k]; k++; }
        arr[i].name[k] = '\0';
        arr[i].score = score;
        while (i > 0 && arr[(i - 1) / 2].score < arr[i].score) {
            RankItem t = arr[i]; arr[i] = arr[(i - 1) / 2]; arr[(i - 1) / 2] = t;
            i = (i - 1) / 2;
        }
    }
    void selectTopCandidate() {
        if (n == 0) { cout << "No candidates in pool.\n"; return; }
        cout << "Top Ranked Candidate: " << arr[0].name
             << " (ID: " << arr[0].id << ", Score: " << arr[0].score << ")\n";
        arr[0] = arr[--n];
        int i = 0;
        while (true) {
            int maxIdx = i, l = 2 * i + 1, r = 2 * i + 2;
            if (l < n && arr[l].score > arr[maxIdx].score) maxIdx = l;
            if (r < n && arr[r].score > arr[maxIdx].score) maxIdx = r;
            if (maxIdx != i) {
                RankItem t = arr[i]; arr[i] = arr[maxIdx]; arr[maxIdx] = t;
                i = maxIdx;
            } else break;
        }
    }
};

int main() {
    Candidate* root = NULL;
    CandidateHeap ranker;
    int ch, id, score;
    char name[50];

    while (true) {
        cout << "\n--- AI Job Recruitment Platform ---\n"
             << "1. Add/Update Candidate  2. Remove Candidate  3. Search Candidate\n"
             << "4. Generate Reports (4 Traversals)  5. Select Top Candidate  6. Exit\nChoice: ";
        cin >> ch;
        if (ch == 1) {
            cout << "Enter Candidate ID, Name, Skill+Interview Score: ";
            cin >> id >> name >> score;
            root = insertCandidate(root, id, name, score);
            ranker.push(id, name, score);
        } else if (ch == 2) {
            cout << "Enter Candidate ID to remove: ";
            cin >> id;
            root = removeCandidate(root, id);
        } else if (ch == 3) {
            cout << "Enter Candidate ID to search: ";
            cin >> id;
            Candidate* c = searchCandidate(root, id);
            if (c) cout << "Candidate: " << c->name << ", Score: " << c->score << "\n";
            else cout << "Not found.\n";
        } else if (ch == 4) {
            cout << "Inorder: "; inorder(root); cout << "\n";
            cout << "Preorder: "; preorder(root); cout << "\n";
            cout << "Postorder: "; postorder(root); cout << "\n";
            cout << "Level-Order: "; levelOrder(root); cout << "\n";
        } else if (ch == 5) {
            ranker.selectTopCandidate();
        } else break;
    }
    return 0;
}