#include <iostream>
using namespace std;

template<typename ValueType>
void Swap(ValueType& value1, ValueType& value2)
{
	ValueType temp = value1;
	value1 = value2;
	value2 = temp;
}


int main() {
	float number = 10.3f;
	float number2 = 11.3f;
	swap<float>(number, number2);
	cout << 
	cin.get();
}