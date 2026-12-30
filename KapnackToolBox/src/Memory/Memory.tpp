#ifndef WAVE_MEMORY_TPP
#define WAVE_MEMORY_TPP

#include "Memory.h"

#include "Concepts.h"

namespace Wave
{
	template<typename T, unsigned int value>
	T* Memory::End(T(&array)[value])
	{
		return (array + value);
	}
	template<typename T>
	constexpr RemoveReferenceT<T>&& Memory::Move(T&& item) noexcept
	{
		return static_cast<RemoveReferenceT<T>&&>(item);
	}

	template<typename RT, typename V>
	RT* Memory::IntegralToBuffer(RT* destination, V value)
	{

	}

	template<typename T>
	constexpr void Memory::Swap(T& item1, T& item2)
	{
		T tempHelper = item1;
		item1 = item2;
		item2 = tempHelper;
	}
}

#endif