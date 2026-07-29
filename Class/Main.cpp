#include<iostream>

// 클래스 선언
class Player {

	// Manager 클래스를 friend로 선언
	friend class Manager;

public:
	Player() = default;
	~Player() = default;

	void SetXY(int newX, int newY) {
		x = newX;
		y = newY;

	}

	// friend 선언
	friend void SetPosition(Player& player, int newX, int newY) {
		player.x = newX;
		player.y = newY;  // 일방적으로 이렇게 합쳐넣음
	}

private:
	int x = 0;
	int y = 0;

};

class Manager {
public:
	Manager(Player* const newPlayer)
		:player(newPlayer){

	}
	void Test() {
		player->x = 30;
		player->y = 60; // 일반적으로는 private라서 x, y 불러오는 것이 안된다,
	}

private:
	Player* player = nullptr;
};
// Player의 x, y 위치를 설정하는 전역 함수
/*void SetPosition(Player& player, int newX, int newY) {
	// player.SetXY(newX, newY); -> 정석적으로는 이런 방식으로 해야함.
	player.x = newX; -> 클래스에서 합친 상태로 나타내기도 함.
	player.y = newY;
}*/

int main() {
	//객체 포인터 배열
	const int length = 5;
	Player* players[length] = {};

	//객체 생성
	for (int ix = 0; ix < length; ++ix) {
		players[ix] = new Player();
	}

	// 사용.
	SetPosition(*players[0], 3, 5);

	Manager manager(players[1]);
	manager.Test();

	//객체 소멸 및 null
	for (Player*& player : players) {
		delete player;
		player = nullptr;
	}

	std::cin.get();
}