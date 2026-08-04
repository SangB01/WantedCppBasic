#include <iostream>
#include "CraftObject.h"

//#define TO_NAME(x) #x // 매번 문자열을 직접 넘기는게 번거로우니 매크로
// // #x를 바로 문자열로 바꿔줌
//#define CLASS_NAME(type) \
//	public:				 \
//	virtual const char* ClassName() const \
//	{									  \
//		return TO_NAME(type);			  \
//	}									     
//
//class Actor {
//	CLASS_NAME(Actor)
//
//	/*public:
//	// 타입을 이름 값으로 반환하는 함수
//	virtual const char* ClassName() const
//	{
//		//return "Actor";
//		return TO_NAME(Actor);
//	} */
//
//public:
//	static size_t TypeId() {
//		// 정적 지역변수
//		static int runTimeTypeId = 0;
//		return reinterpret_cast<size_t>(&runTimeTypeId);
//	}
//};
//
//class Player : public Actor {
//	CLASS_NAME(Player)
///*private:
//	virtual const char* ClassName() const override
//	{
//		//return "Player";
//		return TO_NAME(Player);
//	}*/
//public: 
//	static size_t TypeId() {
//		// 정적 지역변수
//		static int runTimeTypeId = 0;
//		return reinterpret_cast<size_t>(&runTimeTypeId);
//	}
//};

class Actor : public CraftObject {
	// 커스텀 타입 기능 제공을 위해 매크로 배치
	TYPE_DECLARATIONS(Actor, CraftObject)
};

class Player : public Actor {
	TYPE_DECLARATIONS(Player, Actor)
};

class Camera : public Actor {
	TYPE_DECLARATIONS(Camera, Actor)
};

 
int main() {
	//std::shared_ptr<Actor> player = std::make_shared<Player>();
	std::shared_ptr<Actor> camera = std::make_shared<Camera>();
	std::shared_ptr<Player> targetPlayer = Cast<Player>(camera);

	if (targetPlayer)
	{
		std::cout << "형변환 성공\n";
	}
	else
	{
		std::cout << "형변환 실패\n";
	}

//	Actor* actor = new Actor();
//	Actor* player = new Player();
//
//	std::cout << actor->ClassName() << "\n";
//	std::cout << player->ClassName() << "\n";
//
//	// 1. 원시 문자열 비교
//	// 잘못된 예시
//	// if (actor->ClassName() == player->ClassName()) 두 객체는 포인터 이기 때문에 주소값을 비교하는것임
//	// strcmp 구현 -> 대소문자 구분 없이 문자열을 비교하는 함수
///*	if (strcmp(actor->ClassName(), player->ClassName()) == 0) { // strcmp -> 대소문자 구분 없이 문자열을 비교하는 함수
//		std::cout << "두 타입이 같음\n";
//	}
//	else {
//		std::cout << " 두 타입이 다름 \n";
//	}*/
//
//	// 2. 타입ID로 비교
//	if (actor->TypeId() == Player::TypeId()){
//		std::cout << "두 타입이 같음\n";
//	}
//	else {
//		std::cout << " 두 타입이 다름 \n";
//	}
//
//	delete actor;
//	actor = nullptr;
//	delete player;
//	player = nullptr;
//
	std::cin.get();
}