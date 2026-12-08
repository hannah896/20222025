#include <iostream>
using namespace std;

// 하나의 원에 대한 정보를 가진 클래스
class Circle {
    int radius;
public:
    Circle() { radius = 1; }
    ~Circle() {}
    void setRadius(int r) { radius = r; }
    double getArea() { return 3.14 * radius * radius; }
};

// Circle 배열을 관리하는 클래스
class CircleManager {
    Circle* pArray = NULL; // 동적 생성한 Circle 배열에 대한 주소
    int size = 0;          // 동적 생성한 Circle 배열의 크기
    void input();          // 각 Circle에 반지름 입력
    void decide();         // 면적이 100과 200 사이인 Circle 객체 찾아 출력
public:
    CircleManager();
    ~CircleManager();
    void run();            // Circle 배열을 관리하는 주 함수
};

CircleManager::CircleManager() {
    cout << "생성하고자 하는 원의 개수? ";
    cin >> size;
    if (size <= 0) {
        size = 0;
        return;
    }
    pArray = new Circle[size];
}

CircleManager::~CircleManager() {
    delete[] pArray;
}

void CircleManager::input() {
    for (int i = 0; i < size; i++) {
        int r;
        cout << "원" << i + 1 << ": ";
        cin >> r;
        pArray[i].setRadius(r);
    }
}

void CircleManager::decide() {
    int count = 0;
    for (int i = 0; i < size; i++) {
        double area = pArray[i].getArea();
        if (area >= 100 && area <= 200) {
            cout << area << " ";
            count++;
        }
    }
    cout << endl << "면적이 100에서 200 사이인 원의 개수는 " << count << endl;
}

void CircleManager::run() {
    if (size == 0) {
        cout << "원의 개수가 올바르지 않습니다." << endl;
        return;
    }
    input();
    decide();
}

int main() {
    CircleManager* pMan = new CircleManager();
    pMan->run();
    delete pMan;
}
