#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
// 儲存三元組 (列, 行, 值)
struct Triple {
    int row, col, value;
    Triple(int r = 0, int c = 0, int v = 0) : row(r), col(c), value(v) {}
};
class Matrix;
// 1. class MatrixNode
class MatrixNode {
    friend class Matrix;
    friend istream& operator>>(istream& is, Matrix& matrix);
    friend ostream& operator<<(ostream& os, const Matrix& matrix);
private:
    MatrixNode* down;
    MatrixNode* right;
    bool head;
    union {
        MatrixNode* next;
        Triple triple;
    };
    MatrixNode(bool b, Triple* t = nullptr) {
        head = b;
        if (b) {
            right = down = this;
            next = this;
        }else {
            triple = *t;
            right = down = nullptr;
        }
    }
};

// 2. class Matrix
class Matrix {
private:
    MatrixNode* headnode;
    static MatrixNode* av; // Available List
    static MatrixNode* GetNode(bool b, Triple* t = nullptr) {
        MatrixNode* x;
        if (av != nullptr) {
            x = av;
            av = av->right;
            x->head = b;
            if (b) {
                x->right = x->down = x;
                x->next = x;
            }else {
                x->triple = *t;
                x->right = x->down = nullptr;
            }
        }else {
            x = new MatrixNode(b, t);
        }
        return x;
    }
    static void RetNode(MatrixNode*& x) {
        if (x != nullptr) {
            x->right = av;
            av = x;
            x = nullptr;
        }
    }
    void Clear() {
        if (!headnode) return;
        MatrixNode* x = headnode->right;
        while (x != headnode) {
            MatrixNode* y = x->right;
            while (y != x) {
                MatrixNode* nextY = y->right;
                RetNode(y);
                y = nextY;
            }
            MatrixNode* nextX = x->next;
            RetNode(x);
            x = nextX;
        }
        RetNode(headnode);
    }

    void BuildFromTriples(int rows, int cols, const vector<Triple>& items) {
        Clear();
        int terms = items.size();
        Triple s(rows, cols, terms);
        headnode = GetNode(false, &s);
        int p = max(rows, cols);
        if (p == 0) {
            headnode->right = headnode;
            return;
        }
        vector<MatrixNode*> head(p);
        for (int i = 0; i < p; i++) {
            head[i] = GetNode(true);
        }
        int currentRow = 0;
        MatrixNode* last = head[0];
        for (int i = 0; i < terms; i++) {
            Triple t = items[i];
            if (t.value == 0) continue;
            if (t.row > currentRow) {
                last->right = head[currentRow];
                currentRow = t.row;
                last = head[currentRow];
            }
            MatrixNode* newNode = GetNode(false, &t);
            last->right = newNode;
            last = newNode;
            head[t.col]->next->down = newNode;
            head[t.col]->next = newNode;
        }
        last->right = head[currentRow];
        for (int i = 0; i < p; i++) {
            head[i]->next->down = head[i];
        }
        for (int i = 0; i < p - 1; i++) {
            head[i]->next = head[i + 1];
        }
        head[p - 1]->next = headnode;
        headnode->right = head[0];
    }

    vector<Triple> ExtractTriples() const {
        vector<Triple> result;
        if (!headnode || headnode->right == headnode)
            return result;
        MatrixNode* h = headnode->right;
        while (h != headnode) {
            MatrixNode* curr = h->right;
            while (curr != h) {
                result.push_back(curr->triple);
                curr = curr->right;
            }
            h = h->next;
        }
        return result;
    }

public:
    Matrix() : headnode(nullptr) {}
    // (c) Copy Constructor
    Matrix(const Matrix& a) : headnode(nullptr) {
        if (a.headnode) {
            BuildFromTriples(
                a.headnode->triple.row,
                a.headnode->triple.col,
                a.ExtractTriples()
            );
        }
    }
    // (d) Assignment Operator
    const Matrix& operator=(const Matrix& a) {
        if (this != &a) {
            Clear();
            if (a.headnode) {
                BuildFromTriples(
                    a.headnode->triple.row,
                    a.headnode->triple.col,
                    a.ExtractTriples()
                );
            }
        }
        return *this;
    }
    // (e) Destructor
    ~Matrix() {
        Clear();
    }
    // (a) Input Operator
    friend istream& operator>>(istream& is, Matrix& matrix) {
        int rows, cols, terms;
        if (!(is >> rows >> cols >> terms))
            return is;
        vector<Triple> items;
        for (int i = 0; i < terms; i++) {
            int r, c, v;
            is >> r >> c >> v;
            if (v != 0) {
                items.push_back(Triple(r, c, v));
            }
        }
        sort(items.begin(), items.end(),
            [](const Triple& a, const Triple& b) {
                if (a.row != b.row)
                    return a.row < b.row;
                return a.col < b.col;
            }
        );
        matrix.BuildFromTriples(rows, cols, items);
        return is;
    }

    // (b) Output Operator
    friend ostream& operator<<(ostream& os, const Matrix& matrix) {
        if (!matrix.headnode)
            return os;
        int rows = matrix.headnode->triple.row;
        int cols = matrix.headnode->triple.col;
        MatrixNode* h = matrix.headnode->right;
        for (int r = 0; r < rows; r++) {
            MatrixNode* curr = h->right;
            for (int c = 0; c < cols; c++) {
                if (curr != h &&
                    curr->triple.row == r &&
                    curr->triple.col == c) {
                    os << curr->triple.value;
                    curr = curr->right;
                }else {
                    os << 0;
                }
                if (c < cols - 1)
                    os << " ";
            }
            os << "\n";
            h = h->next;
        }
        return os;
    }

    // (f) Addition
    Matrix operator+(const Matrix& b) const {
        if (!headnode || !b.headnode ||
            headnode->triple.row != b.headnode->triple.row ||
            headnode->triple.col != b.headnode->triple.col) {
            throw "Matrix dimensions must match for addition!";
        }

        vector<Triple> aItems = ExtractTriples();
        vector<Triple> bItems = b.ExtractTriples();
        vector<Triple> resItems;
        size_t i = 0, j = 0;
        while (i < aItems.size() && j < bItems.size()) {
            if (aItems[i].row < bItems[j].row ||
                (aItems[i].row == bItems[j].row &&
                    aItems[i].col < bItems[j].col)) {
                resItems.push_back(aItems[i++]);

            }
            else if (bItems[j].row < aItems[i].row ||
                (aItems[i].row == bItems[j].row &&
                    bItems[j].col < aItems[i].col)) {
                resItems.push_back(bItems[j++]);
            }
            else {
                int sum = aItems[i].value + bItems[j].value;
                if (sum != 0) {
                    resItems.push_back(
                        Triple(aItems[i].row, aItems[i].col, sum));}
                i++;j++;
            }
        }
        while (i < aItems.size())
            resItems.push_back(aItems[i++]);
        while (j < bItems.size())
            resItems.push_back(bItems[j++]);
        Matrix result;
        result.BuildFromTriples(
            headnode->triple.row,
            headnode->triple.col,
            resItems
        );
        return result;
    }
    // (g) Subtraction
    Matrix operator-(const Matrix& b) const {
        if (!headnode || !b.headnode ||
            headnode->triple.row != b.headnode->triple.row ||
            headnode->triple.col != b.headnode->triple.col) {
            throw "Matrix dimensions must match for subtraction!";
        }
        vector<Triple> aItems = ExtractTriples();
        vector<Triple> bItems = b.ExtractTriples();
        vector<Triple> resItems;
        size_t i = 0, j = 0;
        while (i < aItems.size() && j < bItems.size()) {
            if (aItems[i].row < bItems[j].row ||
                (aItems[i].row == bItems[j].row &&
                    aItems[i].col < bItems[j].col)) {
                resItems.push_back(aItems[i++]);
            }else if (bItems[j].row < aItems[i].row ||
                (aItems[i].row == bItems[j].row &&
                    bItems[j].col < aItems[i].col)) {
                resItems.push_back(
                    Triple(bItems[j].row,
                        bItems[j].col,
                        -bItems[j].value));
                j++;
            }else {
                int diff = aItems[i].value - bItems[j].value;
                if (diff != 0) {
                    resItems.push_back(
                        Triple(aItems[i].row, aItems[i].col, diff)
                    );
                }
                i++;
                j++;
            }
        }
        while (i < aItems.size())
            resItems.push_back(aItems[i++]);
        while (j < bItems.size()) {
            resItems.push_back(
                Triple(bItems[j].row,
                    bItems[j].col,
                    -bItems[j].value)
            );
            j++;
        }
        Matrix result;
        result.BuildFromTriples(
            headnode->triple.row,
            headnode->triple.col,
            resItems
        );
        return result;
    }
    // (h) Multiplication
    Matrix operator*(const Matrix& b) const {
        if (!headnode || !b.headnode ||
            headnode->triple.col != b.headnode->triple.row) {
            throw "Matrix dimensions incompatible for multiplication!";
        }
        int rowsA = headnode->triple.row;
        int colsB = b.headnode->triple.col;
        vector<Triple> resItems;
        Matrix bT = b.Transpose();
        MatrixNode* headA = headnode->right;
        for (int r = 0; r < rowsA; r++) {
            MatrixNode* headBT = bT.headnode->right;
            for (int c = 0; c < colsB; c++) {
                MatrixNode* currA = headA->right;
                MatrixNode* currBT = headBT->right;
                int sum = 0;
                while (currA != headA && currBT != headBT) {
                    if (currA->triple.col == currBT->triple.col) {
                        sum += currA->triple.value *
                            currBT->triple.value;
                        currA = currA->right;
                        currBT = currBT->right;
                    }
                    else if (currA->triple.col <
                        currBT->triple.col) {
                        currA = currA->right;
                    }
                    else {
                        currBT = currBT->right;
                    }
                }
                if (sum != 0)
                    resItems.push_back(Triple(r, c, sum));
                headBT = headBT->next;
            }
            headA = headA->next;
        }
        Matrix result;
        result.BuildFromTriples(rowsA, colsB, resItems);
        return result;
    }
    // (i) Transpose
    Matrix Transpose() const {
        if (!headnode)
            return Matrix();
        int rows = headnode->triple.row;
        int cols = headnode->triple.col;
        vector<Triple> items;
        MatrixNode* h = headnode->right;
        for (int c = 0; c < cols; c++) {
            MatrixNode* curr = h->down;
            while (curr != h) {
                items.push_back(
                    Triple(curr->triple.col,
                        curr->triple.row,
                        curr->triple.value)
                );
                curr = curr->down;
            }
            h = h->next;
        }
        Matrix result;
        result.BuildFromTriples(cols, rows, items);
        return result;
    }
};
MatrixNode* Matrix::av = nullptr;

// 主程式選單
void showMenu() {
    cout << "\n1. (A + B)\n";
    cout << "2. (A - B)\n";
    cout << "3. (A * B)\n";
    cout << "4. Transpose\n";
    cout << "5. Show A and B\n";
    cout << "0. Exit\n";
    cout << "Choose: ";
}
int main() {
    Matrix A, B;
    cout << "Input Matrix A (rows cols terms, then row col value):\n";
    cin >> A;
    cout << "Input Matrix B (rows cols terms, then row col value):\n";
    cin >> B;
    int choice;
    showMenu();
    while (cin >> choice && choice != 0) {
        try {
            switch (choice) {
            case 1:
                cout << "\n" << (A + B);
                break;
            case 2:
                cout << "\n" << (A - B);
                break;
            case 3:
                cout << "\n" << (A * B);
                break;
            case 4: {
                int m;
                cout << "Choose matrix: ";
                cin >> m;
                cout << "\n";
                if (m == 1)
                    cout << A.Transpose();
                else if (m == 2)
                    cout << B.Transpose();
                else
                    cout << "Invalid matrix choice.\n";
                break;
            }
            case 5:
                cout << "\nMatrix A:\n" << A;
                cout << "\nMatrix B:\n" << B;
                break;
            default:
                cout << "Invalid option.\n";
                break;
            }
        }
        catch (const char* msg) {
            cout << "Error: " << msg << "\n";
        }
        showMenu();
    }

    return 0;
}
