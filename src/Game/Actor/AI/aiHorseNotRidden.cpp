// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include <limits>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiHorseNotRidden.h"

namespace uking::ai {

namespace {

using HorseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x1048688cu, 0x104868f0u, 0x1010fd04u>;
using BaseActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x1010fcf4u>;

struct ActorLockIterStorage {
    be<bool> valid;
    u8 pad[3];
    be<u32> idx;
    be<bool> flag;
    u8 pad2[3];
};

} // namespace

bool HorseNotRidden::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5acu, 0x1048c5c8u, 0x1010fce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010fcd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010fcc4u>>(type);
}

bool HorseNotRidden::init_(sead::Heap* heap) {
    (void)heap;
    if (auto* horse = dynamicCast<HorseActorTypeNode>(static_cast<void*>(mActor), 0xE8u)) {
        if (botw::abi::call<s32>(0x032e59d0u, horse) == 9) {
            botw::abi::call<void>(0x026b7ba0u, this);
            void* mgr = botw::global_at<gptr<void>, 0x1046d5b0u>();
            botw::abi::call<void>(0x03205fb8u, mgr, &fieldAt<u8>(this, 0xBC));
        }
    }
    return true;
}

void HorseNotRidden::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = rawPtr(mActor);
    fieldAt<u8>(this, 0x109u) = 0u;

    void* sub_39c = rawPtr(fieldAt<gptr<void>>(actor, 0x39cu));
    void* sub_78 = rawPtr(fieldAt<gptr<void>>(sub_39c, 0x78u));
    const u32 count = fieldAt<be<u32>>(sub_78, 0x240u);
    u8* entry_slot = rawPtr(fieldAt<gptr<u8>>(sub_78, 0x244u));
    if (count > 0x33u)
        entry_slot += 0xccu;
    void* entry = rawPtr(*reinterpret_cast<gptr<void>*>(entry_slot));
    if (fieldAt<u8>(entry, 0x2cu) != 0u) {
        fieldAt<u8>(this, 0x109u) = 0x10u;
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }

    botw::abi::call<void>(0x02b526e8u, &fieldAt<u8>(this, 0x64u));
    const u32 res = botw::abi::call<u32>(0x0330cab4u, rawPtr(fieldAt<gptr<void>>(actor, 0x38cu)));
    const u32 init_timer = botw::global_at<be<u32>, 0x1010fd88u>();
    if (res == 0u)
        fieldAt<u8>(this, 0x109u) &= ~1u;
    else
        fieldAt<u8>(this, 0x109u) |= 1u;

    fieldAt<be<u32>>(this, 0xa0u) = init_timer;
    fieldAt<be<u32>>(this, 0x90u) = init_timer;
    fieldAt<be<s32>>(this, 0xb8u) = -1;

    if (botw::global_at<be<u32>, 0x10485d38u>() == 0u) {
        botw::global_at<be<u32>, 0x10485d38u>() = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const u32 nan_bits = botw::global_at<be<u32>, 0x10486b1cu>();
    const u32 zero_bits = botw::global_at<be<u32>, 0x1010fd6cu>();
    fieldAt<be<u32>>(this, 0xacu) = nan_bits;
    fieldAt<be<u32>>(this, 0xfcu) = zero_bits;
    fieldAt<be<u32>>(this, 0x104u) = zero_bits;
    fieldAt<be<u32>>(this, 0x100u) = zero_bits;
    fieldAt<be<u32>>(this, 0xa8u) = nan_bits;
    fieldAt<be<u32>>(this, 0xa4u) = nan_bits;

    void* state_info = virtualCall<void*>(actor, 0xe8u, (0x41cu - 0x0cu) / 8u);
    const u32 child_sel = fieldAt<be<u32>>(rawPtr(mChildSelectAtFirst_d), 0x0u);
    if (child_sel == 0u) {
        aiChangeChildRaw(this, rodataStr<0x1010fd8cu>(""));
        fieldAt<u8>(this, 0x109u) |= 2u;
        return;
    }
    if (child_sel == 1u) {
        aiChangeChildRaw(this, rodataStr<0x1010fda4u>(""));
        return;
    }

    if (state_info != nullptr &&
        botw::abi::call<u32>(0x0331df04u, &fieldAt<u8>(state_info, 0x100u)) != 0u) {
        if (auto* horse = dynamicCast<HorseActorTypeNode>(actor, 0xe8u)) {
            botw::abi::call<void>(0x032e5f88u, horse, 1u);
            fieldAt<u8>(this, 0x109u) |= 0x20u;
        }
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }

    if (rawPtr(fieldAt<gptr<void>>(actor, 0xfcu)) != nullptr) {
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }
    if (void* flag_4fc = rawPtr(fieldAt<gptr<void>>(actor, 0x4fcu))) {
        if (((fieldAt<be<u32>>(flag_4fc, 0x0u) >> 17) & 1u) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
            return;
        }
    }
    if (state_info != nullptr && fieldAt<be<s32>>(state_info, 0x104u) == 1 &&
        (fieldAt<u8>(state_info, 0xfu) != 0u || fieldAt<u8>(state_info, 0xdu) != 0u)) {
        aiChangeChildRaw(this, rodataStr<0x1010fd94u>(""));
        return;
    }
    aiChangeChildRaw(this, rodataStr<0x1010fdc4u>(""));
}

void HorseNotRidden::leave_() {
    if ((fieldAt<u8>(this, 0x109u) & 0x10u) != 0u)
        return;

    if (auto* horse = dynamicCast<HorseActorTypeNode>(rawPtr(mActor), 0xe8u))
        botw::abi::call<void>(0x032e6824u, horse, 0u);

    if ((fieldAt<u8>(this, 0x109u) & 1u) != 0u) {
        if (void* field_38c = rawPtr(fieldAt<gptr<void>>(rawPtr(mActor), 0x38cu)))
            botw::abi::call<void>(0x0317be7cu, field_38c);
    }

    if ((fieldAt<u8>(this, 0x109u) & 0x20u) != 0u) {
        if (auto* horse = dynamicCast<HorseActorTypeNode>(rawPtr(mActor), 0xe8u)) {
            botw::abi::call<void>(0x032e5fd4u, horse);
            botw::abi::call<void>(0x032e5f88u, horse, 0u);
        }
    }

    void* actor = rawPtr(mActor);
    void* state_info = virtualCall<void*>(actor, 0xe8u, (0x41cu - 0x0cu) / 8u);
    if (state_info == nullptr || (fieldAt<be<u32>>(state_info, 0x100u) & 0xffu) != 1u)
        return;

    auto* horse = dynamicCast<HorseActorTypeNode>(rawPtr(mActor), 0xe8u);
    if (horse == nullptr)
        return;

    void* broker = rawPtr(fieldAt<gptr<void>>(horse, 0x798u));
    if (broker == nullptr) {
        botw::GuestLocal<ActorLockIterStorage> link_handle{};
        link_handle->valid = false;
        link_handle->idx = 0u;
        link_handle->flag = false;

        const s32 idx = fieldAt<be<s32>>(horse, 0x78cu);
        if (idx == -1) {
            botw::abi::call<void>(0x031f9dc0u, link_handle.ptr(), nullptr);
        } else {
            void* lock_owner = rawPtr(fieldAt<gptr<void>>(horse, 0x788u));
            void* mutex = botw::abi::call<void*>(0x0378d87cu, lock_owner);
            void* proc =
                botw::abi::call<void*>(0x0378d8dcu, lock_owner, idx, fieldAt<u8>(horse, 0x790u));
            void* linked = nullptr;
            if (proc != nullptr) {
                void* base_actor = dynamicCast<BaseActorTypeNode>(proc, 0xe8u);
                linked = botw::abi::call<void*>(0x031f9dc0u, link_handle.ptr(), base_actor);
            }
            if (mutex != nullptr)
                botw::abi::call<void>(0x030bb69cu, mutex);
            if (linked != nullptr)
                broker = botw::abi::call<void*>(0x032eef64u, link_handle.ptr());
        }
        botw::abi::call<void>(0x031f9d70u, link_handle.ptr(), 2);
        if (broker == nullptr)
            return;
    }

    void* cur_actor = rawPtr(mActor);
    fieldAt<be<u32>>(this, 0xfcu) = fieldAt<be<u32>>(cur_actor, 0x204u);
    fieldAt<be<u32>>(this, 0x100u) = fieldAt<be<u32>>(cur_actor, 0x214u);
    fieldAt<be<u32>>(this, 0x104u) = fieldAt<be<u32>>(cur_actor, 0x224u);
    botw::GuestLocal<be<u32>> msg_type(0x03800010u);
    sendMessageToBroker(*static_cast<const ksys::MesTransceiverId*>(broker),
                        *reinterpret_cast<const ksys::MessageType*>(msg_type.ptr()),
                        &fieldAt<u8>(this, 0xfcu));
}

void HorseNotRidden::loadParams_() {
    getStaticParam(&mEscapeCountThreshold_s, "EscapeCountThreshold");
    getStaticParam(&mNearHorseAssociationDistance_s, "NearHorseAssociationDistance");
    getStaticParam(&mEscapeDelayFramesMin_s, "EscapeDelayFramesMin");
    getStaticParam(&mEscapeDelayFramesMax_s, "EscapeDelayFramesMax");
    getStaticParam(&mCallDelayFrames_s, "CallDelayFrames");
    getStaticParam(&mAttackFrontDistance_s, "AttackFrontDistance");
    getStaticParam(&mAttackFrontAngleCos_s, "AttackFrontAngleCos");
    getStaticParam(&mAttackBackDistance_s, "AttackBackDistance");
    getStaticParam(&mAttackBackAngleCos_s, "AttackBackAngleCos");
    getStaticParam(&mAttackDefinitelyDistance_s, "AttackDefinitelyDistance");
    getStaticParam(&mAttackIntervalFrames_s, "AttackIntervalFrames");
    getStaticParam(&mMoveAttackCLOSDistanceByRadius_s, "MoveAttackCLOSDistanceByRadius");
    getStaticParam(&mCarriedItemCosThresholdForEat_s, "CarriedItemCosThresholdForEat");
    getStaticParam(&mStaggerVelocityThreshold_s, "StaggerVelocityThreshold");
    getStaticParam(&mCarriedItemPosRTYOffset_s, "CarriedItemPosRTYOffset");
    getStaticParam(&mCarriedItemPosRTYWidth_s, "CarriedItemPosRTYWidth");
    getDynamicParam(&mChildSelectAtFirst_d, "ChildSelectAtFirst");
}

BOTW_EXPORT(0x026bcd7c, &HorseNotRidden::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026b7c28, &HorseNotRidden::init_);
BOTW_EXPORT(0x026b7ce4, &HorseNotRidden::enter_);
BOTW_EXPORT(0x026bba88, &HorseNotRidden::leave_);
BOTW_EXPORT(0x026bbde0, &HorseNotRidden::loadParams_);

} // namespace uking::ai
