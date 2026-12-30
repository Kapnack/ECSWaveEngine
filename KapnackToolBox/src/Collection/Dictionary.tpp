#ifndef WAVE_DICTIONARY_TPP
#define WAVE_DICTIONARY_TPP

#include "Dictionary.h"

#include "Vector.h"

namespace Wave
{
	template<typename K, typename V>
	void Dictionary<K, V>::RemoveIndex(unsigned int index)
	{
		keys.Erase(index);
		values.Erase(index);
	}

	template<typename K, typename V>
	void Dictionary<K, V>::Get(unsigned int index)
	{
		return values[index];
	}

	template<typename K, typename V>
	void Dictionary<K, V>::Add(K key, V value)
	{
		keys.Push_Back(key);
		values.Push_Back(value);
	}

	template<typename K, typename V>
	V& Dictionary<K, V>::Get(const K& key) const
	{
		const unsigned int index = keys.FindIndex(key);

		return Get[index];
	}

	template<typename K, typename V>
	void Dictionary<K, V>::Remove(const K& key)
	{
		RemoveIndex(values.FindIndex(key));
	}

	template<typename K, typename V>
	void Dictionary<K, V>::Remove(const K& key, V& value)
	{
		const unsigned int index = values.FindIndex(key);

		value = Get(index);
		RemoveIndex(index);
	}

	template<typename K, typename V>
	bool Dictionary<K, V>::Contains(const K& key) const
	{
		return keys.FindIndex(key) != keys.GetLength();
	}

	template<typename K, typename V>
	const Vector<K>& Dictionary<K, V>::GetKeys() const
	{
		return keys;
	}

	template<typename K, typename V>
	const Vector<V>& Dictionary<K, V>::GetValues() const
	{
		return values;
	}

	template<typename K, typename V>
	V& Dictionary<K, V>::operator[](const K& key) const
	{
		return Get(key);
	}
}

#endif