#include "include/npc.h"
#include "../include/visitor.h"

bool Dragon::accept(BattleVisitor& visitor, NPC* other) {
    return visitor.visitDragon(this, other);
}

bool Toad::accept(BattleVisitor& visitor, NPC* other) {
    return visitor.visitToad(this, other);
}

bool Knight::accept(BattleVisitor& visitor, NPC* other) {
    return visitor.visitKnight(this, other);
}