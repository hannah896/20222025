#include <iostream>
#include <string>
using namespace std;

class Sprite {
	int level[16][16];
public:
	Sprite();
	Sprite(string art);
	void show();

	Sprite operator~();               // 밝기 반전
	Sprite operator!();               // 좌우 반전
	Sprite operator-();               // 상하 반전
	Sprite operator+(const Sprite& b); // 밝기 더하기
};


Sprite::Sprite() {
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			level[i][j] = 0;
		}
	}
}

Sprite::Sprite(string art) {
	string palette = " .+#@";
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			level[i][j] = 0;
			int pos = i * 16 + j;
			if (pos >= (int)art.size()) continue;
			for (int k = 0; k <= 4; k++) {
				if (art[pos] == palette[k]) level[i][j] = k;
			}
		}
	}
}

void Sprite::show() {
	string palette = " .+#@";
	cout << "+----------------+\n";
	for (int i = 0; i < 16; i++) {
		cout << '|';
		for (int j = 0; j < 16; j++) {
			int v = level[i][j];
			if (v < 0 || v > 4) cout << '?';
			else cout << palette[v];
		}
		cout << "|\n";
	}
	cout << "+----------------+\n";
}

Sprite Sprite::operator~() {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			result.level[i][j] = 4 - level[i][j];
		}
	}
	return result;
}

// 좌우 반전: j열을 (15 - j)열로 옮긴 새 그림을 반환
Sprite Sprite::operator!() {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			result.level[i][j] = level[i][15 - j];
		}
	}
	return result;
}

// 상하 반전: i행을 (15 - i)행으로 옮긴 새 그림을 반환
Sprite Sprite::operator-() {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			result.level[i][j] = level[15 - i][j];
		}
	}
	return result;
}

// 두 그림의 밝기를 더한다 (최대 밝기 4를 넘으면 4로 맞춤)
Sprite Sprite::operator+(const Sprite& b) {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			int v = level[i][j] + b.level[i][j];
			result.level[i][j] = (v > 4) ? 4 : v;
		}
	}
	return result;
}

Sprite readSprite() {
	string art;
	for (int i = 0; i < 16; i++) {
		string line;
		getline(cin, line);
		line.resize(16, ' ');
		art += line;
	}
	return Sprite(art);
}

int main() {
	string op, rest;
	cin >> op;
	getline(cin, rest);

	Sprite a = readSprite();

	cout << op << '\n';
	if (op == "~a") {
		(~a).show();
	} else if (op == "!a") {
		(!a).show();
	} else if (op == "-a") {
		(-a).show();
	} else if (op == "a+b") {
		Sprite b = readSprite();
		(a + b).show();
	} else if (op == "a+!a") {
		(a + !a).show();
	}

	return 0;
}
