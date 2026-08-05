#pragma once

// #include"Weapon.h"

//전방선언.
// 1, 컴파일 시간 단축
// 2. 헤더 순환 참조를 방지  -> 이러한 이유로 사용

class Weapon; // 이렇게 전방선언도 가능.
class Player
{
public:
	Player();
	~Player();
private:
	// Weapon 변수.
	class Weapon* weapon = nullptr; // 원래는 위에 include 해야하지만 전방선언으로 앞에 class 붙혀 가능하다
	 // 단점으로 오타를 잡지를 못한다. ex WeaponA도 정상으로 뜸.
	 // 전방선언은 포인터 타입에만 사용 가능하다. -> 전방선언으로는 스택에 담기엔 메모리 크기가 얼마나 될지 모르기 때문.
	 // 포인터는 크기가 고정이기 때문에 가능. -> 레퍼런스, 구조체도 가능.
};

;