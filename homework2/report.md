**41436107**

作業二：

---

**題目說明**

本次作業要求實現多項式（Polynomial）抽象資料型態（ADT），並實作多項式加法、乘法、求值以及串流輸入/輸出運算子重載：

**Problem 1**：依據題目規範之 ADT 結構與私有資料成員，實作 `Polynomial` 與 `Term` 類別，包含 `Add`、`Mult`與 `Eval`等函式。
**Problem 2**：重載串流輸出子 `<<` 與輸入子 `>>`



**ADT 結構**
![ADT 結構](6.png)



**私有資料成員**
![私有資料成員](7.png)

---

**Problem 1 & 2 解題說明**

多項式資料結構設計
多項式 $p(x) = a_0 x^{e_0} + a_1 x^{e_1} + \dots + a_n x^{e_n}$ 由一系列非零項組成，每項包含係數（coef）與指數（exp）。

* **`Term` 類別**：儲存單一項的 `coef` 與 `exp`，並宣告 `Polynomial` 為其 `friend class`，以便 `Polynomial` 直接存取私有成員。
* **`Polynomial` 類別**：
  * 使用動態陣列 `Term *termArray` 儲存所有非零項。
  * `int capacity`：陣列總容量（初始為 2）。
  * `int terms`：當前實際儲存的非零項數量。
  * `newTerm` 函式：負責新增非零項；當 `terms == capacity` 時，將陣列容量翻倍擴充（Dynamic Resizing）。

---

**解題策略**

1. **動態擴容**：
   當陣列空間不足時，配置兩倍大小的新記憶體空間，將原資料複製後釋放舊記憶體，確保新增項目時的時間複雜度達到 $O(1)$。

2. **多項式加法**：
   用雙指標分別掃描兩個多項式的 `termArray`：
   * 指數相同：係數相加，若結果不為 0 則加入新多項式。
   * 指數不同：將指數較大者率先加入新多項式，並移動對應指標。
   * 掃描結束後，將剩餘項目依序追加至結果多項式。

3. **多項式乘法**：
   利用雙重迴圈，將多項式 A 的每一項與多項式 B 的每一項相乘（係數相乘、指數相加），產生臨時多項式後，呼叫 `Add` 累加至最終結果。

4. **多項式求值**：
   給定 $x$ 值，遍歷所有非零項，計算 $a_i \cdot x^{e_i}$ 並進行累加。

5. **運算子重載**：
    `>>`：依序輸入非零項數及各項之係數與指數，自動呼叫 `newTerm` 建構多項式。
    `<<`：格式化輸出多項式，改善視覺效果與可讀性。

---

**程式實作**

```cpp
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
```

---

**效能分析**

設多項式 $A$ 有 $m$ 個非零項，多項式 $B$ 有 $n$ 個非零項：

 **1. 時間複雜度**
* **`Add` 函式**：使用雙指標單次掃描兩個多項式陣列，時間複雜度為 **$O(m + n)$**。
* **`Mult` 函式**：外層迴圈執行 $m$ 次，內層迴圈執行 $n$ 次，每次進行累加。整體時間複雜度為 **$O(m \cdot n)$**（若考慮 `Add` 過程，最壞情況為 $O(m^2 \cdot n)$）。
* **`Eval` 函式**：對每個項執行指數次方計算，時間複雜度為 **$O(\sum e_i)$**；若指數最大值為 $E$，最壞情況為 $O(m \cdot E)$。
* **`newTerm` 函式**：一般情況為 $O(1)$，當需要擴容（Resize）時為 $O(\text{terms})$，均攤時間複雜度（Amortized Time Complexity）為 **$O(1)$**。

 **2. 空間複雜度** 
* **`Polynomial` 類別**：空間複雜度為 **$O(\text{capacity})$**，其中 $\text{capacity} \ge \text{terms}$。
* **`Add` / `Mult` 運算**：回傳新多項式，額外空間複雜度分別為 **$O(m + n)$** 與 **$O(m \cdot n)$**。

---

**測試與驗證**

**測試**

![多項式的顯示](1.png)
![多項式的加法](2.png)
![多項式的乘法](3.png)
![多項式A(x)的求值](4.png)
![多項式B(x)的求值](5.png)

---

**心得**

1. **動態陣列維護**：
   撰寫動態陣列時，必須特別留意記憶體管理。為了避免崩潰，必須完整實作解構子、複製建構子以及指定運算子。

2. **運算子重載**：
   重載<<與>>後，多項式的輸入與輸出體驗大幅提升，不再需要寫複雜的印出邏輯，使得 `main` 函式的架構更加簡潔清晰。
