// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTargetPosTracking.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void TargetPosTracking::loadParams_() {
    getStaticParam(&mTrackSpeed_s, "TrackSpeed");
    getStaticParam(&mIsStoppedByJustAvoid_s, "IsStoppedByJustAvoid");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TargetPosTracking::init_(sead::Heap* heap) { return true; }

void TargetPosTracking::calc_() {
    if (static_cast<u8>(*rawPtr(mIsStoppedByJustAvoid_s)) != 0u) {
        if (fieldAt<u8>(this, 0x38u) != 0u)
            return;
        botw::abi::call<void>(0x0292f348u, this);
    }

    const f32 track_speed = static_cast<f32>(*rawPtr(mTrackSpeed_s));
    const f32 min_speed = static_cast<f32>(botw::global_at<be<f32>, 0x10168f50u>());
    auto* target_pos = rawPtr(mTargetPos_d);
    if (track_speed < min_speed) {
        fieldAt<sead::Vector3f>(this, 0x2cu) = *target_pos;
    } else {
        void* world_mgr = rawPtr(botw::global_at<gptr<void>, 0x1047c258u>());
        const u32 core_id = botw::abi::call<u32>(0x04005070u);
        const u32 slot = static_cast<u32>(botw::global_ptr_at<be<u32>, 0x1054aba0u>()[core_id]);
        const u32 offset = 0xc0u + (slot < 3u ? slot * 4u : 0u);
        void* frame_ptr = rawPtr(fieldAt<gptr<void>>(world_mgr, offset));
        const f32 dt = static_cast<f32>(fieldAt<be<f32>>(frame_ptr, 0u));
        botw::abi::call<void>(0x020077e4u, &fieldAt<sead::Vector3f>(this, 0x2cu), target_pos,
                              track_speed * dt);
    }

    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10168f54u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0292f9d0u;

    ksys::act::ai::ActionBase* action = vcallGetCurrentChild();
    while (true) {
        if (action->mFlags.isOn(Flag_80)) {
            const s32 count = action->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* child = action->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> setter_copy(*setter);
                botw::abi::call<void>(0x0292fd08u, child, &fieldAt<sead::Vector3f>(this, 0x2cu),
                                      key.ptr(), setter_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x0292f9d0u, &action->mParams, &fieldAt<sead::Vector3f>(this, 0x2cu),
                              key.ptr());
        if (action->mFlags.isOff(Flag_DynamicParamChild))
            return;
        action = action->vcallGetCurrentChild();
        if (!action)
            return;
    }
}

void TargetPosTracking::leave_() {}

bool TargetPosTracking::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048df7cu, 0x1048df80u, 0x10168f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10168f14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10168f04u>>(type);
}

bool TargetPosTracking::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool TargetPosTracking::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0292f5c0, &TargetPosTracking::loadParams_);

BOTW_EXPORT(0x0292f21c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0292f270, &TargetPosTracking::init_);
BOTW_EXPORT(0x0292f384, &TargetPosTracking::calc_);
BOTW_EXPORT(0x0292f5bc, &TargetPosTracking::leave_);
BOTW_EXPORT(0x0292fe54, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0292fe9c, &TargetPosTracking::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0292ff58, &TargetPosTracking::isFinished);

BOTW_EXPORT(0x0292ff94, &TargetPosTracking::isFailed);

} // namespace uking::ai
