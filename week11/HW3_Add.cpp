#include <iostream>
#include <string>
using namespace std;

class StringFunction {
public:
    virtual string apply(string s) = 0;
    virtual ~StringFunction() {}
};

string operator|(string s, StringFunction& f) {
    return f.apply(s);
}

bool isVowel(char c) {
    if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

// ---------- 일반과제 연산 ----------

class Shout : public StringFunction {
public:
    string apply(string s) override {
        for (char& c : s) {
            if (c >= 'a' && c <= 'z') c = c - 'a' + 'A';
        }
        return s + "!!!";
    }
};

class Ending : public StringFunction {
    string ending;
public:
    Ending(string s) { ending = s; }
    string apply(string s) override {
        return s + ending;
    }
};

// ---------- 추가과제: 자신만의 연산 ----------

// 말더듬기: 첫 글자를 times번 더듬는다  hello -> h-h-hello
class Stutter : public StringFunction {
    int times;
public:
    Stutter(int times = 2) { this->times = times; }
    string apply(string s) override {
        if (s.empty()) return s;
        string result;
        for (int i = 0; i < times; i++) {
            result += s[0];
            result += '-';
        }
        return result + s;
    }
};

// 길이 늘리기: 모음을 n배로 늘린다  hello (n=3) -> heeellooo
class Stretch : public StringFunction {
    int n;
public:
    Stretch(int n = 3) { this->n = n; }
    string apply(string s) override {
        string result;
        for (char c : s) {
            if (isVowel(c)) result += string(n, c);
            else result += c;
        }
        return result;
    }
};

// 모음 지우기: hello -> hll
class RemoveVowels : public StringFunction {
public:
    string apply(string s) override {
        string result;
        for (char c : s) {
            if (!isVowel(c)) result += c;
        }
        return result;
    }
};

// 암호화(카이사르 암호): 알파벳을 shift칸 밀기. 음수를 주면 복호화가 된다
class Caesar : public StringFunction {
    int shift;
public:
    Caesar(int shift) { this->shift = ((shift % 26) + 26) % 26; }
    string apply(string s) override {
        for (char& c : s) {
            if (c >= 'a' && c <= 'z') c = 'a' + (c - 'a' + shift) % 26;
            else if (c >= 'A' && c <= 'Z') c = 'A' + (c - 'A' + shift) % 26;
        }
        return s;
    }
};

// 뒤집기: hello -> olleh
class Reverse : public StringFunction {
public:
    string apply(string s) override {
        return string(s.rbegin(), s.rend());
    }
};

int main() {
    string input;
    cout << "알파벳 문자열을 입력하세요 : ";
    cin >> input;

    Shout shout;
    Ending nya("nya");
    Stutter stutter(2);
    Stretch stretch(3);
    RemoveVowels noVowel;
    Caesar encrypt(3), decrypt(-3);
    Reverse reverse;

    cout << "\n[각 연산 하나씩]\n";
    cout << "shout   : " << (input | shout) << endl;
    cout << "nya     : " << (input | nya) << endl;
    cout << "stutter : " << (input | stutter) << endl;
    cout << "stretch : " << (input | stretch) << endl;
    cout << "noVowel : " << (input | noVowel) << endl;
    cout << "encrypt : " << (input | encrypt) << endl;
    cout << "reverse : " << (input | reverse) << endl;

    cout << "\n[연산 이어 붙이기]\n";
    // 겁먹은 고양이: 더듬고, 모음을 늘이고, 냥을 붙여 외친다
    cout << "stutter | stretch | nya | shout : "
        << (input | stutter | stretch | nya | shout) << endl;
    // 문자 메시지 줄임말: 모음을 지우고 외친다
    cout << "noVowel | shout                 : "
        << (input | noVowel | shout) << endl;

    // 비밀 메시지: 뒤집고 암호화한 뒤, 거꾸로 복호화하고 다시 뒤집으면 원래대로
    string secret = input | reverse | encrypt;
    cout << "\n[비밀 메시지]\n";
    cout << "reverse | encrypt : " << secret << endl;
    cout << "decrypt | reverse : " << (secret | decrypt | reverse) << endl;
}
