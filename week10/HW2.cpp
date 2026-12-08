#include <iostream>
using namespace std;

// 두 개의 중복 함수를 디폴트 매개 변수를 가진 하나의 함수로 작성
void fillLine(int n = 25, char c = '*') { // n개의 c 문자를 한 라인에 출력
    for (int i = 0; i < n; i++) cout << c;
    cout << endl;
}

class MyVector {
    int* p;
    int size;
public:
    // 두 개의 중복 생성자를 디폴트 매개 변수를 가진 하나의 생성자로 작성
    MyVector(int n = 100) {
        p = new int[n];
        size = n;
    }
    ~MyVector() { delete[] p; }
};

int main() {
    fillLine();        // 25개의 '*'를 한 라인에 출력
    fillLine(10, '%'); // 10개의 '%'를 한 라인에 출력

    MyVector* v1, * v2;
    v1 = new MyVector();     // 디폴트로 정수 100개의 배열 동적 할당
    v2 = new MyVector(1024); // 정수 1024개의 배열 동적 할당
    delete v1;
    delete v2;
}
