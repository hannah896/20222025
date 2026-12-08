#include <iostream>
#include <string>
using namespace std;

class Sprite {
	int level[16][16];
	static int clamp(int v) { return v < 0 ? 0 : (v > 4 ? 4 : v); }
public:
	Sprite();
	Sprite(string art);
	void show();

	Sprite operator~();                // 밝기 반전
	Sprite operator!();                // 좌우 반전
	Sprite operator-();                // 상하 반전
	Sprite operator+(const Sprite& b); // 밝기 더하기

	// 추가과제: Sprite a, int n에 대한 연산
	Sprite operator+(int n);   // 밝기를 n만큼 증가
	Sprite operator-(int n);   // 밝기를 n만큼 감소
	Sprite& operator+=(int n); // 밝기를 n만큼 증가 후 대입
	Sprite& operator-=(int n); // 밝기를 n만큼 감소 후 대입

	// 추가과제: 자유롭게 만든 연산자
	Sprite operator-(const Sprite& b); // 밝기 빼기 (b가 밝은 곳을 지운다)
	Sprite operator>>(int n);          // 오른쪽으로 n칸 이동 (밀려난 칸은 버림)
	Sprite operator<<(int n);          // 왼쪽으로 n칸 이동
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

Sprite Sprite::operator!() {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			result.level[i][j] = level[i][15 - j];
		}
	}
	return result;
}

Sprite Sprite::operator-() {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			result.level[i][j] = level[15 - i][j];
		}
	}
	return result;
}

Sprite Sprite::operator+(const Sprite& b) {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			result.level[i][j] = clamp(level[i][j] + b.level[i][j]);
		}
	}
	return result;
}

Sprite Sprite::operator+(int n) {
	Sprite result = *this;
	result += n;
	return result;
}

Sprite Sprite::operator-(int n) {
	Sprite result = *this;
	result -= n;
	return result;
}

Sprite& Sprite::operator+=(int n) {
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			level[i][j] = clamp(level[i][j] + n);
		}
	}
	return *this;
}

Sprite& Sprite::operator-=(int n) {
	return *this += -n;
}

Sprite Sprite::operator-(const Sprite& b) {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			result.level[i][j] = clamp(level[i][j] - b.level[i][j]);
		}
	}
	return result;
}

Sprite Sprite::operator>>(int n) {
	Sprite result;
	for (int i = 0; i < 16; i++) {
		for (int j = 0; j < 16; j++) {
			int src = j - n;
			if (src >= 0 && src < 16) result.level[i][j] = level[i][src];
		}
	}
	return result;
}

Sprite Sprite::operator<<(int n) {
	return *this >> -n;
}

// 16줄짜리 그림을 길이 256의 문자열로 만든다 (짧은 줄은 공백으로 채움)
string makeArt(const string lines[16]) {
	string art;
	for (int i = 0; i < 16; i++) {
		string line = lines[i];
		line.resize(16, ' ');
		art += line;
	}
	return art;
}

int main() {
	// 크리스마스 트리의 왼쪽 절반만 그린다
	string halfLines[16] = {
		"       #",
		"       #",
		"      ##",
		"     ###",
		"    ####",
		"      ##",
		"     ###",
		"    ####",
		"   #####",
		"  ######",
		"    ####",
		"   #####",
		"  ######",
		" #######",
		"       +",
		"       +",
	};
	// 트리 위에 올릴 장식 (밝기 1을 더해 # 위에서 @로 보이게 함)
	string ornamentLines[16] = {
		"       ..",
		"       ",
		"       .",
		"     .   .",
		"",
		"       ..",
		"",
		"   .  .   .",
		"",
		"  .    . .   .",
		"",
		"    .   .  .",
		"",
		" .  .      .  .",
	};
	// 눈 내리는 배경: 오른쪽으로 옮겨 가며 겹쳐서 쓴다
	string snowLines[16] = {
		"  .",
		"",
		"   .",
		"",
		".",
		"",
		"  .",
		"",
		"",
		".",
		"",
		"",
		"   .",
	};
	// 눈 쌓인 바닥
	string groundLines[16] = {
		"", "", "", "", "", "", "", "", "", "", "", "", "", "", "",
		"................",
	};

	Sprite half(makeArt(halfLines));
	Sprite ornaments(makeArt(ornamentLines));
	Sprite snow(makeArt(snowLines));
	Sprite ground(makeArt(groundLines));

	// 1) 왼쪽 절반 + 좌우 반전(!) = 대칭 트리
	Sprite tree = half + !half;
	cout << "1) half + !half : 대칭 트리\n";
	tree.show();

	// 2) 장식을 밝기로 더해 반짝이는 구슬 달기
	Sprite decorated = tree + ornaments;
	cout << "2) tree + ornaments : 장식 달기\n";
	decorated.show();

	// 3) 눈송이를 >> 이동으로 퍼뜨린 뒤, 트리가 있는 자리는 빼기(-)로 지우고 합성
	Sprite flakes = snow + (snow >> 12) + ((-snow) >> 6) + ground;
	Sprite scene = (flakes - tree) + decorated;
	cout << "3) 눈 내리는 밤의 크리스마스 트리\n";
	scene.show();

	// 4) a + n / a -= n 예시: 전체를 한 단계 밝게, 다시 어둡게
	Sprite bright = scene + 1;
	cout << "4) scene + 1 : 한 단계 밝게\n";
	bright.show();
	bright -= 2;
	cout << "5) bright -= 2 : 두 단계 어둡게\n";
	bright.show();

	return 0;
}
