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
    
    
    //乘法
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
             << "3. 計算 A * B\n"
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
