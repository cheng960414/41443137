# 41443137
# Homework 4 - Sparse Matrix Operations Using Circular Linked List

本次作業主要實作稀疏矩陣（Sparse Matrix）的基本運算，包含矩陣的輸入、輸出、加法、減法、乘法以及轉置。為了減少不必要的記憶體空間使用，使用 C++ 的十字環狀鏈結串列（Orthogonal Circular Linked List）儲存矩陣中的非零元素，並透過 Available List 管理與重複利用節點。

## 1.解題想法（How to do?）

建立資料結構：使用 Triple 儲存矩陣元素的 row、col 與 value，並透過 MatrixNode 建立鏈結串列節點。

建立鏈結串列：使用 right 指標連接同一橫列中的非零元素，使用 down 指標連接同一直行中的非零元素，形成十字環狀鏈結串列。

輸入矩陣：讀取矩陣的列數、行數以及輸入項數，再依序讀取各元素的位置與數值，將非零元素排序後建立節點。

輸出矩陣：透過 right 指標走訪每一橫列的節點，若該位置沒有儲存非零元素，則輸出 0。

矩陣加法：將兩個矩陣的非零元素取出，依照 row 與 col 的位置進行比較，位置相同時將數值相加，位置不同時將對應元素加入結果矩陣。

矩陣減法：與加法類似，位置相同時將數值相減，若元素只存在於矩陣 B，則將該元素取負數後加入結果矩陣。

矩陣乘法：先將矩陣 B 進行轉置，再使用兩層迴圈走訪矩陣 A 與轉置後的矩陣 B，比較非零元素的位置，將符合條件的元素相乘後累加。

矩陣轉置：透過 down 指標走訪矩陣中的非零元素，將 row 與 col 互換後建立新的矩陣。

記憶體管理：使用 Available List 儲存已經不再使用的節點，在需要新增節點時優先重複利用，減少記憶體配置的次數。

|   |
|---|
| 串列的存放圖 |
| ![](image/list-1.jpg) |

______

主要運算方式如下：

輸入：讀取矩陣的列數、行數、輸入項數及各元素的三元組。

輸出：將稀疏矩陣以完整的二維矩陣格式顯示。

加法：比較兩個矩陣的元素位置，位置相同時將數值相加。

減法：比較兩個矩陣的元素位置，位置相同時將數值相減。

乘法：將矩陣 A 的橫列與矩陣 B 的直行對應相乘後累加。

轉置：交換矩陣元素的 row 與 col，並交換矩陣的列數與行數。

## 2. 實作程式

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 儲存三元組 (列, 行, 值)
struct Triple {
    int row, col, value;
    Triple(int r = 0, int c = 0, int v = 0)
        : row(r), col(c), value(v) {}
};

class Matrix;

// MatrixNode 類別
class MatrixNode {
    friend class Matrix;
    friend istream& operator>>(istream& is, Matrix& matrix);
    friend ostream& operator<<(ostream& os, const Matrix& matrix);

private:
    MatrixNode* down;   // 同一直行的下一個非零元素
    MatrixNode* right;  // 同一橫列的下一個非零元素
    bool head;          // 判斷是否為標頭節點

    union {
        MatrixNode* next;
        Triple triple;
    };

    MatrixNode(bool b, Triple* t = nullptr) {
        head = b;

        if (b) {
            right = down = this;
            next = this;
        } else {
            triple = *t;
            right = down = nullptr;
        }
    }
};

// Matrix 類別
class Matrix {
private:
    MatrixNode* headnode;
    static MatrixNode* av;

    // 取得可用節點
    static MatrixNode* GetNode(bool b, Triple* t = nullptr) {
        MatrixNode* x;

        if (av != nullptr) {
            x = av;
            av = av->right;

            x->head = b;

            if (b) {
                x->right = x->down = x;
                x->next = x;
            } else {
                x->triple = *t;
                x->right = x->down = nullptr;
            }

        } else {
            x = new MatrixNode(b, t);
        }

        return x;
    }

    // 回收節點
    static void RetNode(MatrixNode*& x) {
        if (x != nullptr) {
            x->right = av;
            av = x;
            x = nullptr;
        }
    }

    // 清除矩陣
    void Clear() {
        if (!headnode)
            return;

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

    // 使用三元組建立十字環狀鏈結串列
    void BuildFromTriples(
        int rows,
        int cols,
        const vector<Triple>& items
    ) {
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

            if (t.value == 0)
                continue;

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

    // 取出矩陣中的非零元素
    vector<Triple> ExtractTriples() const {
        vector<Triple> result;

        if (!headnode ||
            headnode->right == headnode)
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

    // 建構子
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

    // (a) Input Operator >>
    friend istream& operator>>(
        istream& is,
        Matrix& matrix
    ) {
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

        sort(
            items.begin(),
            items.end(),
            [](const Triple& a, const Triple& b) {
                if (a.row != b.row)
                    return a.row < b.row;

                return a.col < b.col;
            }
        );

        matrix.BuildFromTriples(rows, cols, items);

        return is;
    }

    // (b) Output Operator <<
    friend ostream& operator<<(
        ostream& os,
        const Matrix& matrix
    ) {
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

                } else {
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
            headnode->triple.row !=
                b.headnode->triple.row ||
            headnode->triple.col !=
                b.headnode->triple.col) {

            throw "Matrix dimensions must match for addition!";
        }

        vector<Triple> aItems = ExtractTriples();

        vector<Triple> bItems = b.ExtractTriples();

        vector<Triple> resItems;

        size_t i = 0, j = 0;

        while (i < aItems.size() &&
               j < bItems.size()) {

            if (aItems[i].row < bItems[j].row ||
                (aItems[i].row == bItems[j].row &&
                 aItems[i].col < bItems[j].col)) {

                resItems.push_back(aItems[i++]);

            } else if (
                bItems[j].row < aItems[i].row ||
                (bItems[j].row == aItems[i].row &&
                 bItems[j].col < aItems[i].col)) {

                resItems.push_back(bItems[j++]);

            } else {
                int sum =
                    aItems[i].value + bItems[j].value;

                if (sum != 0) {
                    resItems.push_back(
                        Triple(
                            aItems[i].row,
                            aItems[i].col,
                            sum
                        )
                    );
                }

                i++;
                j++;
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
            headnode->triple.row !=
                b.headnode->triple.row ||
            headnode->triple.col !=
                b.headnode->triple.col) {

            throw "Matrix dimensions must match for subtraction!";
        }

        vector<Triple> aItems = ExtractTriples();

        vector<Triple> bItems = b.ExtractTriples();

        vector<Triple> resItems;

        size_t i = 0, j = 0;

        while (i < aItems.size() &&
               j < bItems.size()) {

            if (aItems[i].row < bItems[j].row ||
                (aItems[i].row == bItems[j].row &&
                 aItems[i].col < bItems[j].col)) {

                resItems.push_back(aItems[i++]);

            } else if (
                bItems[j].row < aItems[i].row ||
                (bItems[j].row == aItems[i].row &&
                 bItems[j].col < aItems[i].col)) {

                resItems.push_back(
                    Triple(
                        bItems[j].row,
                        bItems[j].col,
                        -bItems[j].value
                    )
                );

                j++;

            } else {
                int diff =
                    aItems[i].value - bItems[j].value;

                if (diff != 0) {
                    resItems.push_back(
                        Triple(
                            aItems[i].row,
                            aItems[i].col,
                            diff
                        )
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
                Triple(
                    bItems[j].row,
                    bItems[j].col,
                    -bItems[j].value
                )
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
            headnode->triple.col !=
                b.headnode->triple.row) {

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

                while (currA != headA &&
                       currBT != headBT) {

                    if (currA->triple.col ==
                        currBT->triple.col) {

                        sum += currA->triple.value *
                               currBT->triple.value;

                        currA = currA->right;

                        currBT = currBT->right;

                    } else if (
                        currA->triple.col <
                        currBT->triple.col) {

                        currA = currA->right;

                    } else {
                        currBT = currBT->right;
                    }
                }

                if (sum != 0) {
                    resItems.push_back(
                        Triple(r, c, sum)
                    );
                }

                headBT = headBT->next;
            }

            headA = headA->next;
        }

        Matrix result;

        result.BuildFromTriples(
            rowsA,
            colsB,
            resItems
        );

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
                    Triple(
                        curr->triple.col,
                        curr->triple.row,
                        curr->triple.value
                    )
                );

                curr = curr->down;
            }

            h = h->next;
        }

        Matrix result;

        result.BuildFromTriples(
            cols,
            rows,
            items
        );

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

// 主程式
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

        } catch (const char* msg) {
            cout << "Error: " << msg << "\n";
        }

        showMenu();
    }

    return 0;
}
```

## 3. 時間複雜度及空間複雜度

### 1. 時間複雜度

假設：

- `r`：矩陣 A 的橫列數
- `c`：矩陣 A 的直行數
- `d`：矩陣 B 的直行數
- `m`：矩陣 A 的非零元素數量
- `n`：矩陣 B 的非零元素數量
- `k`：單一矩陣的非零元素數量
- `t`：輸入三元組的數量
- `p`：單一矩陣橫列數與直行數的最大值
- `q`：結果矩陣的非零元素數量
- `s`：原本矩陣的節點總數

| 功能 | 時間複雜度 | 說明 |
|---|---|---|
| GetNode | O(1) | 從 Available List 取得節點或建立新節點 |
| RetNode | O(1) | 將節點加入 Available List 前端 |
| 輸入矩陣 | O(t+k log k+p+s) | 讀取資料、排序、清除舊資料並建立鏈結串列 |
| 建立鏈結串列 | O(k+p+s) | 建立非零元素與標頭節點 |
| 取出三元組 | O(k+p) | 逐一走訪標頭節點及非零元素 |
| 顯示矩陣 | O(r+rc) | 輸出矩陣中的所有元素 |
| 矩陣加法 | O(m+n+p) | 比較矩陣元素的位置並合併結果 |
| 矩陣減法 | O(m+n+p) | 比較矩陣元素的位置並進行相減 |
| 矩陣乘法 | O(rd+dm+rn+r+c+d) | 比較橫列與直行的非零元素，並進行乘積累加 |
| 矩陣轉置 | O(k+p) | 透過 down 指標走訪節點並交換座標 |
| 複製建構子 | O(k+p) | 取出原本的資料並建立新節點 |
| 指派運算子 | O(k+p+s) | 清除舊資料後建立新的矩陣 |
| 解構子 | O(k+p) | 逐一將資料節點及標頭節點回收 |

矩陣乘法的時間複雜度與矩陣大小及非零元素數量有關。

當兩個矩陣都接近一般完整矩陣，且各維度均為正整數時，其最壞時間複雜度可表示為 O(rcd)。

### 2. 空間複雜度

| 功能 | 空間複雜度 | 說明 |
|---|---|---|
| GetNode | O(1) | 每次取得一個節點 |
| RetNode | O(1) | 使用指標將節點加入回收串列 |
| 輸入矩陣 | O(k+p) | 暫存非零元素並建立鏈結串列 |
| 矩陣儲存 | O(k+p) | 儲存非零元素及標頭節點 |
| 顯示矩陣 | O(1) | 使用指標逐一走訪矩陣 |
| 矩陣加法 | O(m+n+p) | 暫存兩個矩陣及運算結果 |
| 矩陣減法 | O(m+n+p) | 暫存兩個矩陣及運算結果 |
| 矩陣乘法 | O(n+q+r+c+d) | 儲存轉置後的矩陣 B 與結果矩陣 |
| 矩陣轉置 | O(k+p) | 建立轉置後的矩陣 |
| 複製建構子 | O(k+p) | 建立一份新的矩陣資料 |
| 指派運算子 | O(k+p) | 建立複製後的矩陣資料 |
| 解構子 | O(1) | 使用指標逐一回收節點 |

以上空間複雜度包含新建立的矩陣及暫存資料，但不包含原本已存在的輸入矩陣與 Available List。

Available List 所占用的空間取決於尚未重新使用的回收節點數量。

### 3. 與一般二維陣列比較

| 比較項目 | 一般二維陣列 | 十字環狀鏈結串列 |
|---|---|---|
| 儲存方式 | 儲存全部元素 | 儲存非零元素與標頭節點 |
| 空間複雜度 | O(rc) | O(k+max(r,c)) |
| 矩陣加法 | O(rc) | O(m+n+p) |
| 矩陣減法 | O(rc) | O(m+n+p) |
| 矩陣乘法 | O(rcd) | O(rd+dm+rn+r+c+d) |
| 矩陣轉置 | O(rc) | O(k+p) |
| 記憶體管理 | 使用陣列空間 | 使用 Available List 回收節點 |

當矩陣中有大量數值為 0 的元素時，使用稀疏矩陣的方式可以減少不必要的儲存空間與部分運算，但每個鏈結串列節點仍需要額外的指標空間。

## 4.程式測試

以以下兩組矩陣作為測試範例。

矩陣 A：

```text
3 3 3
0 1 3
1 1 3
2 1 4
```

矩陣 B：

```text
3 3 3
0 0 1
1 1 2
2 2 3
```

### 輸入格式

第一行：

```text
rows cols terms
```

後續每一行：

```text
row col value
```

矩陣座標從 0 開始。

### 矩陣內容

矩陣 A：

```text
0 3 0
0 3 0
0 4 0
```

矩陣 B：

```text
1 0 0
0 2 0
0 0 3
```

### 程式操作選單

```text
1. (A + B)
2. (A - B)
3. (A * B)
4. Transpose
5. Show A and B
0. Exit
Choose:
```

| 選單 | 結果 |
|---|---|
| Input | 輸入矩陣 A 與矩陣 B |
| | ![程式執行畫面](image/input.png) |
| 1 | 輸入 1 計算矩陣加法 |
| | ![程式執行畫面](image/1.png) |
| 2 | 輸入 2 計算矩陣減法 |
| | ![程式執行畫面](image/2.png) |
| 3 | 輸入 3 計算矩陣乘法 |
| | ![程式執行畫面](image/3.png) |
| 4 | 輸入 4 後選擇 1，將矩陣 A 轉置 |
| | ![程式執行畫面](image/4-1.png) |
| 4 | 輸入 4 後選擇 2，將矩陣 B 轉置 |
| | ![程式執行畫面](image/4-2.png) |
| 5 | 輸入 5 顯示矩陣 A 與矩陣 B |
| | ![程式執行畫面](image/5.png) |
| 0 | 輸入 0 結束程式 |
| | ![程式執行畫面](image/0.png) |

### 矩陣加法 (A+B)

預期輸出：

```text
1 3 0
0 5 0
0 4 3
```

### 矩陣減法 (A-B)

預期輸出：

```text
-1 3 0
0 1 0
0 4 -3
```

### 矩陣乘法 (A*B)

預期輸出：

```text
0 6 0
0 6 0
0 8 0
```

### 矩陣 A 轉置

預期輸出：

```text
0 0 0
3 3 4
0 0 0
```

### 矩陣 B 轉置

預期輸出：

```text
1 0 0
0 2 0
0 0 3
```

### 顯示矩陣 A 與 B

預期輸出：

```text
Matrix A:
0 3 0
0 3 0
0 4 0

Matrix B:
1 0 0
0 2 0
0 0 3
```

## 5.程式改善

### 1. 改善矩陣加法與減法

目前程式會使用 ExtractTriples() 將鏈結串列中的非零元素轉換成 vector，再進行比較與運算。

未來可以直接透過 right 指標走訪兩個矩陣中的資料節點，在不使用額外 vector 的情況下完成加法及減法，減少暫存空間。

### 2. 改善矩陣乘法

目前矩陣乘法需要逐一比較矩陣 A 的每一橫列與矩陣 B 的每一直行。

未來可以先判斷橫列或直行是否存在非零元素，若沒有非零元素則直接跳過，以減少不必要的迴圈與比較次數。

### 3. 增加輸入錯誤檢查

目前程式尚未完整檢查輸入資料是否正確。

未來可以增加以下判斷：

- 矩陣大小是否為負數。
- 輸入項數是否正確。
- row 與 col 是否超出矩陣範圍。
- 使用者是否輸入非數字資料。
- 是否存在重複的矩陣座標。

透過以上檢查，可以避免因為錯誤的輸入資料造成程式執行錯誤。

### 4. 改善重複座標問題

目前若使用者輸入相同位置的矩陣元素，程式可能會建立重複的資料節點。

未來可以在建立鏈結串列前，先將相同位置的元素合併，若相加後的數值為 0，則不需要建立節點。

### 5. 改善記憶體管理

目前程式透過 Available List 回收不再使用的節點，並在建立新節點時優先重複利用。

但是程式結束前尚未釋放 Available List 中的所有節點。

未來可以增加釋放 Available List 的函式，在所有 Matrix 物件完成解構後，使用 delete 逐一釋放回收串列中的節點，使記憶體管理更加完整。

### 6. 增加鏈結串列顯示功能

目前程式只能顯示完整的二維矩陣。

未來可以增加 DisplayList() 函式，分別顯示 right 與 down 指標的連接方式，讓使用者更加了解十字環狀鏈結串列的資料儲存結構。

## 心得

透過這次稀疏矩陣的程式作業，我學會了如何使用 C++ 的類別、指標與十字環狀鏈結串列來處理矩陣運算。與一般使用二維陣列儲存矩陣的方式不同，稀疏矩陣只需要儲存非零元素，因此當矩陣中有大量數值為 0 的元素時，可以減少不必要的記憶體空間使用。

在實作過程中，我使用 right 與 down 兩個指標，分別連接同一橫列與同一直行中的非零元素。相較於之前多項式作業所使用的單向環狀鏈結串列，這次需要同時管理兩個方向的指標，因此在建立節點與連接串列時，需要更加注意指標之間的關係。

在矩陣加法與減法的部分，我學會了如何透過比較元素的位置來合併矩陣資料。矩陣乘法則需要先將矩陣 B 進行轉置，再比較兩個矩陣中對應的非零元素，將乘積累加後建立結果矩陣。

矩陣轉置的部分讓我更加了解 right 與 down 指標的用途，透過交換 row 與 col 的位置，即可建立轉置後的新矩陣。

另外，透過 Available List 的實作，我了解到如何回收與重複利用已經不再使用的節點，減少重複配置記憶體的次數。

這次作業讓我對鏈結串列、指標操作、運算子多載、複製建構子、解構子及記憶體管理有更深入的認識，也了解到選擇適合的資料結構，可以改善程式的運算效率與空間使用。
