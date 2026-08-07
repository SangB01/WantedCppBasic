#include <iostream>

void Test() {
	std::cout << " Test()\n";
}

float Add(float a, float b) {
	return a + b;
}

float Multiply(float a, float b) {
	return a * b;
}

// 함수 포인터를 타입으로 선언
//typedef bool (*Compaerer)(int, int);
using Comparer = bool (*)(int, int);

// 버블 정렬
void BubbleSort(int* array, int length, Comparer comparer /* bool (*Comparer)(int,int)*/) {
	// 정렬처리
	for (int ix = 0; ix < length - 1; ++ix) {
		for (int jx = 0; jx < length - 1; ++jx) {
			// 오름차순
			/*if (array[jx] > array[jx + 1]) {
				std::swap(array[jx], array[jx + 1]);
			}*/
			if (comparer(array[jx], array[jx + 1]))
			{
				// 교환.
				std::swap(array[jx], array[jx + 1]);
			}
		}
	}
}

bool Ascending(int a, int b) {
	return a > b;
}

bool Desceing(int a, int b) {
	return a < b;
}


class Actor {
public:
	void Tick(float deltaTime){}
};

// 멤버 함수 포인터
void (Actor::* ActorTick)(float);

int main() {
	ActorTick = Actor::Tick;


	int array[] = { 5, 3, 7, 2, 1, 4 };
	int length = sizeof(array) / sizeof(array[0]);
	BubbleSort(array, length, Desceing);

	std::cin.get();
/*	// 함수 포인터
	void (*FunctionPointer)() = nullptr;

	// 함수 포인터에 함수 주소 저장
	FunctionPointer = Test; // 아래 코드랑 같은거임
	FunctionPointer = &Test; // 이것도 가능 
	
	FunctionPointer();
	Test();

	if (FunctionPointer) { // null 체크해서 호출도 가능.
		FunctionPointer(); 
	}


	float (*Calculator)(float, float) = Add;
	float result = Calculator(10.0f, 25.0f);

	std::cout << "Result: " << result << "\n";

	Calculator = Multiply;
	float result = Calculator(10.0f, 25.0f);

	std::cout << "Result: " << result << "\n";*/
}