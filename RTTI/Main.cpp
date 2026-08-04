#include <iostream>

class Actor
{
public:
	virtual ~Actor() = default;
};

class Camera : public Actor
{
};

class Player : public Actor
{
};


int main() {
	// 업 캐스팅 - 안전함
	Actor* actor1 = new Player();
	Actor* actor2 = new Camera();

	/*	auto player = dynamic_cast<Player*>(actor2); // actor2와 Player는 관련이 없지만 static이 관련있다고 인식
		if (player) { // 여기서 player는 null 값이 들어가게 됨
			std::cout << "player 형변환 성공\n";
		}*/

		// 다운캐스팅 - 안전하지 않음
		// RTTI가 필요한 형변환
	Player* player = dynamic_cast<Player*>(actor1);
	if (player) {
		std::cout << "player 형변환 성공\n";

		const type_info& typeInfo1 = typeid(*actor1);
		const type_info& typeInfoPlayer = typeid(Player);
		const type_info& typeInfo2 = typeid(*actor2);

		if (typeInfo1 == typeInfoPlayer)
		{
			std::cout << "actor1은 " << typeInfo1.name() << "입니다\n";
		}


		std::cin.get();
	}
}