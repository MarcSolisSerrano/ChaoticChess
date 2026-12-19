#pragma once
#include <functional>

#include "ChaoticChess/Movement/MovementDefinitions.h"
#include "ChaoticChess/Board/Coordinate.h"

namespace Movement
{
	class MovementRule
	{
	public:
		virtual ~MovementRule() = default;
		virtual bool ContainsPosition(const Board::Coordinate current, const Board::Coordinate target) const = 0;
		// Execute action per position
		virtual void OnPositions(const Board::Coordinate current, std::function<void(const Board::Coordinate)> action) const = 0;

		friend bool operator<(const MovementRule& lhs, const MovementRule& rhs) noexcept;
		friend bool operator==(const MovementRule& lhs, const MovementRule& rhs) noexcept;
		friend bool operator>(const MovementRule& lhs, const MovementRule& rhs) noexcept;

		const Turn targetTurn;	//Applies until this turn (inclusive)

	protected:
		MovementRule(const Turn targetTurn) noexcept;

		virtual std::string GetId() const noexcept = 0;
	};

	inline bool operator<(const MovementRule& lhs, const MovementRule& rhs) noexcept
	{
		return lhs.targetTurn < rhs.targetTurn;
	}

	inline bool operator==(const MovementRule& lhs, const MovementRule& rhs) noexcept
	{
		return lhs.targetTurn == rhs.targetTurn && lhs.GetId() == rhs.GetId();
	}

	inline bool operator>(const MovementRule& lhs, const MovementRule& rhs) noexcept
	{
		return lhs.targetTurn > rhs.targetTurn;
	}
}