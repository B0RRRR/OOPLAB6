#include "Orc.hpp"
#include "BattleVisitor.hpp"

void Orc::Accept(BattleVisitor& visitor) {
    visitor.Visit(*this);
}