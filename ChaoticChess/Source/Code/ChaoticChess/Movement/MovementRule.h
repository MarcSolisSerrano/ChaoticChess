#pragma once
#include <vector>

#include "ChaoticChess/Movement/MovementDefinitions.h"


namespace Board
{
	struct Coordinate;
}

namespace Movement
{
	class MovementRule
	{
	public:
		virtual ~MovementRule() = default;
		virtual bool ContainsPosition(const Board::Coordinate current, const Board::Coordinate target) const = 0;
		virtual std::vector<Board::Coordinate> GetPositions(const Board::Coordinate current) const = 0;

		friend bool operator==(const MovementRule& lhs, const MovementRule& rhs) noexcept;

		const Turn targetTurn;	//Applies until this turn (inclusive)

	protected:
		MovementRule(const Turn targetTurn) noexcept;

		virtual std::string GetId() const noexcept = 0;
	};


	bool operator==(const MovementRule& lhs, const MovementRule& rhs) noexcept
	{
		return lhs.targetTurn == rhs.targetTurn && lhs.GetId() == rhs.GetId();
	}
}