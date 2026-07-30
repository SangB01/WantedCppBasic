#include "Player.h"
#include <iostream>

Player::Player()
{
	std::cout << "Player() called\n";
}

Player::Player(const char* inName)
{
	//문자열 복사.
	size_t length = strlen(inName) + 1;
	name = new char[length] {};
	strcpy_s(name, length, inName);

	std::cout << "Player(const char* inName) called\n";
}

// 복사 생성자.
Player::Player(const Player& other)
	: name(other.name) // 이렇게 복사하는게 나음
{
	// 얕은 복사 -> 포인터 주소 값만 복사 -> 다른 포인터에서 문제가 생길 수 있음
	//name = other.name;

	//깊은 복사
	size_t length = strlen(other.name) + 1;
	name = new char[length] {};
	strcpy_s(name, length, other.name);
	std::cout << "Player(const Player& other) called\n";
}

Player::~Player() {
	if (name) {
		delete[] name;   // 이 함수를 실행하면 player2 주소에 player3이 끼어들어 메모리에 문제 생김
						// 이미 delete가 된 주소값에 또 delete를 하려고 함 (댕글링 포인터?).
		name = nullptr;
	}
}

Player& Player::operator=(const Player& other)
{
	// 복사처리
	size_t length = strlen(other.name) + 1;
	name = new char[length] {};
	strcpy_s(name, length, other.name);

	std::cout << "operator=(const Player& other) called \n";
	
	return *this;
}
