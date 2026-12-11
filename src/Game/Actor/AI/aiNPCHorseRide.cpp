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
BOTW_CHECK_SIZE(HorseLinkHolder, 0x0c);

struct HorseLinkOwner {
    BOTW_PAD(0x0, 0x8);
    gptr<void> mgr;
    be<s32> handleId;
    be<u8> handleFlag;
    u8 pad11[3];
};
BOTW_CHECK_OFFSET(HorseLinkOwner, mgr, 0x8);
BOTW_CHECK_OFFSET(HorseLinkOwner, handleId, 0xc);
BOTW_CHECK_OFFSET(HorseLinkOwner, handleFlag, 0x10);

struct ActorFlagSub4fc {
    be<u32> flags;
};

struct ActorSub390 {
    BOTW_PAD(0x0, 0xd0);
    be<u16> flagsD0;
};
BOTW_CHECK_OFFSET(ActorSub390, flagsD0, 0xd0);

struct RideActorView {
    BOTW_PAD(0x0, 0xfc);
    be<u32> fieldFc;
    BOTW_PAD(0x100, 0x290);
    gptr<ActorSub390> sub390;
    BOTW_PAD(0x394, 0x168);
    gptr<ActorFlagSub4fc> sub4fc;
};
BOTW_CHECK_OFFSET(RideActorView, fieldFc, 0xfc);
BOTW_CHECK_OFFSET(RideActorView, sub390, 0x390);
BOTW_CHECK_OFFSET(RideActorView, sub4fc, 0x4fc);

using ActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1012ef6cu>;

} // namespace

void NPCHorseRide::leave_() {
    auto* actor = reinterpret_cast<RideActorView*>(rawPtr(mActor));
    bool should_leave = static_cast<u32>(actor->fieldFc) != 0u;
    if (!should_leave) {
        if (auto* sub = rawPtr(actor->sub4fc))
            should_leave = ((static_cast<u32>(sub->flags) >> 17) & 1u) != 0u;
    }
    if (!should_leave) {
        should_leave = ((static_cast<u16>(rawPtr(actor->sub390)->flagsD0) >> 5) & 1u) != 0u;
    }
    if (!should_leave)
        return;

    if (virtualCall<void*>(actor, 0xe8u, 129) != nullptr) {
        botw::GuestLocal<HorseLinkHolder> ref{};
        ref.ptr()->flag0 = 0;
        ref.ptr()->ptr4 = 0;
        ref.ptr()->flag8 = 0;

        auto* owner = virtualCall<HorseLinkOwner*>(rawPtr(mActor), 0xe8u, 129);
        if (static_cast<s32>(owner->handleId) != -1) {
            void* lock = botw::abi::call<void*>(0x0378d87cu, rawPtr(owner->mgr));
            void* target = botw::abi::call<void*>(0x0378d8dcu, rawPtr(owner->mgr),
                                                  static_cast<s32>(owner->handleId),
                                                  static_cast<u32>(owner->handleFlag));
            if (target != nullptr) {
                target = dynamicCast<ActorTypeNode>(target, 0xe8u);
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        } else {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        }

        botw::GuestLocal<be<u32>> msg_id{};
        *msg_id.ptr() = 0x03800007u;
        void* dst = botw::abi::call<void*>(0x030e0414u, ref.ptr());
        botw::abi::call<void>(0x03799f3cu, rawPtr(mActor), dst, msg_id.ptr(), rawPtr(mActor), 1u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }
    botw::abi::call<void>(0x032ddb44u, this);
}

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
BOTW_EXPORT(0x027a38ac, &NPCHorseRide::leave_);
BOTW_EXPORT(0x027a3a7c, &NPCHorseRide::loadParams_);
BOTW_EXPORT(0x027a455c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a461c, &NPCHorseRide::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027a4718, &NPCHorseRide::hasPreDeleteCb);

} // namespace uking::ai
