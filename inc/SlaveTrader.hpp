#pragma once

#include "NPC.hpp"

class SlaveTrader : public NPC {
public:
    SlaveTrader(std::string name, double x, double y) : NPC("SlaveTrader", std::move(name), x, y) {}
    void Accept(BattleVisitor& visitor) override;
};