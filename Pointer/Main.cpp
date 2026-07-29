#include <iostream>

// 참조를 한다는 것은 주소를 복사 또는 사용한다는 의미이다.
void Release(int* t) // -> int** t
{
	if (t != nullptr)
	{
		delete t; // -> delete *t;
		t = nullptr; // -> *t = nullptr;
	}
}

// 두 변수의 값을 서로 교환하는 함수 swap
void Swap(int* a, int* b)
{
	int temp = *a;
	*a = *b;
	*b = temp;
}

// 레퍼런스를 활용한 swap
void SwapRef(int& a, int& b) {
	int temp = a;
	a = b;
	b = temp;
}

int main() {
	// 두 수를 교환
	int numberA = 10;
	int numberB = 20;
	//Swap(&numberA, &numberB);
	SwapRef(numberA, numberB);
	
	int var = 8;
	int* ptr = &var;

	int* testPtr = new int;
	Release(testPtr); // 여기로 오면 주소값이 null값이 아님 그걸 해결하기 위해선 Release 함수에서 더블 포인트로 해야함 
	/*delete testPtr;
	testPtr = nullptr;*/

	//동적 할당
	const int length = 100;
	int* buffer = new int[length];
	int** bufferPtr = &buffer;
	//*buffer = 0;
	//buffer 메모리 설정, buffer의 크기만큼 0으로 초기화
	memset(buffer, 0, sizeof(int)* length); 
	delete[] buffer;

	std::cin.get();
}