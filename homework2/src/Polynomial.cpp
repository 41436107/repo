#include <iostream>
#include <algorithm>

using namespace std;

class Polynomial; 

class Term {
    friend class Polynomial;
    friend ostream& operator<<(ostream& os, const Polynomial& p);
private:
    float coef; // 係數
    int exp;    // 指數
};

// 多項式類別
class Polynomial {
    // 運算子重載宣告
    friend ostream& operator<<(ostream& os, const Polynomial& p);
    friend istream& operator>>(istream& is, Polynomial& p);

private:
    Term *termArray; // 儲存非零項的動態陣列
    int capacity;    // 陣列容量
    int terms;       // 目前非零項數量

public:
    Polynomial();
    ~Polynomial();
    
    // 複製建構子與指定運算子 (Rule of Three)
    Polynomial(const Polynomial &p);
    Polynomial& operator=(const Polynomial &p);

    void newTerm(const float theCoef, const int theExp);
    Polynomial Add(Polynomial poly);
    Polynomial Mult(Polynomial poly);
    float Eval(float f);
};

// 建構子
Polynomial::Polynomial() : capacity(2), terms(0) {
    termArray = new Term[capacity];
}

// 解構子
Polynomial::~Polynomial() {
    delete[] termArray;
}

// 複製建構子
Polynomial::Polynomial(const Polynomial &p) {
    capacity = p.capacity;
    terms = p.terms;
    termArray = new Term[capacity];
    copy(p.termArray, p.termArray + terms, termArray);
}

// 指定運算子
Polynomial& Polynomial::operator=(const Polynomial &p) {
    if (this == &p) return *this;
    delete[] termArray;
    capacity = p.capacity;
    terms = p.terms;
    termArray = new Term[capacity];
    copy(p.termArray, p.termArray + terms, termArray);
    return *this;
}

// 新增非零項
void Polynomial::newTerm(const float theCoef, const int theExp) {
    if (theCoef == 0) return;
    if (terms == capacity) {
        capacity *= 2;
        Term *temp = new Term[capacity];
        copy(termArray, termArray + terms, temp);
        delete[] termArray;
        termArray = temp;
    }
    termArray[terms].coef = theCoef;
    termArray[terms++].exp = theExp;
}

// 多項式加法
Polynomial Polynomial::Add(Polynomial poly) {
    Polynomial c;
    int aPos = 0, bPos = 0;
    while ((aPos < terms) && (bPos < poly.terms)) {
        if (termArray[aPos].exp == poly.termArray[bPos].exp) {
            float t = termArray[aPos].coef + poly.termArray[bPos].coef;
            if (t != 0) c.newTerm(t, termArray[aPos].exp);
            aPos++; bPos++;
        }
        else if (termArray[aPos].exp < poly.termArray[bPos].exp) {
            c.newTerm(poly.termArray[bPos].coef, poly.termArray[bPos].exp);
            bPos++;
        }
        else {
            c.newTerm(termArray[aPos].coef, termArray[aPos].exp);
            aPos++;
        }
    }
    // 複製剩餘項
    for (; aPos < terms; aPos++)
        c.newTerm(termArray[aPos].coef, termArray[aPos].exp);
    for (; bPos < poly.terms; bPos++)
        c.newTerm(poly.termArray[bPos].coef, poly.termArray[bPos].exp);
    return c;
}

// 多項式乘法
Polynomial Polynomial::Mult(Polynomial poly) {
    Polynomial c;
    for (int i = 0; i < terms; i++) {
        Polynomial temp;
        for (int j = 0; j < poly.terms; j++) {
            temp.newTerm(termArray[i].coef * poly.termArray[j].coef, 
                         termArray[i].exp + poly.termArray[j].exp);
        }
        c = c.Add(temp);
    }
    return c;
}

// 多項式代入X
float Polynomial::Eval(float f) {
    float sum = 0;
    for (int i = 0; i < terms; i++) {
        float termVal = 1;
        for (int j = 0; j < termArray[i].exp; j++) {
            termVal *= f;
        }
        sum += termArray[i].coef * termVal;
    }
    return sum;
}

// 重載 <<
ostream& operator<<(ostream& os, const Polynomial& p) {
    if (p.terms == 0) {
        os << "0";
        return os;
    }
    for (int i = 0; i < p.terms; i++) {
        if (i > 0 && p.termArray[i].coef > 0) {
            os << " + ";
        } else if (i > 0 && p.termArray[i].coef < 0) {
            os << " "; // 負號由係數本身印出
        }
        
        if (p.termArray[i].exp == 0) {
            os << p.termArray[i].coef;
        } else {
            os << p.termArray[i].coef << "x^" << p.termArray[i].exp;
        }
    }
    return os;
}

// 重載 >>
istream& operator>>(istream& is, Polynomial& p) {
    int numTerms;
    cout << "輸入非零項數量: ";
    is >> numTerms;
    for (int i = 0; i < numTerms; i++) {
        float coef;
        int exp;
        cout << "  第 " << i + 1 << " 項 (係數 指數): ";
        is >> coef >> exp;
        p.newTerm(coef, exp);
    }
    return is;
}

int main() {
    Polynomial A, B;
    cout << "=== 輸入多項式 A ===\n";
    cin >> A;
    
    cout << "\n=== 輸入多項式 B ===\n";
    cin >> B;
    
    int choice;
    do {
        cout << "\n======= Polynomial 選單 =======\n";
        cout << "1. 顯示多項式 A 與 B\n";
        cout << "2. 計算 A + B\n";
        cout << "3. 計算 A * B\n";
        cout << "4. 計算 A(x)\n";
        cout << "5. 計算 B(x)\n";
        cout << "0. 離開\n";
        cout << "請選擇操作: ";
        cin >> choice;
        
        switch (choice) {
        case 1:
            cout << "多項式 A = " << A << endl;
            cout << "多項式 B = " << B << endl;
            break;
        case 2:
            cout << "A + B = " << A.Add(B) << endl;
            break;
        case 3:
            cout << "A * B = " << A.Mult(B) << endl;
            break;
        case 4: {
            float x;
            cout << "請輸入 x 的值: ";
            cin >> x;
            cout << "A(" << x << ") = " << A.Eval(x) << endl;
            break;
        }
        case 5: {
            float x;
            cout << "請輸入 x 的值: ";
            cin >> x;
            cout << "B(" << x << ") = " << B.Eval(x) << endl;
            break;
        }
        case 0:
            cout << "程式結束。\n";
            break;
        default:
            cout << "無效選項，請重新輸入！\n";
            break;
        }
    } while (choice != 0);
    
    return 0;
}
