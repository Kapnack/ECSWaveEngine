#pragma once

#include "Vector.h"

namespace Wave
{
	template<typename K, typename V>
	class Dictionary final
	{
	private:

		Vector<K> keys;
		Vector<V> values;

		void RemoveIndex(unsigned int index);
		void Get(unsigned int index);

	public:

		void Add(K key, V value);

		V& Get(const K& key) const;

		void Remove(const K& key);
		void Remove(const K& key, V& value);

		bool Contains(const K& key) const;

		const Vector<K>& GetKeys() const;
		const Vector<V>& GetValues() const;

		V& operator[](const K& key) const;
	};
}

#include "Dictionary.tpp"