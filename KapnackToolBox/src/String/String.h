#pragma once

#include "Export.h"

#include "Concepts.h"
#include "Memory/Memory.h"

namespace Wave
{
	class StringBuilder;

	class WAVEEXPORT String final
	{
	private:

		unsigned int length;
		char* data;

		String(char* str, unsigned int length);

		friend class StringBuilder;

	public:

		String();
		String(const char* str);
		String(const String& other);
		String(String&& other) noexcept;

		~String();

		unsigned int Compare(const String& other) const;
		unsigned int Compare(const char* str) const;

		const char* C_Str() const;
		unsigned int GetLength() const;

		static unsigned int Length(const char* data);
		static unsigned int Length(const String& data);
		static unsigned int Length(const char data);

		String& operator=(const String& other);
		String& operator=(String&& other) noexcept;

		String operator+(const String& other) const;
		String operator+(const char* str) const;
		String operator+(const char c) const;
		friend String operator+(const char* str, const String& string);
		friend String operator+(const char c, const String& string);

		String& operator+=(const String& other);
		String& operator+=(const char* str);
		String& operator+=(const char c);

		bool operator==(const String& other) const;
		bool operator!=(const String& other) const;

		char& operator[](unsigned int index) const;
	};
}