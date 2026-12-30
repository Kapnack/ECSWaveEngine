#pragma once

namespace Wave
{
	template<typename T>
	class Vector final
	{
	private:

		unsigned int reserved;
		unsigned int length;
		T* data;

		void RetargetData(unsigned int size);

	public:

		Vector();
		Vector(unsigned int size);
		Vector(const Vector<T>& other);
		Vector(Vector<T>&& other);
		~Vector();

		void Push_Back(T value);
		void Push_Front(T value);
		void Insert(unsigned int index, const T& value);

		T& Get(unsigned int index) const;

		void Erase(unsigned int index);
		void Erase(T* pointer);

		void Erase(unsigned int inclusiveStartIndex, unsigned int inclusiveEndIndex);
		void Erase(const T* inclusiveStartPtr, const T* inclusiveEndPtr);

		void Reserve(unsigned int size);
		void Resize(unsigned int size);
		void ShrinkToFit();

		int GetCapacity() const;
		int GetLength() const;
		bool IsEmpty() const;

		unsigned int FindIndex(const T& value) const;

		const T* Data_Ptr() const;
		const void* VoidData_Ptr() const;

		const T* begin() const;
		const T* Begin() const;

		const T* end() const;
		const T* End() const;

		void Clear();

		Vector<T>& operator=(Vector<T>&& other) noexcept;
		Vector<T>& operator=(const Vector<T>& other);

		T& operator[](unsigned int index) const;
	};
}

#include "Vector.tpp"