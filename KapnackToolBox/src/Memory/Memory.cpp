#include "Memory.h"

namespace Wave 
{
	void* Memory::MemoryCopyFoward(void* destination, const void* source, unsigned int size)
	{
		unsigned char* dest = static_cast<unsigned char*>(destination);
		const unsigned char* src = static_cast<const unsigned char*>(source);

		while (size--)
			*(dest++) = *(src++);

		return destination;
	}

	void* Memory::MemoryCopyBackward(void* destination, const void* source, unsigned int size)
	{
		unsigned char* dest = static_cast<unsigned char*>(destination);
		const unsigned char* src = static_cast<const unsigned char*>(source);

		while (size--)
			*(dest + size) = *(src + size);

		return destination;
	}

	void* Memory::MemoryCopy(void* destination, const void* source, unsigned int size)
	{
		if (destination <= source)
			return MemoryCopyFoward(destination, source, size);
		else
			return MemoryCopyBackward(destination, source, size);
	}
}