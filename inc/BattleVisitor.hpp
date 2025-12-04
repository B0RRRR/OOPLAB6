#pragma once

#include <vector>
#include <memory>

#include "NPC.hpp"
#include "Observer.hpp"

class Druid;
class Orc;
class SlaveTrader;

class BattleVisitor {
public:
    BattleVisitor(std::vector<std::unique_ptr<NPC>>& npcs, double range, const std::vector<std::shared_ptr<IObserver>>& observers);

    void Visit(Druid& attacker);
    void Visit(Orc& attacker);
    void Visit(SlaveTrader& attacker);

private:
    std::vector<std::unique_ptr<NPC>>& npcs_;
    double range_;
    const std::vector<std::shared_ptr<IObserver>>& observers_;

    void Notify(const NPC& attacker, const NPC& defender);
};