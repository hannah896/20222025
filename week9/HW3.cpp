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
    Fraction mul(Fraction other);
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

void Fraction::print() {
    if (den == 1) cout << num;
    else cout << num << "/" << den;
}

int main() {
    int n;
    cout << "N을 입력하세요 : ";
    cin >> n;

    // (1) 1/1 + 1/2 + ... + 1/N
    Fraction sum(0, 1);
    // (2) (1 + 1/1)(1 + 1/2)...(1 + 1/N)
    Fraction prod(1, 1);
    Fraction one(1, 1);

    for (int i = 1; i <= n; i++) {
        Fraction f(1, i);
        sum = sum.add(f);
        prod = prod.mul(one.add(f));
    }

    cout << "(1) : ";
    sum.print();
    cout << endl;
    cout << "(2) : ";
    prod.print();
    cout << endl;
}
