**41436107**

作業三：Polynomial but Circular Linked List

---

**題目說明**

本次作業使用 C++ 實作一元多項式，將作業二的動態陣列改為具有Header Node的環狀鏈結串列（Circular Linked List）。每項包含整數係數 coef、非負整數指數 exp，以及下一節點的連結，並依指數由大到小排列。

**ChainNode：儲存 data 與 link，使用 Template 支援不同資料型別。**
**Chain：管理 header、last 與 count。空串列的頭節點指向自己，非空串列的尾節點指回頭節點。**
**ChainIterator：透過運算子多載走訪節點。**
**Polynomial：使用 Chain<T> 儲存非零項，實作輸入、輸出、複製、指派、解構、加減乘及求值。**


**程式實作**

```cpp
#include <iostream>
using namespace std;

template<class T> class Chain;
template<class T> class ChainIterator;

// ChainNode實作
template<class T>
class ChainNode {
    friend class Chain<T>;
    friend class ChainIterator<T>;
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode(const T& value = T(), ChainNode<T>* next = 0)
        :data(value), link(next) {}
};

// Chain實作
template<class T>
class Chain {
private:
    typedef ChainNode<T> Node;
    Node* header;
    Node* last;
    int count;
    
public:
    typedef ChainIterator<T> iterator;
	Chain() : header(new Node()), last(header), count(0) {
		
    	header->link = header;
    
	}
	
    Chain(const Chain& other)
    : header(new Node()), last(header), count(0) {

    header->link = header;

    for (ChainIterator<T> i = other.Begin(); i != other.End(); ++i) 
        PushBack(*i);
        
	}

    
    Chain& operator=(const Chain& other) {
        if (this != &other) {
        	
            Clear();
            for (ChainIterator<T> i = other.Begin(); i != other.End(); ++i)
                PushBack(*i);
                
        }
        return *this;
    }
    
	~Chain(){ //Chain解構子
    Clear();
    delete header;
	}	
    
    void Clear() {
    	
    while (header->link != header) {
    	
        Node* p = header->link;
        header->link = p->link;
        delete p;
        
    }

    last = header;
    count = 0;
    
}
    
    void PushBack(const T& value) {
    	
    Node* p = new Node(value);
    p->link = header;
    last->link = p;
    last = p;
    ++count;
    
	}
    
    int Size() const { 
		return count;
	}
    iterator Begin() const {	
		return iterator(header->link);
	}
    iterator End() const { 
		return iterator(header); 
	}
    
};



// ChainIterator實作
template<class T>
class ChainIterator {
	
private:
    const ChainNode<T>* current;
    
public:
	
    ChainIterator(const ChainNode<T>* p = 0) {
    	current = p;
	}
	
    const T& operator*() const { 
		return current->data; 
	}
	
    const T* operator->() const {
		return &current->data; 
	}
	
    ChainIterator& operator++() {
		current = current->link; return *this; 
	}
	
    bool operator!=(const ChainIterator& b) const {
        return current != b.current;
    }
    
};

struct Term {
    int coef;
    int exp;
}; 

// 多項式
template<class T>
class Polynomial {
	
private:
    Chain<T> terms;
    void newTerm(int coef, int exp) {
        if (coef != 0) {
            T term;
            term.coef = coef;
            term.exp = exp;
            terms.PushBack(term);
        }
    }
    
public:
	
    Polynomial() {}
    Polynomial(const Polynomial& a) : terms(a.terms) {}
    Polynomial& operator=(const Polynomial& a) {
        if (this != &a) terms = a.terms;
        return *this;
    }
    
    ~Polynomial() {}//多項式解構子
    
    
    //加法
    Polynomial operator+(const Polynomial& b) const {
    	
        Polynomial c;
        ChainIterator<T> aPos = terms.Begin();
        ChainIterator<T> bPos = b.terms.Begin();
        
        while (aPos != terms.End() && bPos != b.terms.End()) {
        	
            if (aPos->exp == bPos->exp) {
                c.newTerm(aPos->coef + bPos->coef, aPos->exp);
                ++aPos; 
				++bPos;
            } 
			else if (aPos->exp > bPos->exp) {
                c.newTerm(aPos->coef, aPos->exp); 
				++aPos;
            } 
			else {
                c.newTerm(bPos->coef, bPos->exp); 
				++bPos;
            }
        }
        
        for (; aPos != terms.End(); ++aPos)
            c.newTerm(aPos->coef, aPos->exp);
            
        for (; bPos != b.terms.End(); ++bPos)
            c.newTerm(bPos->coef, bPos->exp);
        return c;
        
    }
    
    
    //減法
    Polynomial operator-(const Polynomial& b) const {
    	
        Polynomial c;
        ChainIterator<T> aPos = terms.Begin();
        ChainIterator<T> bPos = b.terms.Begin();
        
        while (aPos != terms.End() && bPos != b.terms.End()) {
        	
            if (aPos->exp == bPos->exp) {
                c.newTerm(aPos->coef - bPos->coef, aPos->exp);
                ++aPos; ++bPos;
            } 
			else if (aPos->exp > bPos->exp) {
                c.newTerm(aPos->coef, aPos->exp); ++aPos;
            } 
			else {
                c.newTerm(-bPos->coef, bPos->exp); ++bPos;
            }
            
        }
        
        for (; aPos != terms.End(); ++aPos)
            c.newTerm(aPos->coef, aPos->exp);
            
        for (; bPos != b.terms.End(); ++bPos)
            c.newTerm(-bPos->coef, bPos->exp);
        return c;
        
    }
    
    
    //­乘法
    Polynomial operator*(const Polynomial& b) const {
        Polynomial c;
        for (ChainIterator<T> i = terms.Begin(); i != terms.End(); ++i) {
            Polynomial temp;
            for (ChainIterator<T> j = b.terms.Begin(); j != b.terms.End(); ++j)
                temp.newTerm(i->coef * j->coef, i->exp + j->exp);
            c = c + temp;
        }
        return c;
    }
	
	//代入X
    float Evaluate(float x) const {
    float sum = 0;

    for (ChainIterator<T> i = terms.Begin();i != terms.End(); ++i) {

        float termVal = 1;

        for (int j = 0; j < i->exp; j++) {
            termVal *= x;
        }

        sum += i->coef * termVal;
    }

    return sum;
}


    
    friend istream& operator>>(istream& is, Polynomial& p) {
    	
    int n;
	if (!(is >> n))
    return is;

    if (n < 0) {
        cout << "項數不小於0\n";
        return is;
    }

    Polynomial temp;
    int previous = 0;

    for (int i = 0; i < n; ++i) {
    	
        int coef, exp;

        if (!(is >> coef >> exp))
            return is;

        if (exp < 0) {
            cout << "指數不小於0\n";
            return is;
        }

        if (i > 0 && exp >= previous) {
            cout << "指數須從大到小排列\n";
            return is;
        }

        temp.newTerm(coef, exp);
        previous = exp;
        
    }

    p = temp;
    return is;
    
}

    friend ostream& operator<<(ostream& os, const Polynomial& p) {
    	
        os << p.terms.Size();
        for (ChainIterator<T> i = p.terms.Begin(); i != p.terms.End(); ++i)
            os << ' ' << i->coef << ' ' << i->exp;
        return os;
        
    }
    
};

int main() {
	
    Polynomial<Term> A, B;
    cout << "輸入格式：項數 係數1 指數1 係數2 指數2 ...\n";
    cout << "指數必須為非負整數，且由大到小排列。\n";
    
    cout << "=== 輸入多項式 A ===\n";
    
    if (!(cin >> A)) { 
		cerr << "輸入格式錯誤\n"; return 1; 
	}
	
    cout << "=== 輸入多項式 B ===\n";
    
    if (!(cin >> B)) {
		cerr << "輸入格式錯誤\n"; return 1; 
	}
	
    int choice;
    do
	{
		
        cout << "\n======= Polynomial 選單 =======\n"
             << "1. 顯示多項式 A 與 B\n"
             << "2. 計算 A + B\n"
             << "3. ­計算 A * B\n"
             << "4. 計算 A(x)\n"
             << "5. 計算 B(x)\n"
             << "6. 計算 A - B\n"
             << "0. 離開\n請選擇操作: ";
        if (!(cin >> choice)) return 1;
        switch (choice) {
        	
        case 1: cout << "A = " << A << "\nB = " << B << '\n'; break;
        case 2: cout << "A + B = " << A + B << '\n'; break;
        case 3: cout << "A * B = " << A * B << '\n'; break;
        case 4: {
            float x;
            cout << "請輸入 x 的值: ";
            if (!(cin >> x)) return 1;
            cout << "A(" << x << ") = " << A.Evaluate(x) << '\n';
            break;
        }
        case 5: {
            float x;
            cout << "請輸入 x 的值: ";
            if (!(cin >> x)) return 1;
            cout << "B(" << x << ") = " << B.Evaluate(x) << '\n';
            break;
        }
        case 6: cout << "A - B = " << A - B << '\n'; break;
        case 0: cout << "程式結束。\n"; break;
        default: cout << "無效選項，請重新輸入！\n";
        
        }
        
    } while (choice != 0);
    
    return 0;
    
}
```

**效能分析**

設 A 有 m 項、B 有 n 項，最大指數為 E。

| 函式 | 時間複雜度 | 說明 |
|---|---|---|
| PushBack() | O(1) | 直接新增尾端節點 |
| Clear() | O(m+1) | 逐一刪除節點 |
| 複製建構子 | O(m+1) | 逐一複製節點 |
| operator+、operator- | O(m+n+1) | 同時走訪兩串列 |
| operator* | O(m²n+m+1) | 相乘並反覆累加的最壞情況 |
| Evaluate() | O(m(E+1)+1) | 逐項計算次方 |
| operator>> | O(m+1) | 讀取並建立節點（初始為空） |
| operator<< | O(m+1) | 逐項輸出 |

空間複雜度：多項式儲存 O(m+1)，加減法 O(m+n+1)，乘法 O(mn+1)，求值額外空間 O(1)。鏈結串列不需預留陣列容量，但每個節點需要額外的連結指標。

| 比較項目 | 作業二 | 作業三 |
|---|---|---|
| 資料結構 | 動態陣列 | 環狀鏈結串列 |
| 資料存取 | 陣列索引 | Iterator |
| 新增項目 | 必要時擴容 | 建立節點 |
| 容量管理 | capacity | 不需要 |
| 記憶體釋放 | delete[] | 逐一 delete |
| 加法 | Add() | operator+ |
| 減法 | 未實作 | operator- |
| 乘法 | Mult() | operator* |
| 求值 | Eval() | Evaluate() |

**測試與驗證**

基本功能
![1](1.png)
輸入 A：`3 3 4 2 2 -5 0`（3x⁴ + 2x² − 5）
輸入 B：`3 2 3 -2 2 4 0`（2x³ − 2x² + 4）

![2](2.png)
加A + B = 3x⁴ + 2x³ - 1
乘A * B = 6x⁷ - 6x⁶ + 4x⁵ + 8x⁴ - 10x³ + 18x² - 20
減A - B = 3x⁴ - 2x³ + 4x² - 9


![3](3.png)
代入 2


**心得**

這次延續作業二的多項式運算，從動態陣列改為鏈結串列。
原本使用索引取得係數與指數，本次改用 Iterator、加法與乘法改為運算子多載，並新增減法。
雖然多項式的基本運算原理沒有改變，但資料存取、節點走訪與記憶體管理需要理解更多概念。
透過本次作業，認識到不同資料結構的選擇會影響程式的實作方式與效率。
