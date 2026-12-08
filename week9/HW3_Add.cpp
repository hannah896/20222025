#include <iostream>
using namespace std;

// 최대공약수 (재귀): gcd(a, 0) = a, gcd(a, b) = gcd(b, a % b)
long long gcd(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    if (b == 0) return a;
    return gcd(b, a % b);
}

class Fraction {
private:
    long long num, den; // num 분자, den 분모
    void reduce();
public:
    Fraction(long long num, long long den);
    Fraction add(Fraction other);
    Fraction sub(Fraction other);
    Fraction mul(Fraction other);
    Fraction div(Fraction other);
    bool isZero();
    void print();
};

// 약분하고, 분모가 음수가 되지 않도록 부호를 분자로 옮긴다
void Fraction::reduce() {
    if (den < 0) {
        num = -num;
        den = -den;
    }
    if (num == 0) {
        den = 1;
        return;
    }
    long long g = gcd(num, den);
    num /= g;
    den /= g;
}

Fraction::Fraction(long long num, long long den) {
    this->num = num;
    this->den = den;
    reduce();
}

// 오버플로를 줄이기 위해 두 분모의 최소공배수로 통분
Fraction Fraction::add(Fraction other) {
    long long g = gcd(den, other.den);
    long long lcm = den / g * other.den;
    long long n = num * (lcm / den) + other.num * (lcm / other.den);
    return Fraction(n, lcm);
}

Fraction Fraction::sub(Fraction other) {
    return add(Fraction(-other.num, other.den));
}

// 곱하기 전에 교차 약분하여 오버플로를 줄인다
Fraction Fraction::mul(Fraction other) {
    long long g1 = gcd(num, other.den);
    long long g2 = gcd(other.num, den);
    if (g1 == 0) g1 = 1;
    if (g2 == 0) g2 = 1;
    long long n = (num / g1) * (other.num / g2);
    long long d = (den / g2) * (other.den / g1);
    return Fraction(n, d);
}

// 역수를 곱한다 (호출 전에 other가 0이 아닌지 확인해야 함)
Fraction Fraction::div(Fraction other) {
    return mul(Fraction(other.den, other.num));
}

bool Fraction::isZero() {
    return num == 0;
}

void Fraction::print() {
    if (den == 1) cout << num;
    else cout << num << "/" << den;
}

int main() {
    long long n1, d1, n2, d2;
    char slash1, slash2, op;

    // 입력 형식: a/b op c/d  (예: 1/2 + 1/3)
    while (cin >> n1 >> slash1 >> d1 >> op >> n2 >> slash2 >> d2) {
        if (d1 == 0 || d2 == 0) {
            cout << "error: denominator is zero" << endl;
            continue;
        }

        Fraction a(n1, d1);
        Fraction b(n2, d2);

        switch (op) {
        case '+':
            a.add(b).print();
            break;
        case '-':
            a.sub(b).print();
            break;
        case '*':
            a.mul(b).print();
            break;
        case '/':
            if (b.isZero()) {
                cout << "error: div by zero";
            }
            else {
                a.div(b).print();
            }
            break;
        default:
            cout << "error: unknown operator";
            break;
        }
        cout << endl;
    }
}
