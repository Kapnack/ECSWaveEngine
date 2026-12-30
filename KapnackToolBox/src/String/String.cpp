#include "String.h"

#include "Memory/Memory.h"
#include "WaveMath/WaveMath/WaveMath.h"

namespace Wave
{
	String::String(char* str, unsigned int length)
	{
		data = str;
		this->length = length;
	}

	String::String()
	{
		length = 0;
		data = new char[1];
		*data = '\0';
	}

	String::String(const char* str)
	{
		if (!str)
			str = "";

		length = Length(str);
		data = new char[length + 1];
		Memory::MemoryCopyFoward(data, str, length + 1);
	}

	String::String(const String& other)
	{
		length = other.length;
		data = new char[length + 1];
		Memory::MemoryCopyFoward(data, other.data, length + 1);
	}

	String::String(String&& other) noexcept
	{
		data = other.data;
		length = other.length;

		other.data = nullptr;
		other.length = 0;
	}

	String::~String()
	{
		if (!data)
			return;

		delete[] data;
	}

	unsigned int String::Compare(const String& other) const
	{
		if (this == &other)
			return 0;

		const unsigned int minLength = WaveMath::MinUI(length, other.length);

		for (unsigned int i = 0; i < minLength; ++i)
			if ((*this)[i] != other[i])
				return i;

		return 0;
	}

	unsigned int String::Compare(const char* str) const
	{
		const unsigned int minLength = WaveMath::MinUI(length, Length(str));

		for (unsigned int i = 0; i < minLength; ++i)
			if ((*this)[i] != str[i])
				return i;

		return 0;
	}

	unsigned int String::Length(const char* data)
	{
		const char* end = data;

		while (*end != '\0')
			++end;

		return static_cast<unsigned int>(end - data);
	}

	unsigned int String::Length(const String& data)
	{
		return data.length;
	}

	unsigned int String::Length(const char data)
	{
		return 1;
	}

	String& String::operator=(const String& other)
	{
		delete[] data;

		length = other.length;

		data = new char[length + 1];

		Memory::MemoryCopyFoward(data, other.data, length + 1);

		return *this;
	}

	String& String::operator=(String&& other) noexcept
	{
		delete[] data;

		length = other.length;
		data = other.data;

		other.length = 0;
		other.data = nullptr;

		return *this;
	}

	String String::operator+(const String& other) const
	{
		const unsigned int newLength = length + other.length;
		char* newData = new char[newLength + 1];

		Memory::MemoryCopyFoward(newData, data, length);
		Memory::MemoryCopyFoward(newData + length, other.data, other.length + 1);

		return String(newData, newLength);
	}

	String String::operator+(const char* str) const
	{
		const unsigned int strLength = Length(str);
		const unsigned int newLength = length + strLength;

		char* newData = new char[newLength + 1];

		Memory::MemoryCopyFoward(newData, data, length);
		Memory::MemoryCopyFoward(newData + length, str, strLength + 1);

		return String(newData, newLength);
	}

	String String::operator+(const char c) const
	{
		const unsigned int newLength = length + 2;
		char* newData = new char[newLength];

		Memory::MemoryCopyFoward(newData, data, length);

		*(newData + length) = c;
		*(newData + length + 1) = '\0';

		return String(newData, newLength);

	}

	String operator+(const char* str, const String& string)
	{
		return string + str;
	}

	String operator+(const char c, const String& string)
	{
		return string + c;
	}

	String& String::operator+=(const String& other)
	{
		return *this = *this + other;
	}

	String& String::operator+=(const char* str)
	{
		return *this = *this + str;
	}

	String& String::operator+=(const char c)
	{
		return *this = *this + c;
	}

	bool String::operator==(const String& other) const
	{
		if (this == &other)
			return true;

		if (length != other.length)
			return false;

		for (unsigned int i = 0; i < length; i++)
			if ((*this)[i] != other[i])
				return false;

		return true;
	}

	bool String::operator!=(const String& other) const
	{
		return !(*this == other);
	}

	char& String::operator[](unsigned int index) const
	{
		return *(data + index);
	}

	const char* String::C_Str() const
	{
		return data;
	}

	unsigned int String::GetLength() const
	{
		return length;
	}
}