#pragma once

namespace Wave
{
	template<typename T>
	class WeakPointer;

	template<typename T>
	class SharedPointer final
	{
	private:

		T* ptr;
		unsigned int* ptrCounter;

		void Release();

	public:

		SharedPointer();
		SharedPointer(T* pointer);
		SharedPointer(const SharedPointer<T>& pointer);
		SharedPointer(const WeakPointer<T>& weakPointer);
		SharedPointer(SharedPointer<T>&& pointer) noexcept;
		~SharedPointer();

		unsigned int GetCounter() const;

		SharedPointer<T>& operator=(const SharedPointer<T>& other);

		T* operator->();
		T& operator*();
	};
}

#include "SharedPointer.tpp"