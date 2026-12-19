// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravel.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

void fillVec3(void* base, s32 offset, u32 val) {
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(base, offset + i * 4, val);
}

} // namespace

NPCTravel* NPCTravel::construct(NPCTravel* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCTravel*>(detail::allocObject(0x7b4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027c4a70u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10132f48u);

    detail::writeField<u32>(self, 0x4c, 0u);
    detail::writeField<u32>(self, 0x50, 0u);
    detail::writeField<u32>(self, 0x54, 0u);

    const u32 u_val = detail::readGlobal<u32>(0x10132c10u);
    detail::writeField<u32>(self, 0x88, u_val);
    detail::writeField<u8>(self, 0x8c, 0u);
    detail::writeField<u8>(self, 0x8d, 1u);
    detail::writeField<u8>(self, 0x8e, 0u);
    detail::writeField<u8>(self, 0x8f, 0u);

    detail::writeField<u32>(self, 0xc0, 0xffffffffu);
    detail::writeField<u32>(self, 0xc4, 0xffffffffu);
    detail::writeField<u32>(self, 0xc8, 0u);
    detail::writeField<u32>(self, 0xcc, 0u);

    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0xd0));
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x10c));
    detail::writeField<u32>(self, 0x118, u_val);
    botw::abi::call<void>(0x030bb49cu, detail::addOffset(self, 0x11c));

    fillVec3(self, 0x164, u_val);
    fillVec3(self, 0x170, u_val);
    detail::writeGuestPtr(self, 0x17c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x180, 0x10263910u);

    botw::abi::call<void>(0x033a7b98u, detail::addOffset(self, 0x19c));
    detail::writeField<u8>(self, 0x7b0, 0u);
    return self;
}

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

BOTW_EXPORT(0x027cc7b4, &NPCTravel::construct);
BOTW_EXPORT(0x027cca64, &NPCTravel::init_);
BOTW_EXPORT(0x027d04bc, &NPCTravel::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d05b8, &NPCTravel::leave_);
BOTW_EXPORT(0x027cfd24, &NPCTravel::loadParams_);

BOTW_EXPORT(0x027d05bc, &NPCTravel::hasPreDeleteCb);

} // namespace uking::ai
