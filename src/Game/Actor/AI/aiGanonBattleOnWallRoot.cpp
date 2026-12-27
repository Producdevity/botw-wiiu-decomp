// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBattleOnWallRoot.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

f32 invSqrt(f32 value, f32 half, f32 three) {
    if (std::isinf(value))
        return std::bit_cast<f32>(0x7fc00000u);
    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(value)));
    return std::fmaf(-est * est, value, three) * (est * half);
}

bool checkAiState(ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> state_name(
        reinterpret_cast<const char*>(detail::globalPtr(str_addr)));
    return botw::abi::call<u32>(0x037b82e8u, self, state_name.ptr()) != 0u;
}

bool isChildFinishedOrFailed(const ksys::act::ai::ActionBase* child) {
    return detail::vcallAt<u32>(child, 0x0c, 0x2c) != 0u ||
           detail::vcallAt<u32>(child, 0x0c, 0x24) != 0u;
}

void setChildDynamicVec3(const ksys::act::ai::ActionBase* child, void* vec_ptr, u32 key_addr) {
    botw::GuestLocal<sead::SafeString> key(
        reinterpret_cast<const char*>(detail::globalPtr(key_addr)));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x02634038u;
    const ksys::act::ai::ActionBase* cur = child;
    do {
        if (cur->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
            const s32 count = cur->vcallGetNumChildren();
            for (s32 i = 0; i < count; ++i) {
                ksys::act::ai::ActionBase* sub = cur->vcallGetChild(i);
                botw::GuestLocal<ksys::act::ai::GhsPmf> copy(*setter);
                botw::abi::call<bool>(0x02634388u, sub, vec_ptr, key.ptr(), copy.ptr());
            }
            return;
        }
        botw::abi::call<bool>(0x02634038u, &cur->mParams, vec_ptr, key.ptr());
        if (cur->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
            return;
        cur = cur->vcallGetCurrentChild();
    } while (cur);
}

void normalizeMemberVec(void* self, s32 offset, f32 half, f32 three) {
    const f32 x = detail::readField<f32>(self, offset);
    const f32 y = detail::readField<f32>(self, offset + 0x04);
    const f32 z = detail::readField<f32>(self, offset + 0x08);
    const f32 yy = y * y;
    const f32 xxyy = std::fmaf(x, x, yy);
    const f32 len_sq = std::fmaf(z, z, xxyy);
    if (len_sq > detail::readGlobal<f32>(0x100fbd4cu)) {
        const f32 inv = invSqrt(len_sq, half, three);
        detail::writeField<f32>(self, offset + 0x08, z * inv);
        detail::writeField<f32>(self, offset, x * inv);
        detail::writeField<f32>(self, offset + 0x04, y * inv);
    }
}

void triggerDropAttack(ksys::act::ai::Ai* self, u32 timer_bits, u32 reset_bits) {
    detail::writeField<u32>(self, 0x44, timer_bits);
    detail::writeField<u32>(self, 0x48, reset_bits);
    detail::writeField<u32>(self, 0x40, timer_bits);
    botw::abi::call<void>(0x02632d20u, self);
}

} // namespace

bool GanonBattleOnWallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0c0u, 0x1048c0bcu, 0x100fbcecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fbcdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fbcccu>>(type);
}

void GanonBattleOnWallRoot::loadParams_() {
    getStaticParam(&mGuardianActivateHP_s, "GuardianActivateHP");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GanonBattleOnWallRoot::calc_() {
    botw::abi::call<void>(0x029505e4u, detail::ptrOf(mActor), detail::ptrOf(mTargetPos_d));

    botw::GuestLocal<sead::SafeString> root_state(
        reinterpret_cast<const char*>(detail::globalPtr(0x100fbe18u)));
    const u32 root_res = botw::abi::call<u32>(0x037b82e8u, this, root_state.ptr());
    const u32 timer_bits = detail::readGlobal<u32>(0x100fbd50u);
    const u32 zero_bits = detail::readGlobal<u32>(0x100fbd54u);
    const f32 half = detail::readGlobal<f32>(0x100fbd6cu);
    const f32 three = detail::readGlobal<f32>(0x100fbd70u);

    if (root_res != 1u) {
        void* sub_obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (sub_obj == nullptr) {
            detail::setFailed(this);
            return;
        }

        void* actor = detail::ptrOf(mActor);
        void* target = detail::ptrOf(mTargetPos_d);
        botw::GuestLocal<sead::Vector3f> delta;
        const f32 actor_x = detail::readField<f32>(actor, 0x204);
        const f32 actor_y = detail::readField<f32>(actor, 0x214);
        const f32 actor_z = detail::readField<f32>(actor, 0x224);
        delta->x = detail::readField<f32>(target, 0x00) - actor_x;
        delta->y = detail::readField<f32>(target, 0x04) - actor_y;
        delta->z = detail::readField<f32>(target, 0x08) - actor_z;

        botw::GuestLocal<sead::Vector3f> desired_dir;
        botw::abi::call<void>(0x024769e4u, desired_dir.ptr(), actor,
                              detail::readGlobal<f32>(0x100fbdd4u));

        void* mgr = detail::readGlobalPtr(0x1047c258u);
        const u32 core_id = botw::abi::call<u32>(0x04005070u);
        const u32 slot_idx = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
        const s32 table_offset = static_cast<s32>(0xc0u + (slot_idx < 3u ? slot_idx * 4u : 0u));
        void* dt_ptr = detail::readPtr(mgr, table_offset);
        const f32 step = detail::readGlobal<f32>(0x100fbdd8u) * detail::readField<f32>(dt_ptr, 0);
        botw::abi::call<void>(0x020077e4u, detail::fieldPtr(this, 0x28), desired_dir.ptr(), step);
        normalizeMemberVec(this, 0x28, half, three);
        botw::abi::call<void>(0x0344a2d0u, sub_obj, detail::fieldPtr(this, 0x28));

        const f32 mul = detail::readGlobal<f32>(0x100fbddcu);
        botw::GuestLocal<sead::Vector3f> scaled_dir;
        scaled_dir->x = detail::readField<f32>(this, 0x28) * mul;
        scaled_dir->y = detail::readField<f32>(this, 0x2c) * mul;
        scaled_dir->z = detail::readField<f32>(this, 0x30) * mul;
        botw::abi::call<void>(0x0344a2fcu, sub_obj, scaled_dir.ptr());

        if (void* ctrl = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor))) {
            if (detail::vcallAt<s32>(ctrl, 0x1c, 0x24) > 0) {
                detail::writeField<u32>(this, 0x34, detail::readField<u32>(this, 0x34) + 1u);
                if (detail::vcallAt<u32>(ctrl, 0x1c, 0x4c, 1u) != 0u ||
                    detail::vcallAt<u32>(ctrl, 0x1c, 0x4c, 0u) != 0u) {
                    detail::writeField<u32>(this, 0x34, detail::readField<u32>(this, 0x34) + 2u);
                }
            }
        }

        const u32 prev_phase = detail::readField<u32>(this, 0x3c);
        const auto* phase_ptr = detail::vcallAt<const u32*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
        const u32 next_phase = phase_ptr ? detail::readField<u32>(phase_ptr, 0) : 1u;
        detail::writeField<u32>(this, 0x3c, next_phase);

        if (botw::abi::call<u32>(0x02475a28u, detail::ptrOf(mActor), prev_phase, half) == 0u &&
            botw::abi::call<u32>(0x02475ae0u, detail::ptrOf(mActor), half) != 0u) {
            detail::writeField<u32>(this, 0x48, zero_bits);
            detail::writeField<u32>(this, 0x34, 0u);
            detail::writeField<u32>(this, 0x40, timer_bits);
            detail::writeField<u32>(this, 0x44, timer_bits);
            detail::writeField<u32>(this, 0x38, 0u);
            return;
        }

        if (detail::readField<s32>(this, 0x34) > 2 ||
            !(detail::readField<f32>(this, 0x40) > detail::readGlobal<f32>(0x100fbde0u))) {
            triggerDropAttack(this, timer_bits, zero_bits);
            return;
        }
    } else if (isChildFinishedOrFailed(vcallGetCurrentChild())) {
        detail::setFinished(this);
    }

    if (checkAiState(this, 0x100fbdecu)) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x40));
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x02632dc8u, this, pos.ptr());
        setChildDynamicVec3(vcallGetCurrentChild(), pos.ptr(), 0x100fbe0cu);
        if (isChildFinishedOrFailed(vcallGetCurrentChild()))
            botw::abi::call<void>(0x02632f70u, this);
        return;
    }

    if (checkAiState(this, 0x100fbdf4u)) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x40));
        setChildDynamicVec3(vcallGetCurrentChild(), detail::ptrOf(mTargetPos_d), 0x100fbe0cu);
        if (isChildFinishedOrFailed(vcallGetCurrentChild())) {
            if (void* sub_obj = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
                detail::writeField<u32>(this, 0x28, detail::readField<u32>(sub_obj, 0x40));
                detail::writeField<u32>(this, 0x2c, detail::readField<u32>(sub_obj, 0x44));
                detail::writeField<u32>(this, 0x30, detail::readField<u32>(sub_obj, 0x48));
                normalizeMemberVec(this, 0x28, half, three);
            }
            if (detail::readField<s32>(this, 0x38) < 3) {
                botw::abi::call<void>(0x02632f70u, this);
            } else {
                triggerDropAttack(this, timer_bits, zero_bits);
            }
        }
        return;
    }

    if (checkAiState(this, 0x100fbdfcu)) {
        setChildDynamicVec3(vcallGetCurrentChild(), detail::ptrOf(mTargetPos_d), 0x100fbe0cu);
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x02632dc8u, this, pos.ptr());
        setChildDynamicVec3(vcallGetCurrentChild(), pos.ptr(), 0x100fbde4u);
        if (isChildFinishedOrFailed(vcallGetCurrentChild()))
            botw::abi::call<void>(0x02632b90u, this);
    }
}

BOTW_EXPORT(0x0263451c, &GanonBattleOnWallRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02632b18, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02633054, &GanonBattleOnWallRoot::calc_);
BOTW_EXPORT(0x02633c28, &GanonBattleOnWallRoot::loadParams_);

} // namespace uking::ai
