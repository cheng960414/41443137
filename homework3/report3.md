# 41443137
# Homework 3 -Polynomial Operations Using Circular Linked List

本次作業主要實作多項式的基本運算，包含多項式的輸入、輸出、加法、減法、乘法以及代入數值求值。為了管理多項式中的各項資料，使用 C++ 的 Circular Linked List（環狀鏈結串列）儲存每一項的係數與指數。

## 1.解題想法（How to do?）

建立資料結構： 使用 Term 儲存係數與指數，並透過 ChainNode 建立鏈結串列節點。

輸入多項式： 讀取項數、係數與指數，將資料依序加入串列。

多項式加法： 使用兩個 Iterator 同時走訪 P1 與 P2，比較指數大小。指數相同時將係數相加，指數不同時先將指數較大的項目加入結果。

多項式減法： 與加法類似，指數相同時將係數相減，若 P2 的指數較大，則將該項係數取負數後加入結果。

多項式乘法： 使用兩層迴圈，讓 P1 的每一項與 P2 的每一項相乘，係數相乘、指數相加，再透過多項式加法合併相同指數的項目。

多項式求值： 使用 Evaluate(x) 將輸入的 x 值代入每一項，計算各項結果並累加。

記憶體管理： 使用 Available List 儲存已經不再使用的節點，在需要新增節點時優先重複利用，減少記憶體配置。

|   |
|---| 
| 串列的存放圖                 |
|![](image/list-1.jpg)        |
______

主要運算方式如下：

輸入： 讀取多項式的項數，以及每一項的係數與指數。

加法： 比較兩個多項式的指數，指數相同時將係數相加。

減法： 比較指數，指數相同時將係數相減。

乘法： 將兩個多項式的每一項互相相乘，係數相乘、指數相加，再將結果合併。

求值： 將指定的 x 值代入多項式，計算最後的數值。

## 2. 實作程式
```cpp
#include <iostream>
#include <cmath>
using namespace std;

struct Term {
    int coef;
    int exp;
    Term(int c = 0, int e = 0) : coef(c), exp(e) {}
    bool operator!=(const Term& rhs) const {
        return coef != rhs.coef || exp != rhs.exp;
    }
};

template<class T> class Chain;
template<class T> class ChainIterator;
template<class T> class Polynomial;

template<class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
    friend class Polynomial<T>;
public:
    ChainNode() {
        link = 0;
    }
    ChainNode(const T& data) {
        link = 0;
        this->data = data;
    }
    ChainNode(const T& data, ChainNode<T>* link) {
        this->link = link;
        this->data = data;
    }
private:
    T data;
    ChainNode<T>* link;
};

template<class T>
class ChainIterator {
private:
    ChainNode<T>* current;
public:
    ChainIterator(ChainNode<T>* startNode = nullptr) : current(startNode) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &current->data; }

    ChainIterator& operator++() {
        current = current->link;
        return *this;
    }

    ChainIterator operator++(int) {
        ChainIterator old = *this;
        current = current->link;
        return old;
    }

    bool operator!=(const ChainIterator right) const {
        return current != right.current;
    }

    bool operator==(const ChainIterator right) const {
        return current == right.current;
    }
};

template<class T>
class Chain {
    friend class Polynomial<T>;
public:
    typedef ChainIterator<T> iterator;

    Chain() {
        header = GetNode();     
        header->link = header; 
    }
    ~Chain();

    bool IsEmpty() const { return header->link == header; }
    int IndexOf(const T& theElement) const;
    void Delete(int theIndex);
    void Insert(int theIndex, const T& theElement);
    void InsertBack(const T& theElement);
    void Display() const;
    iterator Begin() const { return iterator(header->link); }
    iterator End() const { return iterator(header); }

    static ChainNode<T>* GetNode(const T& data = T(), ChainNode<T>* link = nullptr);
    static void RetNode(ChainNode<T>*& x);
    void ClearToAvailableList();

private:
    ChainNode<T>* header;        
    static ChainNode<T>* av;     
};

template<class T>
ChainNode<T>* Chain<T>::av = nullptr;

template<class T>
ChainNode<T>* Chain<T>::GetNode(const T& data, ChainNode<T>* link) {
    ChainNode<T>* x;
    if (av != nullptr) {
        x = av;
        av = av->link;
        x->data = data;
        x->link = link;
    }
    else {
        x = new ChainNode<T>(data, link);
    }
    return x;
}
template<class T>
void Chain<T>::RetNode(ChainNode<T>*& x) {
    if (x != nullptr) {
        x->link = av;
        av = x;
        x = nullptr;
    }
}
template<class T>
void Chain<T>::ClearToAvailableList() {
    if (header != nullptr && header->link != header) {
        ChainNode<T>* last = header->link;
        while (last->link != header) {
            last = last->link;
        }
        last->link = av;
        av = header->link;
        header->link = header;
    }
}
template<class T>
Chain<T>::~Chain() {
    ClearToAvailableList();
    RetNode(header);
}
template<class T>
int Chain<T>::IndexOf(const T& theElement) const {
    ChainNode<T>* currentNode = header->link;
    int index = 0;
    while (currentNode != header && currentNode->data != theElement) {
        currentNode = currentNode->link;
        index++;
    }
    if (currentNode == header)
        return -1;
    else
        return index;
}

template<class T>
void Chain<T>::Delete(int theIndex) {
    if (IsEmpty())
        throw "Cannot delete from empty chain";

    ChainNode<T>* p = header;
    for (int i = 0; i < theIndex; i++) {
        p = p->link;
        if (p == header)
            throw "Delete element does not exist";
    }
    if (p->link == header)
        throw "Delete element does not exist";

    ChainNode<T>* deleteNode = p->link;
    p->link = deleteNode->link;
    RetNode(deleteNode);
}

template<class T>
void Chain<T>::Insert(int theIndex, const T& theElement) {
    if (theIndex < 0)
        throw "Bad insert index";

    ChainNode<T>* p = header;
    for (int i = 0; i < theIndex; i++) {
        p = p->link;
        if (p == header)
            throw "Bad insert index";
    }
    p->link = GetNode(theElement, p->link);
}

template<class T>
void Chain<T>::InsertBack(const T& theElement) {
    ChainNode<T>* last = header;
    while (last->link != header) {
        last = last->link;
    }
    last->link = GetNode(theElement, header);
}

template<class T>
void Chain<T>::Display() const {
    ChainNode<T>* current = header->link;
    while (current != header) {
        cout << current->data << " -> ";
        current = current->link;
    }
    cout << "HEADER" << endl;
}
template<class T = Term>
class Polynomial {
private:
    Chain<Term> poly;

    void InitHeader() {
        poly.header->data = Term(0, -1); 
    }

public:
    Polynomial() {
        InitHeader();
    }
    Polynomial(const Polynomial& a) {
        InitHeader();
        for (Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            poly.InsertBack(*it);
        }
    }
    const Polynomial& operator=(const Polynomial& a) {
        if (this != &a) {
            poly.ClearToAvailableList();
            for (Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
                poly.InsertBack(*it);
            }
        }
        return *this;
    }
    ~Polynomial() {}
    friend istream& operator>>(istream& is, Polynomial& x) {
        x.poly.ClearToAvailableList();
        int n;
        if (!(is >> n)) return is;
        for (int i = 0; i < n; i++) {
            int c, e;
            is >> c >> e;
            if (c != 0) {
                x.poly.InsertBack(Term(c, e));
            }
        }
        return is;
    }
    friend ostream& operator<<(ostream& os, const Polynomial& x) {
        int count = 0;
        for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
            count++;
        }
        os << count;
        for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
            os << " " << it->coef << " " << it->exp;
        }
        return os;
    }
    Polynomial operator+(const Polynomial& b) const {
        Polynomial c;
        Chain<Term>::iterator aIt = poly.Begin();
        Chain<Term>::iterator bIt = b.poly.Begin();

        while (aIt != poly.End() && bIt != b.poly.End()) {
            if (aIt->exp == bIt->exp) {
                int sum = aIt->coef + bIt->coef;
                if (sum != 0) c.poly.InsertBack(Term(sum, aIt->exp));
                ++aIt;
                ++bIt;
            }
            else if (aIt->exp > bIt->exp) {
                c.poly.InsertBack(*aIt);
                ++aIt;
            }
            else {
                c.poly.InsertBack(*bIt);
                ++bIt;
            }
        }
        while (aIt != poly.End()) {
            c.poly.InsertBack(*aIt);
            ++aIt;
        }
        while (bIt != b.poly.End()) {
            c.poly.InsertBack(*bIt);
            ++bIt;
        }
        return c;
    }
    Polynomial operator-(const Polynomial& b) const {
        Polynomial c;
        Chain<Term>::iterator aIt = poly.Begin();
        Chain<Term>::iterator bIt = b.poly.Begin();

        while (aIt != poly.End() && bIt != b.poly.End()) {
            if (aIt->exp == bIt->exp) {
                int diff = aIt->coef - bIt->coef;
                if (diff != 0) c.poly.InsertBack(Term(diff, aIt->exp));
                ++aIt;
                ++bIt;
            }
            else if (aIt->exp > bIt->exp) {
                c.poly.InsertBack(*aIt);
                ++aIt;
            }
            else {
                c.poly.InsertBack(Term(-bIt->coef, bIt->exp));
                ++bIt;
            }
        }
        while (aIt != poly.End()) {
            c.poly.InsertBack(*aIt);
            ++aIt;
        }
        while (bIt != b.poly.End()) {
            c.poly.InsertBack(Term(-bIt->coef, bIt->exp));
            ++bIt;
        }
        return c;
    }
    Polynomial operator*(const Polynomial& b) const {
        Polynomial result;
        for (Chain<Term>::iterator aIt = poly.Begin(); aIt != poly.End(); ++aIt) {
            Polynomial temp;
            for (Chain<Term>::iterator bIt = b.poly.Begin(); bIt != b.poly.End(); ++bIt) {
                int newCoef = aIt->coef * bIt->coef;
                int newExp = aIt->exp + bIt->exp;
                if (newCoef != 0) {
                    temp.poly.InsertBack(Term(newCoef, newExp));
                }
            }
            result = result + temp;
        }
        return result;
    }
    float Evaluate(float x) const {
        float sum = 0.0f;
        for (Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            sum += it->coef * pow(x, it->exp);
        }
        return sum;
    }
};
void show() {
    cout << "1. 輸入兩個多項式 P1 與 P2" << endl;
    cout << "2. 顯示 P1 與 P2和複製" << endl;
    cout << "3. 多項式相加" << endl;
    cout << "4. 多項式相減" << endl;
    cout << "5. 多項式相乘" << endl;
    cout << "6. 代入 x 求值 Evaluate(x)" << endl;
    cout << "0. Exit" << endl;
    cout << "選擇: ";
}

int main() {
    Polynomial<> p1, p2;
    int n;
    float x;

    show();
    while (cin >> n && n != 0) {
        switch (n) {
        case 1:
            cout << "請輸入 P1 (格式: 項數 係數1 指數1 ...): ";
            cin >> p1;
            cout << "請輸入 P2 (格式: 項數 係數1 指數1 ...): ";
            cin >> p2;
            cout << "Input successful" << endl << endl;
            break;
        case 2: {
            Polynomial<> pCopy(p1);
            Polynomial<> pAssign;
            pAssign = p2;
            cout << "P1 = " << p1 << endl;
            cout << "P2 = " << p2 << endl;
            cout << "P1 = " << pCopy << endl;
            cout << "P2 = " << pAssign << endl << endl;
            break;
        }
        case 3:
            cout << "P1 + P2 = " << (p1 + p2) << endl << endl;
            break;
        case 4:
            cout << "P1 - P2 = " << (p1 - p2) << endl << endl;
            break;
        case 5:
            cout << "P1 * P2 = " << (p1 * p2) << endl << endl;
            break;
        case 6:
            cout << "請輸入要代入的 x 值: ";
            cin >> x;
            cout << "P1(" << x << ") = " << p1.Evaluate(x) << endl;
            cout << "P2(" << x << ") = " << p2.Evaluate(x) << endl << endl;
            break;
        }
        show();
    }
    return 0;
}
```


## 3. 時間複雜度及空間複雜度

### 3.1 時間複雜度

假設：
- `m`：第一個多項式 P1 的項數
- `n`：第二個多項式 P2 的項數
- `k`：單一多項式的項數

| 功能 | 時間複雜度 | 說明 |
|---|---|---|
| 輸入多項式 | O(k²) | 使用 InsertBack 新增資料，每次都需要尋找串列尾端 |
| 顯示多項式 | O(k) | 逐項走訪鏈結串列並輸出資料 |
| 多項式加法 | O((m+n)²) | 比較兩個多項式的指數，並將結果新增至串列 |
| 多項式減法 | O((m+n)²) | 與加法相似，逐項比較指數並新增結果 |
| 多項式乘法 | O(m²n) | 使用雙層迴圈計算各項乘積，再透過加法合併 |
| 多項式求值 | O(k) | 逐項計算係數乘上 x 的指數次方 |
| 複製建構子 | O(k²) | 逐項複製資料，新增節點時需要尋找尾端 |
| 指派運算子 | O(k²) | 清除原本資料後，逐項複製到新的多項式 |

### 3.2 空間複雜度

| 功能 | 空間複雜度 | 說明 |
|---|---|---|
| 輸入多項式 | O(k) | 需要配置 k 個節點儲存資料 |
| 顯示多項式 | O(1) | 只使用迭代器逐項讀取資料 |
| 多項式加法 | O(m+n) | 最多需要儲存兩個多項式合併後的項數 |
| 多項式減法 | O(m+n) | 最多需要儲存兩個多項式相減後的項數 |
| 多項式乘法 | O(mn) | 最多可能產生 m × n 個乘積項 |
| 多項式求值 | O(1) | 只使用變數累加計算結果 |
| 複製建構子 | O(k) | 需要建立一份新的多項式資料 |
| 指派運算子 | O(k) | 需要配置空間儲存複製後的資料 |

### 3.3 複雜度分析

本程式使用環狀鏈結串列（Circular Linked List）儲存多項式，
並透過迭代器（Iterator）進行資料走訪。

在加法與減法中，會比較兩個多項式的指數，
依照指數大小合併資料，並將結果存入新的多項式。

乘法則使用雙層迴圈，將兩個多項式的每一項互相相乘，
再透過多項式加法合併相同指數的項目。

另外，程式使用 Available List 回收已刪除的節點，
讓後續新增節點時可以重複利用記憶體空間。

## 4.程式測試

已以下兩參數作範例

P1 = 3 3 2 2 1 1 0

P2 = 2 1 2 1 0

| 選單 | 結果 |
|---|---|
| 1 |輸入測資: 先輸入P1，再輸入P2|             |
|   | ![程式執行畫面](image/1.png)|
| 2 | 輸入2顯示兩個多項式及複製 |
|    |![程式執行畫面](image/2.png)|
| 3 | 輸入3計算多項式加法 |
|    |![程式執行畫面](image/3.png)|
| 4 | 輸入4計算多項式減法 |
|    |![程式執行畫面](image/4.png)|
| 5 | 輸入5計算多項式乘法 |
|    |![程式執行畫面](image/5.png)|
| 6 | 輸入6帶入x算值 |
|    |![程式執行畫面](image/6-1.png)![程式執行畫面](image/6-2.png)|
| 0 | 輸入0結束程式 |
|    |![程式執行畫面](image/0.png)|\

特殊情況測試

| 選單 | 結果 |
|---|---|
|   | 負係數測試，零係數測試        |
|   |![程式執行畫面](images/6.png) |

## 程式改善
第一行的 3 代表接下來需要輸入三個項目，對使用者來說比較不方便。如果想要增加或減少項目數量，也需要重新輸入項目數量。

改善方向：

未來可以修改 Readinput() 函式，讓使用者不需要事先輸入項目數量，而是直接輸入係數與指數，並使用特定結束符號（例如輸入 0 0）代表輸入完成。

## 心得
透過這次多項式加法與乘法的程式作業，我學會了如何用 C++ 的類別、動態陣列與迴圈來解決數學問題。
在實作過程中，我發現多項式不需要用固定大小的陣列，改用動態記憶體配置能讓程式彈性調整空間。加法的部分讓我弄懂怎麼比對指數並合併同類項；乘法則是運用分配律，把複雜運算拆解成簡單步驟來處理。
此外，我也體會到時間與空間複雜度的重要性。雖然程式能算出正確答案，但乘法因為要重複相乘與合併，資料量一大就比較吃效能。
未來如果要做改進，我會想加入自動排序、減少重複項目，並優化記憶體管理。我也會多測試負係數、零係數或常數項等極端情況。這次實作讓我把數學概念順利轉換成演算法，也學到如何透過測試來優化程式


