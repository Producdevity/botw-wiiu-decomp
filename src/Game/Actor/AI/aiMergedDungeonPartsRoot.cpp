// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMergedDungeonPartsRoot.h"

namespace uking::ai {

bool MergedDungeonPartsRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc28u, 0x1048cc2cu, 0x10126dc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10126db0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10126da0u>>(type);
}

bool MergedDungeonPartsRoot::init_(sead::Heap* heap) { return true; }

void MergedDungeonPartsRoot::leave_() {}

void MergedDungeonPartsRoot::loadParams_() {
    getMapUnitParam(&mTransFieldBodyGroup00_m, "TransFieldBodyGroup00");
    getMapUnitParam(&mRotateFieldBodyGroup00_m, "RotateFieldBodyGroup00");
    getMapUnitParam(&mTransFieldBodyGroup01_m, "TransFieldBodyGroup01");
    getMapUnitParam(&mRotateFieldBodyGroup01_m, "RotateFieldBodyGroup01");
    getMapUnitParam(&mTransFieldBodyGroup02_m, "TransFieldBodyGroup02");
    getMapUnitParam(&mRotateFieldBodyGroup02_m, "RotateFieldBodyGroup02");
    getMapUnitParam(&mTransFieldBodyGroup03_m, "TransFieldBodyGroup03");
    getMapUnitParam(&mRotateFieldBodyGroup03_m, "RotateFieldBodyGroup03");
    getMapUnitParam(&mTransFieldBodyGroup04_m, "TransFieldBodyGroup04");
    getMapUnitParam(&mRotateFieldBodyGroup04_m, "RotateFieldBodyGroup04");
    getMapUnitParam(&mTransFieldBodyGroup05_m, "TransFieldBodyGroup05");
    getMapUnitParam(&mRotateFieldBodyGroup05_m, "RotateFieldBodyGroup05");
    getMapUnitParam(&mTransFieldBodyGroup06_m, "TransFieldBodyGroup06");
    getMapUnitParam(&mRotateFieldBodyGroup06_m, "RotateFieldBodyGroup06");
    getMapUnitParam(&mTransFieldBodyGroup07_m, "TransFieldBodyGroup07");
    getMapUnitParam(&mRotateFieldBodyGroup07_m, "RotateFieldBodyGroup07");
    getMapUnitParam(&mTransFieldBodyGroup08_m, "TransFieldBodyGroup08");
    getMapUnitParam(&mRotateFieldBodyGroup08_m, "RotateFieldBodyGroup08");
    getMapUnitParam(&mTransFieldBodyGroup09_m, "TransFieldBodyGroup09");
    getMapUnitParam(&mRotateFieldBodyGroup09_m, "RotateFieldBodyGroup09");
    getMapUnitParam(&mTransFieldBodyGroup10_m, "TransFieldBodyGroup10");
    getMapUnitParam(&mRotateFieldBodyGroup10_m, "RotateFieldBodyGroup10");
    getMapUnitParam(&mTransFieldBodyGroup11_m, "TransFieldBodyGroup11");
    getMapUnitParam(&mRotateFieldBodyGroup11_m, "RotateFieldBodyGroup11");
    getMapUnitParam(&mTransFieldBodyGroup12_m, "TransFieldBodyGroup12");
    getMapUnitParam(&mRotateFieldBodyGroup12_m, "RotateFieldBodyGroup12");
    getMapUnitParam(&mTransFieldBodyGroup13_m, "TransFieldBodyGroup13");
    getMapUnitParam(&mRotateFieldBodyGroup13_m, "RotateFieldBodyGroup13");
    getMapUnitParam(&mTransFieldBodyGroup14_m, "TransFieldBodyGroup14");
    getMapUnitParam(&mRotateFieldBodyGroup14_m, "RotateFieldBodyGroup14");
    getMapUnitParam(&mTransFieldBodyGroup15_m, "TransFieldBodyGroup15");
    getMapUnitParam(&mRotateFieldBodyGroup15_m, "RotateFieldBodyGroup15");
}

BOTW_EXPORT(0x027614b8, &MergedDungeonPartsRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02760f7c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02760fd0, &MergedDungeonPartsRoot::init_);
BOTW_EXPORT(0x02760fec, &MergedDungeonPartsRoot::leave_);
BOTW_EXPORT(0x02760ff0, &MergedDungeonPartsRoot::loadParams_);

} // namespace uking::ai
