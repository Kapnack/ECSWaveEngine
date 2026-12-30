#ifndef WAVE_WEAK_POINTER_TPP
#define WAVE_WEAK_POINTER_TPP

#include "WeakPointer.h"

namespace Wave
{
	template<typename T>
	WeakPointer<T>::WeakPointer()
	{
		ptr = nullptr;
		ptrCounter = nullptr;
	}

	template<typename T>
	WeakPointer<T>::WeakPointer(const SharedPointer<T>& sharedPointer)
	{
		ptr = sharedPointer.ptr;
		ptrCounter = sharedPointer.ptrCounter;
	}

	template<typename T>
	WeakPointer<T>::~WeakPointer()
	{
	}

	template<typename T>
	unsigned int WeakPointer<T>::GetCounter() const
	{
		return ptrCounter ? *ptrCounter : 0;
	}

	template<typename T>
	bool WeakPointer<T>::IsExpired() const
	{
		return GetCounter() == 0;
	}

	template<typename T>
	SharedPointer<T> WeakPointer<T>::Lock() const
	{
		return SharedPointer<T>(*this);
	}

	template<typename T>
	T* WeakPointer<T>::operator->()
	{
		return ptr;
	}

	template<typename T>
	T& WeakPointer<T>::operator*()
	{
		return *ptr;
	}

	template<typename T>
	WeakPointer<T>& WeakPointer<T>::operator=(const SharedPointer<T>& other)
	{
		ptr = other.ptr;
		ptrCounter = other.ptrCounter;

		return *this;

	}

	template<typename T>
	WeakPointer<T>& WeakPointer<T>::operator=(const WeakPointer<T>& other)
	{
		if (this == &other)
			return *this;

		ptr = other.ptr;
		ptrCounter = other.ptrCounter;

		return *this;
	}
}

#endif