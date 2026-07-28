#include <iostream>

int main() {
	int var = 8;
	int* ptr = &var;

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