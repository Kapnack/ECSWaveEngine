#pragma once

#include "Export.h"

namespace Wave
{
	template<typename T>
	struct RemoveReference
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveReference<T&>
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveReference<T&&>
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveReference<T*>
	{
		using Type = T*;
	};

	template<typename T>
	struct RemoveReference<T*&>
	{
		using Type = T*;
	};

	template<typename T>
	struct RemoveReference<const T*&>
	{
		using Type = const T*;
	};

	template<typename T>
	struct RemoveConst
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveConst<const T>
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveConst<const T&>
	{
		using Type = T&;
	};

	template<typename T>
	struct RemoveConst<const T&&>
	{
		using Type = T&&;
	};

	template<typename T>
	struct RemoveConst<const T*>
	{
		using Type = T*;
	};

	template<typename T>
	using RemoveConstT = typename RemoveConst<T>::Type;

	template<typename T>
	using RemoveReferenceT = typename RemoveReference<T>::Type;

	class WAVEEXPORT Memory
	{
	public:

		static void* MemoryCopyFoward(void* destination, const void* source, unsigned int size);
		static void* MemoryCopyBackward(void* destination, const void* source, unsigned int size);
		static void* MemoryCopy(void* destination, const void* source, unsigned int size);

		template<typename T, unsigned int value>
		static T* End(T(&array)[value]);

		template<typename T>
		static constexpr RemoveReferenceT<T>&& Move(T&& item) noexcept;

		template<typename RT, typename V>
		static RT* IntegralToBuffer(RT* destination, V value);

		template<typename T>
		static constexpr void Swap(T& item1, T& item2);
	};
}

#include "Memory.tpp"