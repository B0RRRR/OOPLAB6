#pragma once

#include <string>
#include <memory>

#include "NPC.hpp"

class NPCFactory {
public:
    static std::unique_ptr<NPC> CreateNPC(const std::string& type, const std::string& name, double x, double y);
};