#include <iostream>
#include <cmath>
using namespace std;

// 定義多項式的每一項 (係數 coef 與指數 exp)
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

// 刪除指定索引節點實作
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

// 指定索引插入節點實作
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

// 尾端插入節點實作
template<class T>
void Chain<T>::InsertBack(const T& theElement) {
    ChainNode<T>* last = header;
    while (last->link != header) {
        last = last->link;
    }
    last->link = GetNode(theElement, header);
}

// 顯示串列內容實作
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
// 主程式選單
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