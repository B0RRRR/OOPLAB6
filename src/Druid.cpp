#include "Druid.hpp"
#include "BattleVisitor.hpp"

void Druid::Accept(BattleVisitor& visitor) {
    visitor.Visit(*this);
}