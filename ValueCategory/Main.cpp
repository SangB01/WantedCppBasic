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

// 함수 오버로딩 ( 같은 이름의 함수가 여러개 배치되는 형태)
void use(int& value) {
	std::cout << "void useI(int& value\n";
}

void use(int&& value) {
	std::cout << "void useI(int&& value\n";
}

class Item {

};

void Test(Item& item) {
	std::cout << "void test (Item& item)\n"; // 3. 그래서 이게 호출된다.
}											// r-value로 받고 싶다면 forward를 사용해야한다
void Test(Item&& item) {
	std::cout << "void test (Item&& item)\n";
}

/*template<typename T>
void Function(T&& value) { // 2. 여기서 value가 R-value가 들어오는데 참조가 되면서 L-value가 된다.
	Test(value);
}*/
template<typename T>
void Function(T&& value) { 
	Test(std::forward<T>(value)); // forward를 사용함으로 L-Value, R-Value를 확인해서 제대로 넘겨준다. 
}

int main() {
	int value = 10;
	use(value);
	use(std::move(value));

	Item item;
	Function(item);
	Function(Item()); // 1. R-value로 넣는데
/*
	std::unique_ptr<Actor> actor1 = std::make_unique<Actor>("Actor1");
	std::unique_ptr<Actor> actor2 = std::move(actor1);*/ 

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