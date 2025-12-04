#pragma once

#include "NPC.hpp"

class Druid : public NPC {
public:
    Druid(std::string name, double x, double y) : NPC("Druid", std::move(name), x, y) {}
    void Accept(BattleVisitor& visitor) override;
};