#pragma once
#include <vector>
#include <memory>
#include <unordered_set>

#include "ChaoticChess/Movement/MovementRule.h"
#include "ChaoticChess/Movement/MovementDefinitions.h"
#include "ChaoticChess/Utils/Container/SortedVector.h"
#include "ChaoticChess/Utils/Notification/NotificationHandler.h"


namespace Movement
{
	class MovementHandler
	{
		using MovementRuleContainer = Utils::Container::SortedVector<std::unique_ptr<MovementRule>>;

	public:
		[[nodiscard]] bool IsValidPosition(const Board::Coordinate current, const Board::Coordinate target) const;
		[[nodiscard]] std::unordered_set<Board::Coordinate> GetValidPositions(const Board::Coordinate current) const;
		void AllowMovement(std::unique_ptr<MovementRule> movementRule);
		void ForbidMovement(std::unique_ptr<MovementRule> movementRule);

	private:

		MovementRuleContainer _allowedMovementRules;	// Container must be sorted by MovementRule::targetTurn (descending order)
		MovementRuleContainer _forbiddenMovementRules;	// Container must be sorted by MovementRule::targetTurn (descending order)
		std::vector<Utils::Notification::NotificationHandler<Turn>> _turnSubscriptions;
	};
}


