#include <iostream>
using namespace std;

class Calculator {
    void input() {
        cout << "정수 2 개를 입력하세요>> ";
        cin >> a >> b;
    }
protected:
    int a, b;
    virtual int calc(int a, int b) = 0; // 두 정수의 계산 결과 리턴
public:
    void run() {
        input();
        cout << "계산된 값은 " << calc(a, b) << endl;
    }
};

// 추상 클래스 Calculator를 상속받아 순수 가상 함수 calc()를 구현
class Adder : public Calculator {
protected:
    int calc(int a, int b) override { return a + b; }
};

class Subtractor : public Calculator {
protected:
    int calc(int a, int b) override { return a - b; }
};

int main() {
    Adder adder;
    Subtractor subtractor;
    adder.run();
    subtractor.run();
}
