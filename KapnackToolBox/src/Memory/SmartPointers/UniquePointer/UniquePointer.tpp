#ifndef WAVE_UNIQUE_POINTER_TPP
#define WAVE_UNIQUE_POINTER_TPP

#include "UniquePointer.h"

namespace Wave
{
	template<typename T>
	UniquePointer<T>::UniquePointer()
	{
		ptr = nullptr;
	}

	template<typename T>
	UniquePointer<T>::UniquePointer(T* pointer)
	{
		ptr = pointer;
	}

	template<typename T>
	UniquePointer<T>::UniquePointer(UniquePointer<T>&& other) noexcept
	{
		ptr = other.ptr;
		other.ptr = nullptr;
	}

	template<typename T>
	UniquePointer<T>::~UniquePointer()
	{
		if (!ptr)
			return;

		delete ptr;
	}

	template<typename T>
	T& UniquePointer<T>::operator*()
	{
		return *ptr;
	}

	template<typename T>
	T* UniquePointer<T>::operator->()
	{
		return ptr;
	}

	template<typename T>
	template<typename ...Arg>
	UniquePointer<T> UniquePointer<T>::Make(Arg&&... args)
	{
		return UniquePointer<T>(new T(args...));
	}
}

#endif

