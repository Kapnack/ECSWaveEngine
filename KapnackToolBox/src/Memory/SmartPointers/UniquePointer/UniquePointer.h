#pragma once

namespace Wave
{
	template<typename T>
	class UniquePointer final
	{
	private:

		T* ptr;

	public:

		UniquePointer();
		UniquePointer(T* pointer);
		UniquePointer(UniquePointer<T>&& other) noexcept;
		UniquePointer(const UniquePointer<T>& other) = delete;
		~UniquePointer();

		template<typename... Arg>
		static UniquePointer<T> Make(Arg&&... args);

		T& operator*();
		T* operator->();

		UniquePointer<T>& operator=(const UniquePointer<T>& other) = delete;
	};
}

#include "UniquePointer.tpp"