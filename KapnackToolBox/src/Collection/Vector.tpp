#ifndef WAVE_VECTOR_TPP
#define WAVE_VECTOR_TPP

#include "Vector.h"

#include "Memory/Memory.h"

namespace Wave
{
	template<typename T>
	void Vector<T>::RetargetData(unsigned int size)
	{
		reserved = size;

		T* tempData = data;
		data = new T[reserved];

		if (!tempData)
			return;

		Memory::MemoryCopyFoward(data, tempData, sizeof(T) * length);

		delete[] tempData;
	}

	template<typename T>
	Vector<T>::Vector()
	{
		length = 0;
		reserved = 0;
		data = nullptr;
	}

	template<typename T>
	Vector<T>::Vector(unsigned int size)
	{
		length = 0;
		reserved = 0;
		RetargetData(size);
	}

	template<typename T>
	Vector<T>::Vector(const Vector<T>& other)
	{
		reserved = other.reserved;
		length = other.length;

		data = new T[reserved];

		Memory::MemoryCopyFoward(data, other.data, sizeof(T) * length);
	}

	template<typename T>
	Vector<T>::Vector(Vector<T>&& other)
	{
		reserved = other.reserved;
		length = other.length;
		data = other.data;

		other.reserved = 0;
		other.length = 0;
		other.data = nullptr;
	}

	template<typename T>
	Vector<T>::~Vector()
	{
		if (!data)
			return;

		delete[] data;
	}

	template<typename T>
	void Vector<T>::Push_Back(T value)
	{
		if (length + 1 > reserved)
			RetargetData((reserved + 1) * 2);

		*(data + length) = value;
		++length;
	}

	template<typename T>
	void Vector<T>::Push_Front(T value)
	{
		if (length + 1 > reserved)
			RetargetData((reserved + 1) * 2);

		Memory::MemoryCopyBackward(data + 1, data, sizeof(T) * length);

		*data = value;
		++length;
	}

	template<typename T>
	void Vector<T>::Insert(unsigned int index, const T& value)
	{
		if (index > length)
			return; //throw std::out_of_range("");

		if (length + 1 > reserved)
			RetargetData((reserved + 1) * 2);

		Memory::MemoryCopyBackward(data + index + 1, data + index, sizeof(T) * (length - index));

		*(data + index) = value;
		++length;
	}

	template<typename T>
	T& Vector<T>::Get(unsigned int index) const
	{
		return *(data + index);
	}

	template<typename T>
	void Vector<T>::Erase(unsigned int index)
	{
		--length;
		Memory::MemoryCopyFoward(data + index, data + index + 1, sizeof(T) * (length - index));
	}

	template<typename T>
	void Vector<T>::Erase(T* pointer)
	{
		Erase(static_cast<unsigned int>(pointer - data));
	}

	template<typename T>
	void Vector<T>::Erase(unsigned int inclusiveStartIndex, unsigned int inclusiveEndIndex)
	{
		const unsigned int rangeToRemove = inclusiveEndIndex + 1 - inclusiveStartIndex;

		length -= rangeToRemove;
		Memory::MemoryCopyFoward(data + inclusiveStartIndex, data + inclusiveEndIndex + 1, sizeof(T) * length);
	}

	template<typename T>
	void Vector<T>::Erase(const T* inclusiveStartPtr, const T* inclusiveEndPtr)
	{
		Erase(static_cast<unsigned int>(inclusiveStartPtr - data), static_cast<unsigned int>(inclusiveEndPtr - data));
	}

	template<typename T>
	void Vector<T>::Reserve(unsigned int size)
	{
		if (size <= reserved)
			return;

		RetargetData(size);
	}

	template<typename T>
	void Vector<T>::Resize(unsigned int size)
	{
		length = size;

		if (size > reserved)
			RetargetData(size);
	}

	template<typename T>
	void Vector<T>::ShrinkToFit()
	{
		RetargetData(length);
	}

	template<typename T>
	int Vector<T>::GetCapacity() const
	{
		return reserved;
	}

	template<typename T>
	int Vector<T>::GetLength() const
	{
		return length;
	}

	template<typename T>
	bool Vector<T>::IsEmpty() const
	{
		return length > 0;
	}

	template<typename T>
	unsigned int Vector<T>::FindIndex(const T& value) const
	{
		for (int i = 0; i < length; ++i)
			if (*(data + i) == value)
				return i;

		return length;
	}

	template<typename T>
	const T* Vector<T>::Data_Ptr() const
	{
		return data;
	}

	template<typename T>
	const void* Vector<T>::VoidData_Ptr() const
	{
		return Data_Ptr();
	}

	template<typename T>
	const T* Vector<T>::begin() const
	{
		return Begin();
	}

	template<typename T>
	const T* Vector<T>::Begin() const
	{
		return data;
	}

	template<typename T>
	const T* Vector<T>::end() const
	{
		return End();
	}


	template<typename T>
	const T* Vector<T>::End() const
	{
		return data + length;
	}

	template<typename T>
	void Vector<T>::Clear()
	{
		length = 0;
	}

	template<typename T>
	Vector<T>& Vector<T>::operator=(Vector<T>&& other) noexcept
	{
		if (this == &other)
			return *this;

		if (data)
			delete[] data;

		reserved = other.reserved;
		length = other.length;
		data = other.data;

		other.reserved = 0;
		other.length = 0;
		other.data = nullptr;

		return *this;
	}

	template<typename T>
	Vector<T>& Vector<T>::operator=(const Vector<T>& other)
	{
		if (this == &other)
			return *this;

		if (data)
			delete[]data;

		reserved = other.reserved;
		length = other.length;

		data = new T[reserved];

		Memory::MemoryCopyFoward(data, other.data, sizeof(T) * length);

		return *this;
	}

	template<typename T>
	T& Vector<T>::operator[](unsigned int index) const
	{
		return Get(index);
	}
}

#endif