#include <iostream>
#include <cstdio>
#include <cassert>

void CreateConfigFile(const char* filename) {
	// 문자열 쓰기
	float framerate = 120.0f;
	int width = 30;
	int height = 20;

	// 위 변수를 포맷 지정해서 문자열 만들기
	// 포맷: 변수(키) = 값
	const int length = 256;
	char string[length] = {};

	sprintf_s(string, length, "framerate = %f\nwidth = %d\nheight = %d\n",
		framerate, width, height);

	FILE* configFile = nullptr;
	fopen_s(&configFile, filename, "wb");
	if (!configFile)
	{
		return;
	}

	// 메모리의 어떤 데이터를 서식을 지정해서 파일에 기록하는 기능
	// -> serialization (직렬화)
	// 이 동작을 거꾸로 하는 것이 Deserialization (역직렬화)
	// File -> Memory 

	fwrite(string, sizeof(char), strlen(string) + 1, configFile);

	fclose(configFile);
	configFile = nullptr;
}

int main() {
	const char* configFileName = "Setting.txt";
	//CreateConfigFile(configFileName);
	
	// 설정 파일 읽기
	// 파일 로드 -> 읽은값을 변수로 저장
	FILE* configFile = nullptr;
	fopen_s(&configFile, configFileName, "rt");
	if (!configFile) {
		return 1;
	}

	// 파일에서 읽은 데이터를 저장할 공간
	// 동적 할당 (정확한 크기 지정)
	fseek(configFile, 0, SEEK_END); // 파일 끝 위치로 이동 (FP 이동)

	// FP가 가리키는 위치 반환
	int fileSize = static_cast<int>(ftell(configFile));

	// 위치 값을 읽고난 후에 다시 파일을 다루기 위해 첫 위치로 이동
	//fseek(configFile, 0, SEEK_SET); 
	rewind(configFile); // 같은 기능

	// 버퍼 생성
	char* configData = new char[fileSize];

	// 생성한 저장소의 값 초기화
	memset(configData, 0, sizeof(char) * fileSize); 
	                       // 요소 * 저장 크기이지만 sizeof(char) = 1 이라 생략 가능

	size_t configreadSize = fread(configData, sizeof(char), fileSize, configFile); // 사이즈값 반환

	// 서식을 지정해서 문자열에서 값 읽기
	float framerate = 0.0f;
	int width = 0;
	int height = 0;

	sscanf_s(configData, "framerate = %f\nwidth = %d\nheight = %d",
			&framerate, &width, &height);

	// 다 사용한 버퍼 해제
	delete[] configData;
	configData = nullptr;

	// 파일 닫기
	fclose(configFile);
	configFile = nullptr;

	// 파일 입출력을 위한 변수
	FILE* file = nullptr;

	// 파일 열기
	auto result = fopen_s(&file, "Test.txt", "rb");

	// 파일 제대로 열었는지 확인
	if (file == nullptr) {
		std::cout << "파일 열기 실패\n";
		return 1;
	}
	
	// 파일 열기 성공
	//std::cout << "파일 열기 성공 \n";

	// 기록할 값
	const char* message = "C 라이브러리로 기록한 텍스트 \n";
	
/*	// 파일에 쓰기
	if (fputs(message, file) == EOF) {
		std::cout << "파일 쓰기 실패\n";
		fclose(file);
		return 1;
	}*/

	// 파일에서 읽기
	// 읽어온 데이터를 저장할 버퍼
	const int size = 256;
	char buffer[size] = {};
	size_t readSize = fread(buffer, sizeof(char), size, file); // sizeof(char) = 1이라 1 써도 됨

	// 복사할 파일 생성( 쓰기모드로 열기)
	FILE* copyFile = nullptr;
	errno_t errorCode = fopen_s(&copyFile, "Test2.txt", "wb");
	if (!copyFile)
	{
		return 1;
	}

	// 쓰기
	size_t writtenSIze = fwrite(buffer, sizeof(char), readSize, copyFile);
	
	// 결과 확인
	assert(readSize == writtenSIze);


	// 파일 닫기
	fclose(file);
	file = nullptr;

	fclose(copyFile);
	copyFile = nullptr;

	std::cin.get();
}