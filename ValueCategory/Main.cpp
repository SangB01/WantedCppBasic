#include <iostream>
#include <string>

/*class Actor {
public: 
	Actor(const std::string& newName) // -> L-Value에 참조지만 const를 붙히면서 
		: name(newName) {			  //	R-Value도 참조 가능하게 됨

	}

private:
	std::string name;
};*/

class Actor {
public:
	Actor(const char* newName) 
	{			 
		// 이름 값 설정
		size_t length = strlen(newName) + 1; // 1. 공간 할당
		name = new char[length] {};

		strcpy_s(name, length, newName); // 2. 값 복사
	}
	~Actor() {
		if (name)
		{
			delete[] name;
			name = nullptr;
		}
	}

	// 복사 생성자 - Copy Constructor
	Actor(const Actor& other)
	{
		// 0. 기존 공간 해제
		if (name) {
			delete[] name;
			name = nullptr;
		}
		size_t length = strlen(other.name) + 1; // 1. 공간 할당
		name = new char[length] {};

		strcpy_s(name, length, other.name); // 2. 값 복사
	}

	// 이동 생성자 - Move Constructor
	Actor(Actor&& other)  noexcept // <- 선택사항 
		// 이동생성자에선 const를 넣으면안됨.
		// :name(other.name)
	{
		// 기존 메모리 해제
		if (name) {
			delete[] name;
			name = nullptr;
		}

		// 주소값 이전
		name = other.name;

		// 주소값을 이전 시킨 후에 원본 주소를 null 대입
		other.name = nullptr;
	}

private:
	char* name = nullptr;
};


int main() {
/*	std::string actor2Name = "TestActor";
	Actor actor1("Test"); // 얘는 안됨 public에 const 붙히면 가능
	Actor actor2(actor2Name); */

	// count는 L-value
	// L-Value: 메모리를 차지하고, 이름이 있어 식별이 가능하며, 변경이 가능
	// 10은 정수 리터럴 -> R-Value
	// R-Value - 임시 값
	int count = 10;

	// L-Value Reference (L-Value 참조)
	int& lRef = count; 
	// int& lRef2 = 10; R-Value 참조를 L-value 방식으로 참조함

	// R-Value Reference (R-Value 참조)
	// int&& rRef = count -> R-Value 참조에 L-Value 참조 못함
	int&& rRef = 10;
}