#include <iostream>

class Base {

public:
	Base() {
		std::cout << "Base() called\n";
	}
	~Base() {
		std::cout << "~Base() called \n";
	}

	void Play() {

	}
};

class Derived : public Base {
public:
	Derived() {
		std::cout << "Derived() called \n";
	}
	
	~Derived() {
		std::cout << "~Derived() called \n";
	}

	void Attack() {

	}
};

int main() {
	Derived derived;

	Base* b = new Derived();
	b->Play();
	//b->Attack(); 상위 계층에선 하위 계층 접근이 안돼요.

	delete b;

}