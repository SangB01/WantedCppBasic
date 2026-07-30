#include <iostream>

class Entity {
public:
	Entity() { std::cout << "Entity() called\n"; }
	virtual ~Entity() { std::cout << "~Entity() called\n"; }

	virtual const char* GetName() {	return "Entity"; }

	
};

class Player : public Entity {
public :

	Player(const char* inName) {
		std::cout << "Player() Called \n";
		size_t length = strlen(inName) + 1;
		strcpy_s(name, length, inName);
	}
	~Player() { std::cout << "~Player() Called \n"; }

	virtual const char* GetName() override{ return name; }
	// virtual은 상위 계층에 있어 생략이 가능하지만 권장 X
	// virtual이 있다면 override도 생략이 가능하지만 그냥 붙히셈 없으면 오타 못잡음
	// override는 상위 계층에 있는 함수를 재정의 하는 역할.

private:
	// 이름 값 저장 변수
	char name[15] = {};
};

int main() {
	// 객체 생성
	Entity* e1 = new Entity();
	Entity* e2 = new Player("Roonie");

	// 이름 값 출력
	/*std::cout << e1->GetName() << "\n";
	std::cout << sizeof(Entity) << "\n";
	std::cout << e2->GetName() << "\n";
	std::cout << sizeof(Player) << "\n";*/

	delete e1;
	e1 = nullptr;
	delete e2;
	e2 = nullptr;

	// 상위계층이 있고 상위 계층과 같은 함수를 상속해서 호출 할 것이면 상위 계층에 virtual을 붙혀야한다
	// 안붙힐 경우 하위계층에서 호출이 되지 않는다. *외워 그냥*
}