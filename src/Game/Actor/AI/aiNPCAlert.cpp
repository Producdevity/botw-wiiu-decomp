// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCAlert.h"

#include <bit>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

inline void copyVec3Bits(sead::Vector3f& dst, const void* src) {
    fieldAt<be<u32>>(&dst, 0x0u) = fieldAt<be<u32>>(src, 0x0u);
    fieldAt<be<u32>>(&dst, 0x4u) = fieldAt<be<u32>>(src, 0x4u);
    fieldAt<be<u32>>(&dst, 0x8u) = fieldAt<be<u32>>(src, 0x8u);
}

inline void copyActorPosBits(sead::Vector3f& dst, const void* actor) {
    fieldAt<be<u32>>(&dst, 0x0u) = fieldAt<be<u32>>(actor, 0x204u);
    fieldAt<be<u32>>(&dst, 0x4u) = fieldAt<be<u32>>(actor, 0x214u);
    fieldAt<be<u32>>(&dst, 0x8u) = fieldAt<be<u32>>(actor, 0x224u);
}

inline void updateChildTargetPos(ksys::act::ai::Ai* self, sead::Vector3f* target_pos) {
    ksys::act::ai::ActionBase* child = self->vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x1012ce88u>(""));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x0278af18u;

    while (child != nullptr) {
        if (child->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = child->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = child->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> setter_copy(*setter);
                botw::abi::call<void>(0x0278b71cu, sub, target_pos, target_key.ptr(),
                                      setter_copy.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x0278af18u, &child->mParams, target_pos, target_key.ptr());
        if (child->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            return;
        child = child->vcallGetCurrentChild();
    }
}

inline void changeToAlertOrTurn(ksys::act::ai::Ai* self, void* is_sitting_ptr,
                                sead::Vector3f* target_pos) {
    if (fieldAt<u8>(is_sitting_ptr, 0x0u) == 0u && fieldAt<u8>(self, 0x40u) == 0u &&
        botw::abi::call<u32>(0x027893e8u, self, target_pos) == 0u) {
        fieldAt<u8>(self, 0x42u) = 1u;
        botw::GuestLocal<LocalStorage<0x684u>> param_buf;
        botw::abi::call<void>(0x0420cbd8u, param_buf.ptr(), 0x20u, 0x34u, 0x0278af80u);
        fieldAt<be<u32>>(param_buf.ptr(), 0x680u) = 0u;

        botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x1012ce88u>(""));
        botw::abi::call<void>(0x030ec7dcu, param_buf.ptr(), target_pos, target_key.ptr(), -1);
        aiChangeChildRaw(self, rodataStr<0x1012cea0u>(""),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_buf.ptr()));
        botw::abi::call<void>(0x0420cd64u, param_buf.ptr(), 0x20u, 0x34u, 0x0278b01cu, 0u, 0u);
        return;
    }
    aiChangeChildRaw(self, rodataStr<0x1012ce7cu>(""), nullptr);
}

} // namespace

void NPCAlert::calc_() {
    if (static_cast<s32>(fieldAt<be<s32>>(rawPtr(mTerrorLevel_d), 0x0u)) > 0) {
        fieldAt<u8>(this, 0x41u) =
            static_cast<u8>(botw::abi::call<u32>(0x03396390u, rawPtr(mTerrorEmitter_d)));

        const u32 rand_raw = botw::abi::call<u32>(0x030c499cu, globalRandom());
        const f32 rand_unit = std::bit_cast<f32>((rand_raw >> 9) | 0x3f800000u);
        const f32 unit_offset = static_cast<f32>(botw::global_at<be<f32>, 0x1012ce3cu>());
        const f32 range_scale = static_cast<f32>(botw::global_at<be<f32>, 0x1012ce40u>());
        const f64 int_bias = static_cast<f64>(botw::global_at<be<f64>, 0x1012ce48u>());
        const f32 timer_step = static_cast<f32>(botw::global_at<be<f32>, 0x1012ce50u>());

        const u32 min_react_raw =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(mMinReactionTime_s), 0x0u));
        const u64 int_bits = (0x43300000ull << 32) | static_cast<u64>(min_react_raw ^ 0x80000000u);
        const f32 min_react = static_cast<f32>(std::bit_cast<f64>(int_bits) - int_bias);
        const f32 reaction_time = std::fmaf(rand_unit - unit_offset, range_scale, min_react);

        fieldAt<be<f32>>(this, 0x44u) = reaction_time;
        fieldAt<be<f32>>(this, 0x48u) = reaction_time;
        fieldAt<be<f32>>(this, 0x4cu) = timer_step;
    }

    botw::abi::call<void>(0x037924b4u, &fieldAt<u8>(this, 0x44u));

    if (botw::abi::call<u32>(0x0378da88u, rawPtr(mTerrorEmitter_d)) != 0u) {
        fieldAt<u8>(this, 0x43u) =
            static_cast<u8>(botw::abi::call<u32>(0x02b71a30u, rawPtr(mTerrorEmitter_d)));
    }

    botw::GuestLocal<sead::Vector3f> target_pos;
    copyVec3Bits(*target_pos, rawPtr(mTargetPos_d));

    if (fieldAt<u8>(this, 0x41u) != 0u ||
        (fieldAt<u8>(this, 0x43u) != 0u &&
         botw::abi::call<u32>(0x0378da88u, rawPtr(mTerrorEmitter_d)) == 0u)) {
        const auto* player_pos = botw::abi::call<const sead::Vector3f*>(0x02b62a40u);
        copyVec3Bits(*target_pos, player_pos);
        const void* link_spec = botw::abi::call<const void*>(0x02b62ba8u);
        botw::abi::call<void>(0x02b41b24u, rawPtr(mActor), link_spec);
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012ce70u>("")) ||
        aiIsCurrentChildRaw(this, rodataStr<0x1012cea0u>(""))) {
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
            if (fieldAt<u8>(this, 0x42u) != 0u) {
                fieldAt<u8>(this, 0x42u) = 0u;
                aiChangeChildRaw(this, rodataStr<0x1012ce7cu>(""), nullptr);
            } else {
                aiChangeChildRaw(this, rodataStr<0x1012ce58u>(""), nullptr);
            }
        }
        updateChildTargetPos(this, target_pos.ptr());
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012ceb0u>(""))) {
        if (botw::abi::call<u32>(0x027895b0u, this) != 0u) {
            changeToAlertOrTurn(this, rawPtr(mIsSitting_d), target_pos.ptr());
        } else {
            ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
            if (aiIsChildFinished(child) || aiIsChildFailed(child))
                aiChangeChildRaw(this, rodataStr<0x1012ce58u>(""), nullptr);
        }
        updateChildTargetPos(this, target_pos.ptr());
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012ce58u>(""))) {
        if (fieldAt<u8>(rawPtr(mIsTimeOver_d), 0x0u) != 0u ||
            !(static_cast<f32>(fieldAt<be<f32>>(this, 0x44u)) >
              static_cast<f32>(botw::global_at<be<f32>, 0x1012ce54u>()))) {
            aiSetFinished(this);
            return;
        }

        botw::GuestLocal<sead::Vector3f> actor_pos;
        copyActorPosBits(*actor_pos, rawPtr(mActor));
        const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), target_pos.ptr());
        if (dist > static_cast<f32>(fieldAt<be<f32>>(rawPtr(mReleaseDist_s), 0x0u))) {
            aiSetFinished(this);
            return;
        }

        if (botw::abi::call<u32>(0x027895b0u, this) != 0u) {
            changeToAlertOrTurn(this, rawPtr(mIsSitting_d), target_pos.ptr());
            return;
        }

        if (fieldAt<u8>(this, 0x40u) == 0u || fieldAt<u8>(rawPtr(mIsSitting_d), 0x0u) == 0u)
            return;

        const f32 turn_dist = static_cast<f32>(fieldAt<be<f32>>(this, 0x3cu));
        if (botw::abi::call<u32>(0x02b66890u, target_pos.ptr(),
                                 &fieldAt<u8>(rawPtr(mActor), 0x1f8u), turn_dist) != 0u) {
            return;
        }

        const f32 turn_angle = botw::abi::call<f32>(0x02789b08u, this, target_pos.ptr());
        const f32 zero_axis = static_cast<f32>(botw::global_at<be<f32>, 0x1012cdc8u>());
        botw::GuestLocal<sead::Vector3f> turn_vec;
        turn_vec->x = zero_axis;
        turn_vec->y = turn_angle;
        turn_vec->z = zero_axis;

        botw::GuestLocal<LocalStorage<0x684u>> param_buf;
        botw::abi::call<void>(0x0420cbd8u, param_buf.ptr(), 0x20u, 0x34u, 0x0278af80u);
        fieldAt<be<u32>>(param_buf.ptr(), 0x680u) = 0u;

        botw::GuestLocal<sead::Vector3f> cur_actor_pos;
        copyActorPosBits(*cur_actor_pos, rawPtr(mActor));
        botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x1012ce88u>(""));
        botw::abi::call<void>(0x030ec7dcu, param_buf.ptr(), cur_actor_pos.ptr(), target_key.ptr(),
                              -1);

        botw::GuestLocal<sead::SafeString> angle_key(rodataStr<0x1012ce94u>(""));
        botw::abi::call<void>(0x030ec7dcu, param_buf.ptr(), turn_vec.ptr(), angle_key.ptr(), -1);

        aiChangeChildRaw(this, rodataStr<0x1012ceb0u>(""),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_buf.ptr()));
        botw::abi::call<void>(0x0420cd64u, param_buf.ptr(), 0x20u, 0x34u, 0x0278b01cu, 0u, 0u);
        return;
    }

    if (aiIsCurrentChildRaw(this, rodataStr<0x1012ce7cu>(""))) {
        if (botw::abi::call<u32>(0x027895b0u, this) != 0u) {
            aiChangeChildRaw(this, rodataStr<0x1012ce7cu>(""), nullptr);
            return;
        }
        ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
        if (!aiIsChildFinished(child))
            return;

        botw::GuestLocal<LocalStorage<0x684u>> param_buf;
        botw::abi::call<void>(0x0420cbd8u, param_buf.ptr(), 0x20u, 0x34u, 0x0278af80u);
        fieldAt<be<u32>>(param_buf.ptr(), 0x680u) = 0u;

        botw::GuestLocal<sead::SafeString> flag_key(rodataStr<0x1012ce60u>(""));
        botw::abi::call<void>(0x030ec860u, param_buf.ptr(), 0u, flag_key.ptr(), -1);

        botw::GuestLocal<sead::SafeString> target_key(rodataStr<0x1012ce88u>(""));
        botw::abi::call<void>(0x030ec7dcu, param_buf.ptr(), target_pos.ptr(), target_key.ptr(), -1);

        aiChangeChildRaw(this, rodataStr<0x1012ce58u>(""),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(param_buf.ptr()));
        botw::abi::call<void>(0x0420cd64u, param_buf.ptr(), 0x20u, 0x34u, 0x0278b01cu, 0u, 0u);
    }
}

void NPCAlert::loadParams_() {
    getStaticParam(&mMinReactionTime_s, "MinReactionTime");
    getStaticParam(&mReleaseDist_s, "ReleaseDist");
    getDynamicParam(&mTerrorLevel_d, "TerrorLevel");
    getDynamicParam(&mIsTimeOver_d, "IsTimeOver");
    getDynamicParam(&mIsSitting_d, "IsSitting");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTerrorEmitter_d, "TerrorEmitter");
}

bool NPCAlert::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdf4u, 0x1048cdf0u, 0x1012cd98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012cd88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012cd78u>>(type);
}

BOTW_EXPORT(0x02789c1c, &NPCAlert::calc_);
BOTW_EXPORT(0x0278a5ec, &NPCAlert::loadParams_);

BOTW_EXPORT(0x0278934c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0278b8b0, &NPCAlert::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
