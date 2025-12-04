#include "SlaveTrader.hpp"
#include "BattleVisitor.hpp"

void SlaveTrader::Accept(BattleVisitor& visitor) {
    visitor.Visit(*this);
}