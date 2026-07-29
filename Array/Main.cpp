#include<iostream>

// 배열을 전달 받아 원소를 출력하는 함수
void PrintArray(int* array, int count) {
	for (int ix = 0; ix < count; ++ix) {
		std::cout << array[ix] << " ";
	}
}



int main() {
	// 배열
	const int length = 5;
	int array[length] = {}; //{} -> 0으로 배열 초기화
	//memset(array, 0, sizeof(int) * length);
	
	//동적배열
	int* dArray = new int[length];

	delete[] dArray; // 메모리 해제

	//배열을 포인터로 다루기
	int* ptr = array;
	*(ptr + 2) = 30;  // 포인터의 덧셈은 메모리 점프

	// 배열 순회
	for (int ix = 0; ix < length; ++ix)
	//for(int ix = 0; ix < length; ix++) 이 방식은 ix++ 하면서 메모리를 하나 더 잡아먹는다.
	//그치만 요즘은 컴파일 과정에서 알아서 처리 되기 떄문에 큰 의미는 X.
	{
		array[ix] = ix + 1;
	}

	// Range-based for loop
/*	for (const int value : array) {
		std::cout << value << " ";
	}*/

	PrintArray(array, length);


	std::cout << "\n";
	std::cin.get();
}