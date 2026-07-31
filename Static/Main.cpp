#include <iostream>
#include "File1.h"
#include "File2.h"
//#include "Person.h"

// 현재 존재하는 Person 객체의 수
//int personCount = 0; -> static을 사용해서 클래스 내부에서 처리 가능

class Person
{
public:
	Person() {
		++personCount;
		std::cout << personCount << "번째 person 객체 생성\n";
	}

	~Person() {
		--personCount;
		std::cout << personCount << "번째 person 객체 소멸\n";
	}
private:
	static int personCount; // -> static을 사용해서 전역 변수가 됨
};
//  static 변수는 별로도 초기화 해야한다
int Person::personCount = 0;

void Increment() {
	int count = 0;
	++count;
	std::cout << "Count: " << count << "\n";
}

int main() {
	/*FileOneFunction();
	FileTwoFunction();*/

	/*Increment();
	Increment();
	Increment();*/

	{
		Person p1;
		Person p2;
	}// 이렇게 하면 p1, p2가 나오면서 죽음.
	Person p3; // 다시 count = 1이 나옴
	std::cin.get();
}