// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCHorseRide.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct HorseLinkHolder {
    u8 flag0;
    u8 pad1[3];
    be<u32> ptr4;
    u8 flag8;
    u8 pad9[3];
};

struct HorseParamPack {
    u8 entries[32 * 52];
    be<s32> count;
};

} // namespace

bool NPCHorseRide::init_(sead::Heap* heap) {
    if (!botw::abi::call<bool>(0x032dd818u, this, heap))
        return false;
    using NpcType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x1012ef8cu>;
    fieldAt<gptr<void>>(this, 0xB4u) =
        dynamicCast<NpcType>(static_cast<ksys::act::Actor*>(mActor), 0xE8u);
    *fieldAt<gptr<gptr<void>>>(this, 0x1E4u) = reinterpret_cast<u8*>(this) + 0x1E8u;
    fieldAt<gptr<void>>(this, 0x1ECu) = reinterpret_cast<u8*>(this) + 0x20u;
    return true;
}

void NPCHorseRide::loadParams_() {
    getStaticParam(&mGearLevel_s, "GearLevel");
    getStaticParam(&mGearResetPathNum_s, "GearResetPathNum");
    getStaticParam(&mPlayerNearDistance_s, "PlayerNearDistance");
    getAITreeVariable(&mEventBindUnit_a, "EventBindUnit");
}

bool NPCHorseRide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce5cu, 0x1048ce58u, 0x1012efccu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bd18u, 0x1048bd1cu, 0x1012ef5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ef4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012ef3cu>>(type);
}

bool NPCHorseRide::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027a0fe8, &NPCHorseRide::init_);
BOTW_EXPORT(0x027a3a7c, &NPCHorseRide::loadParams_);
BOTW_EXPORT(0x027a455c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a461c, &NPCHorseRide::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027a4718, &NPCHorseRide::hasPreDeleteCb);

} // namespace uking::ai
