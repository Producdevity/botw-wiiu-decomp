// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMamonoShopRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NPCMamonoShopRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getMapUnitParam(&mMamonoShopPlacement_m, "MamonoShopPlacement");
}

bool NPCMamonoShopRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027b83f0u, this, heap);
}

void NPCMamonoShopRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool NPCMamonoShopRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce6cu, 0x1048ce68u, 0x1012f4a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012f474u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012f464u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012f454u>>(type);
}

bool NPCMamonoShopRoot::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027a6768, &NPCMamonoShopRoot::loadParams_);

BOTW_EXPORT(0x027a6010, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027b8364u>);
BOTW_EXPORT(0x027a6064, &NPCMamonoShopRoot::init_);
BOTW_EXPORT(0x027a6764, &NPCMamonoShopRoot::leave_);
BOTW_EXPORT(0x027a68f0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a6938, &NPCMamonoShopRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027a6a34, &NPCMamonoShopRoot::hasPreDeleteCb);

} // namespace uking::ai
