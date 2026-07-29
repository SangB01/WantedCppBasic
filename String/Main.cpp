#include <iostream>
//#include<windows.h>
#include<string>

class Player {

public:
	//생성자
	Player(const char* name) {
		//문자열 저장을 위한 동적할당.
		size_t length = strlen(name) + 1; // +1 -> 문자열 종료 문자 
		this->name = new char[length]; 

		//문자열 값 복사 _s (안전버전?)
		strcpy_s(this->name, length, name);

		//값 저장
/*		for (size_t ix = 0; ix < length - 1; ++ix) {
			this->name[ix] = name[ix];
		}
		this->name[length - 1] = '\0'; // 문자열 종료 처리*/
	}

	//소멸자
	~Player() {
		// name 값이 null인지 확인
		/*if (name) {}
		if (name != nullptr) {} 다 같은 의미*/
		if (nullptr != name) {
			delete[] name;
		}
	}

	// 이름 출력
	void PrintName() const {
		std::cout << name << "\n";
	}

private:
	//이름 저장할 변수
	char* name = nullptr;
	//chat nickName[16] = {}; -> 최대를 줄때 기본적으로 *에는 제한이 없음
};

int main() {
	Player player("Roonie");
	player.PrintName();

	// 문자열
	auto name = "Roonie"; // -> const char* name = "Roonie";
	/*char nameArray[4];
	nameArray[0] = 'R';
	nameArray[1] = 'o';
	nameArray[2] = 'o';
	nameArray[3] = '\0';*/ // 문자열 종료 문자

	//문자열 크기 (문자 개수)
	size_t length =strlen(name);

	// Wide Character
	const wchar_t* wcName = L"RoonieJ";

	//Windows 타입
	//WCHAR

	//STL 문자열 타입
	std::string nameString = "Roonie Jang";
	std::cout << nameString << "\n";
	std::cout << "nameString length: " << nameString.size() << "\n";
	//std::wstring

	//std::string을 C-Raw string으로.
	const char* rawName = nameString.c_str();

	std::cout << "string length : " << length << "\n";
	std::cin.get();
}