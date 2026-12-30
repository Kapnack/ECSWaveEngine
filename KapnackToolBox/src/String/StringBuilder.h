#pragma once

#include "String.h"
#include "Concepts.h"
#include "Memory/Memory.h"


namespace Wave
{
	template<typename T>
	concept StringType =
		IsSameV<RemoveReferenceT<T>, const char*> ||
		IsSameV<RemoveReferenceT<T>, char*> ||
		IsSameV<RemoveReferenceT<T>, char> ||
		IsSameV<RemoveReferenceT<T>, String>;

	class StringBuilder
	{
	private:

		static char* CopyData(char* destiny, const String& source);
		static char* CopyData(char* destiny, const char* source);
		static char* CopyData(char* destiny, char source);

	public:

		template<StringType... T>
		static String Build(const T&... str);
	};

	template<StringType... T>
	String StringBuilder::Build(const T&... str)
	{
		const unsigned int length = (... + String::Length(str));

		char* newData = new char[length + 1];
		char* cursor = newData;

		((cursor = CopyData(cursor, str)), ...);
		*cursor = '\0';

		return String(newData, length);
	}

	char* StringBuilder::CopyData(char* destination, char source)
	{
		*destination = source;
		return destination + 1;
	}

	char* StringBuilder::CopyData(char* destination, const char* source)
	{
		const unsigned int n = String::Length(source);
		Memory::MemoryCopyFoward(destination, source, n);
		return destination + n;
	}

	char* StringBuilder::CopyData(char* destination, const String& source)
	{
		Memory::MemoryCopyFoward(destination, source.data, source.length);
		return destination + source.length;
	}
}