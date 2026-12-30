#pragma once

#include "Memory/SmartPointers/SharedPointer/SharedPointer.h"

namespace Wave
{
	template<typename T>
	class WeakPointer final
	{
	private:

		T* ptr;
		int* ptrCounter;

	public:

		WeakPointer();
		WeakPointer(const SharedPointer<T>& sharedPointer);
		~WeakPointer();

		unsigned int GetCounter() const;

		bool IsExpired() const;

		SharedPointer<T> Lock() const;

		T* operator->();
		T& operator*();

		WeakPointer<T>& operator=(const SharedPointer<T>& other);
		WeakPointer<T>& operator=(const WeakPointer<T>& other);
	};
}

#include "WeakPointer.tpp"