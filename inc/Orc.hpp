#pragma once

#include "NPC.hpp"

class Orc : public NPC {
public:
    Orc(std::string name, double x, double y) : NPC("Orc", std::move(name), x, y) {}
    void Accept(BattleVisitor& visitor) override;
};