#pragma once

class Player;
class ObjectGuid;

void DrSkeletonRegister(ObjectGuid const& guid, Player* owner, unsigned int durationSec);
bool DrSkeletonShouldDespawn(ObjectGuid const& guid);
void DrSkeletonExtend(Player* owner, unsigned int addSec, unsigned int capSec);
unsigned int DrSkeletonCount(Player* owner);
void DrSkeletonRemove(ObjectGuid const& guid);
