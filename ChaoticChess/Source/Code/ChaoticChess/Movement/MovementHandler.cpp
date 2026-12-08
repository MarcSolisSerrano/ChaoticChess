#include "ChaoticChess/Movement/MovementHandler.h"
#include "ChaoticChess/Board/Coordinate.h"


namespace Movement
{

	bool MovementHandler::IsValidPosition(const Board::Coordinate current, const Board::Coordinate target) const
	{
		for (auto&& forbiddenRule : _forbiddenMovementRules)
		{
			if (forbiddenRule->ContainsPosition(current, target))
			{
				return false;
			}
		}

		for (auto&& allowedRule : _allowedMovementRules)
		{
			if (allowedRule->ContainsPosition(current, target))
			{
				return true;
			}
		}

		return false;
	}

	std::unordered_set<Board::Coordinate> MovementHandler::GetValidPositions(const Board::Coordinate current) const
	{
		std::unordered_set<Board::Coordinate> validPositions;

		for (auto&& allowedRule : _allowedMovementRules)
		{
			allowedRule->OnPositions(current, [&validPositions](const Board::Coordinate coordinate) {validPositions.emplace(coordinate); });
		}

		for (auto&& forbiddenRule : _forbiddenMovementRules)
		{
			forbiddenRule->LoadPositions(current, validPositions);

			for (auto&& forbiddenPositions : forbiddenRule->GetPositions(current))
			{
				validPositions.erase(forbiddenPositions);
			}
		}

		return validPositions;
	}

	void MovementHandler::AllowMovement(std::unique_ptr<MovementRule> movementRule)
	{
		for (auto&& allowedRule : _allowedMovementRules)
		{
			if (allowedRule == movementRule)
			{
				return;
			}
		}

		_allowedMovementRules.push_back(std::move(movementRule));
	}

	void MovementHandler::ForbidMovement(std::unique_ptr<MovementRule> movementRule)
	{
		for (auto&& forbiddenRule : _forbiddenMovementRules)
		{
			if (forbiddenRule == movementRule)
			{
				return;
			}
		}

		_forbiddenMovementRules.push_back(std::move(movementRule));
	}

}