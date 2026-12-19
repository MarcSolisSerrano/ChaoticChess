#pragma once
#include <cstdint>
#include <limits>
#include <bitset>

#include "ChaoticChess/Utils/Type/TypeOperations.h"


namespace Board
{
	struct Coordinate 
	{
		uint8_t x{ std::numeric_limits<uint8_t>::max() };
		uint8_t y{ std::numeric_limits<uint8_t>::max() };

		constexpr Coordinate() noexcept = default;
		constexpr Coordinate(uint8_t x, uint8_t y) noexcept;

		constexpr Coordinate(const Coordinate& other) noexcept = default;
		constexpr Coordinate& operator=(const Coordinate& other) noexcept = default;
		constexpr Coordinate(Coordinate&& other) noexcept;
		constexpr Coordinate& operator=(Coordinate&& other) = delete;

		static const Coordinate Invalid;

		friend constexpr bool operator==(const Coordinate& lhs, const Coordinate& rhs) noexcept;
		friend constexpr bool operator!=(const Coordinate& lhs, const Coordinate& rhs) noexcept;
		friend constexpr bool operator<(const Coordinate& lhs, const Coordinate& rhs);
	};

	constexpr Coordinate Coordinate::Invalid{};

	constexpr Coordinate::Coordinate(uint8_t x, uint8_t y) noexcept : x(x), y(y)
	{}

	constexpr Coordinate::Coordinate(Coordinate&& other) noexcept : x(std::move(other.x)), y(std::move(other.y))
	{}

	constexpr bool operator==(const Coordinate& lhs, const Coordinate& rhs) noexcept
	{
		return lhs.x == rhs.x && lhs.y == rhs.y;
	}

	constexpr bool operator!=(const Coordinate& lhs, const Coordinate& rhs) noexcept
	{
		return !(lhs == rhs);
	}

	constexpr bool operator<(const Coordinate& lhs, const Coordinate& rhs)
	{
		using type = Utils::Type::RawType<sizeof(lhs.x) + sizeof(rhs.y)>::type;

		return (static_cast<type>(lhs.x) << Utils::Type::BitsSizeOf<decltype(lhs.y)>() | static_cast<type>(lhs.y)) <
			(static_cast<type>(rhs.x) << Utils::Type::BitsSizeOf<decltype(rhs.y)>() | static_cast<type>(rhs.y));
	}

}

namespace std
{
	template<>
	struct hash<Board::Coordinate>
	{
		constexpr size_t operator()(const Board::Coordinate& coordinate) const noexcept
		{
			uint32_t hash {(uint32_t{coordinate.x} << Utils::Type::BitsSizeOf<decltype(coordinate.y)>()) | coordinate.y}; // 16-bit packed key
			// MurmurHash3 fmix32: every step is a bijection on 32 bits
			hash ^= hash >> 16;
			hash *= 0x85ebca6bu;
			hash ^= hash >> 13;
			hash *= 0xc2b2ae35u;
			hash ^= hash >> 16;
			return hash;
		}
	};
}