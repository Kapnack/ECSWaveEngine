#pragma once

namespace Wave
{
	template<typename T>
	struct RemoveCV
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveCV<volatile T&&>
	{
		using Type = T&&;
	};

	template<typename T>
	struct RemoveCV<const T&&>
	{
		using Type = T&&;
	};

	template<typename T>
	struct RemoveCV<const volatile T&&>
	{
		using Type = T&&;
	};

	template<typename T>
	struct RemoveCV<volatile T>
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveCV<const T>
	{
		using Type = T;
	};

	template<typename T>
	struct RemoveCV<const volatile T>
	{
		using Type = T;
	};

	template<typename T>
	struct SignedBase
	{
		static constexpr bool Signed = static_cast<T>(-1) > static_cast<T>(0);
		static constexpr bool Unsigned = !Signed;
	};


	template <typename T>
	using RemoveCVT = typename RemoveCV<T>::Type;

	template <typename T>
	using IsSigenedV = typename SignedBase<T>::IsSigned;

	template <typename T>
	using IsUnsigenedV = typename SignedBase<T>::Unsigned;

	template <typename T>
	inline constexpr bool IsUnsigenedVT = IsUnsigenedV<T>::Unsigned;

	template<typename T>
	concept IsUnsignedT = IsUnsigenedVT<T>;

	template <typename T>
	inline constexpr bool IsSigenedVT = IsUnsigenedV<T>::Signed;

	template<typename T>
	concept IsSignedT = IsSigenedVT<T>;

	template <typename, typename>
	inline constexpr bool IsSameV = false;

	template <typename T>
	inline constexpr bool IsSameV<T, T> = true;

	template<typename T, typename... Types>
	inline constexpr bool IsAnyOfV = (IsSameV<T, Types> || ...);

	template<typename T>
	inline constexpr bool IsIntegralV = IsAnyOfV<RemoveCVT<T>, int, char16_t,
#ifdef __cpp_char8_t
		char8_t,
#endif
		char32_t, short, unsigned short, int, unsigned int, long, unsigned long, long long, unsigned long long>;

	template<typename T>
	concept IsIntegralVT = IsIntegralV<T>;

	template<typename T>
	inline constexpr bool IsFloatingPointV = IsAnyOfV<RemoveCVT<T>, float, double, long double>;

	template<typename T>
	inline constexpr bool IsArithmeticV = IsIntegralV<T> || IsFloatingPointV<T>;
}