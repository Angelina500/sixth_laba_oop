#include "gtest/gtest.h"
#include "npc.h"
#include "factory.h"
#include "dungeon_editor.h"
#include "observer.h"
#include "visitor.h"
#include <fstream>
#include <string>

TEST(NPCTest, CreationAndProperties) {
    auto robber = NPCFactory::createNPC("Robber", "Rob1", 10, 20);
    EXPECT_EQ(robber->getType(), "Robber");
    EXPECT_EQ(robber->getName(), "Rob1");
    EXPECT_EQ(robber->getX(), 10);
    EXPECT_EQ(robber->getY(), 20);
    
    auto knight = NPCFactory::createNPC("Knight", "SirLancelot", 30, 40);
    EXPECT_EQ(knight->getType(), "Knight");
    EXPECT_EQ(knight->getName(), "SirLancelot");
}

TEST(NPCTest, PositionValidation) {
    auto npc = NPCFactory::createNPC("Dragon", "Drogon", 500, 500);
    EXPECT_LE(npc->getX(), 500);
    EXPECT_LE(npc->getY(), 500);
    EXPECT_GE(npc->getX(), 0);
    EXPECT_GE(npc->getY(), 0);
    
    EXPECT_THROW({
        NPCFactory::createNPC("Robber", "Test", 600, 600);
    }, std::invalid_argument);
}

TEST(FactoryTest, CreateAllTypes) {
    auto robber = NPCFactory::createNPC("Robber", "R1", 1, 1);
    auto knight = NPCFactory::createNPC("Knight", "K1", 2, 2);
    auto dragon = NPCFactory::createNPC("Dragon", "D1", 3, 3);
    
    EXPECT_EQ(robber->getType(), "Robber");
    EXPECT_EQ(knight->getType(), "Knight");
    EXPECT_EQ(dragon->getType(), "Dragon");
}

TEST(FactoryTest, Serialization) {
    auto original = NPCFactory::createNPC("Robber", "TestRobber", 123.5, 456.7);
    std::string data = NPCFactory::saveToString(*original);
    
    auto loaded = NPCFactory::loadFromString(data);
    EXPECT_EQ(loaded->getType(), "Robber");
    EXPECT_EQ(loaded->getName(), "TestRobber");
    EXPECT_DOUBLE_EQ(loaded->getX(), 123.5);
    EXPECT_DOUBLE_EQ(loaded->getY(), 456.7);
}

TEST(FactoryTest, InvalidType) {
    EXPECT_THROW({
        NPCFactory::createNPC("InvalidType", "Test", 0, 0);
    }, std::invalid_argument);
}

TEST(DungeonEditorTest, AddAndManageNPCs) {
    DungeonEditor editor;
    
    EXPECT_EQ(editor.getNPCs().size(), 0);
    
    auto npc1 = NPCFactory::createNPC("Robber", "Rob1", 10, 20);
    editor.addNPC(std::move(npc1));
    
    auto npc2 = NPCFactory::createNPC("Knight", "Knight1", 30, 40);
    editor.addNPC(std::move(npc2));
    
    EXPECT_EQ(editor.getNPCs().size(), 2);
}

TEST(DungeonEditorTest, FileOperations) {
    DungeonEditor editor;
    
    editor.addNPC(NPCFactory::createNPC("Robber", "FileRobber", 100, 200));
    editor.addNPC(NPCFactory::createNPC("Knight", "FileKnight", 300, 400));
    
    editor.saveToFile("test_save.txt");
    
    DungeonEditor loadedEditor;
    loadedEditor.loadFromFile("test_save.txt");
    
    EXPECT_EQ(loadedEditor.getNPCs().size(), 2);
}

TEST(ObserverTest, ConsoleObserver) {
    ConsoleObserver observer;
    testing::internal::CaptureStdout();
    
    observer.update("Test message");
    
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_TRUE(output.find("Test message") != std::string::npos);
}

TEST(ObserverTest, FileObserver) {
    FileObserver observer;
    
    std::ofstream clear("log.txt", std::ios::trunc);
    clear.close();
    
    observer.update("Test log message");
    
    std::ifstream file("log.txt");
    std::string content;
    std::getline(file, content);
    EXPECT_TRUE(content.find("Test log message") != std::string::npos);
}

TEST(BattleTest, BattleVisitorCanFight) {
    auto npc1 = NPCFactory::createNPC("Robber", "R1", 0, 0);
    auto npc2 = NPCFactory::createNPC("Knight", "K1", 100, 0);
    
    BattleVisitor visitor(150.0);
    visitor.setCurrentNPC(npc1.get());
    
    EXPECT_TRUE(visitor.canFight(npc2.get()));
}

TEST(BattleTest, BattleVisitorRange) {
    auto npc1 = NPCFactory::createNPC("Robber", "R1", 0, 0);
    auto npc2 = NPCFactory::createNPC("Knight", "K1", 200, 0);
    
    BattleVisitor visitor(150.0);
    visitor.setCurrentNPC(npc1.get());
    
    EXPECT_FALSE(visitor.canFight(npc2.get()));
}