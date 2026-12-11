// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravel.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct NpcTravelActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x314);
    gptr<void> mTravelData53C{};
};
BOTW_CHECK_OFFSET(NpcTravelActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(NpcTravelActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(NpcTravelActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(NpcTravelActorView, mTravelData53C, 0x53c);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

bool NPCTravel::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cef4u, 0x1048cef0u, 0x10132c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb4u, 0x1048ceb0u, 0x10132bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132bb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10132ba0u>>(type);
}

bool NPCTravel::init_(sead::Heap* heap) {
    (void)heap;
    using NpcType = sead::RuntimeTypeInfo::TypeNode<0x104868f4u, 0x104868f8u, 0x10132bf0u>;
    auto* npc = reinterpret_cast<NpcTravelActorView*>(dynamicCast<NpcType>(rawPtr(mActor), 0xe8u));
    mNpcActor = npc;
    if (npc && rawPtr(npc->mTravelData53C) == nullptr) {
        mIsTravelInit = 1u;
        auto* actor = reinterpret_cast<const NpcTravelActorView*>(rawPtr(mActor));
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = quietCopyF32(actor->mPosX);
        pos->y = quietCopyF32(actor->mPosY);
        pos->z = quietCopyF32(actor->mPosZ);
        if (botw::abi::call<bool>(0x033aa188u, mTravelObj, pos.ptr())) {
            auto* npc_reloaded = reinterpret_cast<NpcTravelActorView*>(rawPtr(mNpcActor));
            npc_reloaded->mTravelData53C = mTravelObj;
        }
    }
    return true;
}

void NPCTravel::leave_() {}

void NPCTravel::loadParams_() {
    botw::abi::call<void>(0x027c4c94u, this); // base::loadParams_
    getStaticParam(&mWaitHorseReturnDist_s, "WaitHorseReturnDist");
    getStaticParam(&mGiveUpWaitHorseTime_s, "GiveUpWaitHorseTime");
}

bool NPCTravel::hasPreDeleteCb() { return true; }

BOTW_EXPORT(0x027cca64, &NPCTravel::init_);
BOTW_EXPORT(0x027d04bc, &NPCTravel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d05b8, &NPCTravel::leave_);
BOTW_EXPORT(0x027cfd24, &NPCTravel::loadParams_);

BOTW_EXPORT(0x027d05bc, &NPCTravel::hasPreDeleteCb);

} // namespace uking::ai
