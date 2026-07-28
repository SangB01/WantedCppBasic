#include <Iostream>

int main() 
{ 
	//입력
	// 숫자 입력 요청 -> 숫자가 아니면 재요청 (예외처리)
	int value = 0;

	while (true) {
		char buffer[50] = {};
		std::cout << "0이 아닌 숫자입력 하세요 \n";
		std::cin >> buffer;

		// 검증용 문자 버퍼
		// atoi() 함수는 문자열을 정수로 변환하는 함수입니다. -> 0이 나옴
		if ((value = atoi(buffer)) == 0) {
			std::cout << "숫자를 입력하세요\n";
		}
		// 숫자 입력이 된 경우
		else {
			//루프 종료
			break;
		}
	}

	int value2 = 0;
	std::cout << "숫자입력 하세요 \n";
	std::cin >> value2;

	std::cout << "입력한 값의 합은 " << value + value2 << "입니다. \n";

	/*std::cout << "입력한 값은 " << value << "입니다. \n";*/

	std::cin.get();
}