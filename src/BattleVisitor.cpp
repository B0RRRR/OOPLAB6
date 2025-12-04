#include "BattleVisitor.hpp"
#include "Utils.hpp"
#include "Druid.hpp"
#include "Orc.hpp"
#include "SlaveTrader.hpp"

BattleVisitor::BattleVisitor(std::vector<std::unique_ptr<NPC>>& npcs, double range, const std::vector<std::shared_ptr<IObserver>>& observers)
    : npcs_(npcs), range_(range), observers_(observers) {}

void BattleVisitor::Notify(const NPC& attacker, const NPC& defender) {
    for (const auto& obs : observers_) {
        obs->onKill(attacker.getName(), defender.getName());
    }
}

void BattleVisitor::Visit(Druid& attacker) {
}

void BattleVisitor::Visit(Orc& attacker) {
    for (auto& defender : npcs_) {
        if (defender.get() == &attacker || !defender->isAlive()) continue;

        if (Distance(attacker.getX(), attacker.getY(), defender->getX(), defender->getY()) <= range_) {
            defender->kill();
            Notify(attacker, *defender);
        }
    }
}

void BattleVisitor::Visit(SlaveTrader& attacker) {
    for (auto& defender : npcs_) {
        if (defender.get() == &attacker || !defender->isAlive()) continue;

        if (dynamic_cast<Druid*>(defender.get())) {
             if (Distance(attacker.getX(), attacker.getY(), defender->getX(), defender->getY()) <= range_) {
                defender->kill();
                Notify(attacker, *defender);
            }
        }
    }
}