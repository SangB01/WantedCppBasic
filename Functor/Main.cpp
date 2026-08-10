#include <vector>
#include <algorithm>
#include <iostream>


// 정렬 조건에 사용할 함수 객체
struct Greater
{
	bool operator()(int left, int right) {
		return left > right;
	}
};

struct Less
{
	bool operator()(int left, int right) {
		return left < right;
	}
};

int main() {
	Greater greater;
	Less less;

	// 정렬에 사용할 벡터
	std::vector<int> data = { 3, 2, 6, 7,8, 9, 2, 1, 23, 52 };

	// 정렬
/*	std::sort(data.begin(), data.end(), greater);   // 내림차순은 std::greater<>{}
	std::sort(data.begin(), data.end(), Less()); 	//  std::less<int>{}오름차순 */
									 // 임시 객체로 사용 가능 

	// 람다를 정렬조건으로
	std::sort(
		data.begin(),
		data.end(),
		[](int left, int right) {
			return left > right;
		}
	);

	int result = 0;

	auto add =[&result](int value) 
		{
			result += value;
		};

	add(10);
	add(20);

	std::cout << result << "\n";


	for (const int item : data) {
		std::cout << item << " ";
	}

	std::cout << "\n";

}