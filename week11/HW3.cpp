#include <iostream>
#include <string>
using namespace std;

class StringFunction {
public:
    virtual string apply(string s) = 0;
    virtual ~StringFunction() {}
};

// s | f  ==  f.apply(s)  (왼쪽부터 차례로 이어 붙여 적용할 수 있다)
string operator|(string s, StringFunction& f) {
    return f.apply(s);
}

// 소문자를 대문자로 바꾸고 맨 끝에 !!!를 붙인다
class Shout : public StringFunction {
public:
    string apply(string s) override {
        for (char& c : s) {
            if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
        }
        return s + "!!!";
    }
};

// 문자열 끝에 ending을 붙인다
class Ending : public StringFunction {
    string ending;
public:
    Ending(string s) { ending = s; }
    string apply(string s) override {
        return s + ending;
    }
};

int main() {
    string input;
    cin >> input;

    Ending nya("nya");
    Shout shout;

    cout << (input | shout | nya) << endl;
    cout << (input | nya | shout) << endl;
}
