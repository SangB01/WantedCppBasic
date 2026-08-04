#pragma once
#include <memory> // 스마트 포인터 사용

// 커스텀 RTTI를 제공하는 기반 최상위 클래스
class CraftObject {
public:
	// 현재 객체의 타입 아이디 반환하는 함수
	// 순수 가상함수 
	// 이 클래스를 상속하는 클래스는 필수로 구현해야함 (강제)
	virtual size_t GetType() const = 0; // = 0; 은 구현(본문)이 없음을 알림.

	// 타입 비교 함수
	// CraftObject의 함수가 호출 되었다 = 타입이 다르다는 것
	virtual bool Is(size_t id) const {
		return false;
	}

	// 타입 질의 함수
	template<typename T>
	bool IsTypeOf() const {
		return Is(T::TypeId());
	}

};

// 스마트 포인트 형변환 유틸 함수
template<typename T, typename U>
std::shared_ptr<T> Cast(const std::shared_ptr<U>& object) {
	// null 여부 확인
	if (!object) {
		return nullptr;
	}

	// object의 실제 타입이 T(또는 T의 하위) 타입인지 확인 후 형변환
	// 재귀적으로 처리
	if (object->Is(T::TypeId())) {
		return std::static_pointer_cast<T>(object);
	}
	
	// 형변환하려는 타입이 아니면 null 반환
	return nullptr;
}

// 타입 시스템에 제공할 함수를 매크로 구현
#define TYPE_DECLARATIONS(Type, ParentType)					\
	using super = ParentType;								\
protected:													\
	static size_t TypeIdClass()								\
	{														\
		static int runTimeTypeId = 0;						\
		return reinterpret_cast<size_t>(&runTimeTypeId);	\
	}														\
public:														\
	static size_t TypeId()									\
	{														\
		return Type::TypeIdClass();							\
	}														\
	virtual size_t GetType() const override					\
	{														\
		return Type::TypeIdClass();							\
	}														\
	virtual bool Is(size_t id) const override				\
	{														\
		return (id == TypeIdClass()) ? true : ParentType::Is(id);	\
	}