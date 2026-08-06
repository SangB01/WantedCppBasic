#include <iostream>
#include <memory>

class Actor {
public:

	virtual ~Actor() = default;
};

class Player : public Actor {
public:
	Player() {
		std::cout << "player constructed";
	}
	~Player() {
		std::cout << "player destroyed";
	}

	void Attack() const {
		std::cout << "Player Attack\n";
	}
};

template<typename T>
class Data {
public:
	T* operator0 > () {
		return data;
	}

private:
	T* data = nullptr;
};                     // unique_ptr 간단 구현

// 함수로 전달받기
//void Test(std::unique_ptr<Player> player) {
void Test(Player* player) {
	player->Attack();
}

void Test2(const Player& player) {
	player.Attack();
}

void Test3(const std::unique_ptr<Player>& player) { 
	player->Attack();
}

int main() {
/*	Player* player = new Player();
	delete player;
	player = nullptr;  정석적인 동적 객체 생성*/

	Data<Player> data; // 생성 가능

	// 스마트 포인터
	std::unique_ptr<Player> player = std::make_unique<Player>(); //

	// 스마트 포인터 객체의 사용은 일반 포인터의 사용 방법과 같음
	// -> 연산자로 참조 가능
	player->Attack();

	// 래퍼런스(역참조) 방법도 기존 포인터와 동일
	Player& playerref = *player;

	// 다른 unique_ptr
	// unique_ptr은 소유권 공유가 안됨 
	// std::unique_ptr<Player> player2 = player; 이 과정에서 player의 메모리를 공유하지 않음

	// 주소를 빌려서 사용하는 방법
	// 1. RawPointer(원시 포인터)로 받는 방법 - 실수로 delete 할 수 있어 위험함!
	Player* player2 = player.get(); // get()은?
	delete player2; // 같이 delete 됨

	// 2. 레퍼런스로 전달받기
	// 원시 포인터보단 좀 더 안전함
	Test2(*player); // 권장 방식
	player->Attack();

	// 3. 스마트포인터의 래퍼런스를 받아서 사용하기
	// 3번 방법도 가능은 하나 unique_ptr 정의/ 사용 방식에는 위배 - 권장 방식이긴 함
	Test3(player);
	player->Attack();

	// unique_ptr의 소유권을 다른 곳으로 넘기는 방법
	// valuecategory 와 관련
	// 이전을 다른 곳으로 한 이후에는 기존에 사용하던 player를 사용하면 안됨
	std::unique_ptr<Player> otherplayer = std::move(player); // 단일로 player; 를 해서 소유권 넘기기는 안됨 
										// 이 자체의 소유권을 넘김
	player.reset(); // 이전 한 뒤로는 기존 포인터를 리셋(초기화) 해주는게 좋음
	
	
	

}