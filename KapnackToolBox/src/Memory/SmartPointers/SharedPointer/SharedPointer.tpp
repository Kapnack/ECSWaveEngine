#ifndef WAVE_SHARED_POINTER_TPP
#define WAVE_SHARED_POINTER_TPP

#include "SharedPointer.h"
#include "WeakPointer.h"

namespace Wave
{
	template<typename T>
	void SharedPointer<T>::Release()
	{
		if (!ptrCounter)
			return;

		--*ptrCounter;

		if (*ptrCounter > 0)
			return;

		delete ptrCounter;
		delete ptr;
	}

	template<typename T>
	SharedPointer<T>::SharedPointer()
	{
		ptr = nullptr;
		ptrCounter = nullptr;
	}

	template<typename T>
	SharedPointer<T>::SharedPointer(T* pointer)
	{
		if (!pointer)
			return;

		this->ptr = pointer;
		this->ptrCounter = new unsigned int(1);
	}

	template<typename T>
	SharedPointer<T>::SharedPointer(const SharedPointer<T>& other)
	{
		if (!other.ptr)
			return;

		ptr = other.ptr;
		ptrCounter = other.ptrCounter;

		++*ptrCounter;
	}

	template<typename T>
	SharedPointer<T>::SharedPointer(const WeakPointer<T>& weakPointer)
	{
		if (!weakPointer.ptr)
			return;

		ptr = weakPointer.ptr;
		ptrCounter = weakPointer.ptrCounter;

		++*ptrCounter;
	}

	template<typename T>
	SharedPointer<T>::SharedPointer(SharedPointer<T>&& other) noexcept
	{
		ptr = other.ptr;
		ptrCounter = other.ptrCounter;

		other.ptr = nullptr;
		other.ptrCounter = nullptr;
	}

	template<typename T>
	SharedPointer<T>::~SharedPointer()
	{
		Release();
	}

	template<typename T>
	unsigned int SharedPointer<T>::GetCounter() const
	{
		return ptrCounter ? *ptrCounter : 0;
	}

	template<typename T>
	SharedPointer<T>& SharedPointer<T>::operator=(const SharedPointer<T>& other)
	{
		if (this == &other)
			return *this;

		Release();

		ptr = other.ptr;
		ptrCounter = other.ptrCounter;

		if (ptrCounter)
			++*ptrCounter;

		return *this;
	}

	template<typename T>
	T* SharedPointer<T>::operator->()
	{
		return ptr;
	}

	template<typename T>
	T& SharedPointer<T>::operator*()
	{
		return *ptr;
	}
}

#endif