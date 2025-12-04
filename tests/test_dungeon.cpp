#include <gtest/gtest.h>

#include <memory>
#include <vector>
#include <fstream>

#include "NPC.hpp"
#include "Druid.hpp"
#include "Orc.hpp"
#include "SlaveTrader.hpp"
#include "NPCFactory.hpp"
#include "BattleVisitor.hpp"
#include "Dungeon.hpp"
#include "Observer.hpp"

class MockObserver : public IObserver {
public:
    std::vector<std::pair<std::string, std::string>> killLog;

    void onKill(const std::string& killer, const std::string& victim) override {
        killLog.push_back({killer, victim});
    }
};

TEST(NPCFactoryTest, CreatesCorrectTypes) {
    auto npc1 = NPCFactory::CreateNPC("druid", "Elf", 10, 10);
    EXPECT_EQ(npc1->getType(), "Druid");
    EXPECT_EQ(npc1->getName(), "Elf");

    auto npc2 = NPCFactory::CreateNPC("orc", "Zog", 20, 20);
    EXPECT_EQ(npc2->getType(), "Orc");

    auto npc3 = NPCFactory::CreateNPC("slave_trader", "Bob", 30, 30);
    EXPECT_EQ(npc3->getType(), "SlaveTrader");
}

TEST(NPCFactoryTest, ThrowsOnUnknownType) {
    EXPECT_THROW(NPCFactory::CreateNPC("alien", "X", 0, 0), std::runtime_error);
}

TEST(BattleTest, OrcKillsDruidInRange) {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<IObserver>> observers;
    
    
    npcs.push_back(std::make_unique<Orc>("Killer", 0, 0));
    npcs.push_back(std::make_unique<Druid>("Victim", 10, 0));

    BattleVisitor visitor(npcs, 20.0, observers);
    
    npcs[0]->Accept(visitor);

    EXPECT_TRUE(npcs[0]->isAlive());
    EXPECT_FALSE(npcs[1]->isAlive());
}


TEST(BattleTest, OrcMissesDruidOutOfRange) {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<IObserver>> observers;

    npcs.push_back(std::make_unique<Orc>("Killer", 0, 0));
    npcs.push_back(std::make_unique<Druid>("Lucky", 100, 0));

    BattleVisitor visitor(npcs, 50.0, observers);
    
    npcs[0]->Accept(visitor);

    EXPECT_TRUE(npcs[1]->isAlive());
}

TEST(BattleTest, SlaveTraderKillsDruid) {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<IObserver>> observers;

    npcs.push_back(std::make_unique<SlaveTrader>("Trader", 0, 0));
    npcs.push_back(std::make_unique<Druid>("Victim", 5, 5));

    BattleVisitor visitor(npcs, 10.0, observers);
    
    npcs[0]->Accept(visitor);

    EXPECT_FALSE(npcs[1]->isAlive());
}

TEST(BattleTest, SlaveTraderDoesNotKillOrc) {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<IObserver>> observers;

    npcs.push_back(std::make_unique<SlaveTrader>("Trader", 0, 0));
    npcs.push_back(std::make_unique<Orc>("StrongOne", 5, 5));

    BattleVisitor visitor(npcs, 10.0, observers);
    
    npcs[0]->Accept(visitor);

    EXPECT_TRUE(npcs[1]->isAlive());
}

TEST(BattleTest, DruidIsPeaceful) {
    std::vector<std::unique_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<IObserver>> observers;

    npcs.push_back(std::make_unique<Druid>("Hippie", 0, 0));
    npcs.push_back(std::make_unique<Orc>("Enemy", 5, 5));

    BattleVisitor visitor(npcs, 100.0, observers);
    
    npcs[0]->Accept(visitor);

    EXPECT_TRUE(npcs[1]->isAlive());
}

TEST(ObserverTest, ObserverNotifiedOnKill) {
    Dungeon dungeon;
    auto mockObs = std::make_shared<MockObserver>();
    dungeon.AddObserver(mockObs);

    dungeon.AddNPC(std::make_unique<Orc>("Orc1", 0, 0));
    dungeon.AddNPC(std::make_unique<Druid>("Druid1", 5, 0));

    dungeon.Battle(10.0);

    ASSERT_EQ(mockObs->killLog.size(), 1);
    EXPECT_EQ(mockObs->killLog[0].first, "Orc1");
    EXPECT_EQ(mockObs->killLog[0].second, "Druid1");
}

TEST(IOTest, SaveAndLoadPreservesData) {
    std::string filename = "test_dungeon.txt";
    
    {
        Dungeon d1;
        d1.AddNPC(NPCFactory::CreateNPC("Orc", "Original", 100, 200));
        d1.SaveToFile(filename);
    }

    Dungeon d2;
    d2.LoadFromFile(filename);
    
    
    d2.AddNPC(NPCFactory::CreateNPC("Druid", "Victim", 101, 200));
    auto mockObs = std::make_shared<MockObserver>();
    d2.AddObserver(mockObs);
    
    d2.Battle(10.0);
    
    ASSERT_EQ(mockObs->killLog.size(), 1);
    EXPECT_EQ(mockObs->killLog[0].first, "Original");
    
    std::remove(filename.c_str());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}