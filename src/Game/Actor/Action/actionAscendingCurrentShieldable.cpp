// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAscendingCurrentShieldable.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AscendingCurrentShieldable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d70u, 0x10486d74u, 0x1000b044u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d68u, 0x10486d6cu, 0x1000b034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000b024u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000b014u>>(type);
}

bool AscendingCurrentShieldable::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020ea704u, this, heap);
}
void AscendingCurrentShieldable::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020eaee4u, this, params);
}

void AscendingCurrentShieldable::calc_() {
    botw::abi::call<void>(0x020eb100u, this);
    void* sound_handle = detail::readPtr(this, 0x40);
    if (!sound_handle ||
        detail::readField<u32>(sound_handle, 0x0c) != detail::readField<u32>(this, 0x44)) {
        return;
    }
    void* sound_mgr = detail::readGlobalPtr(0x1047c390u);
    const f32 level =
        botw::abi::call<f32>(0x03581a90u, detail::readPtr(sound_mgr, 0x54), detail::ptrOf(mActor));
    const f32 min_level = detail::readGlobal<f32>(0x1000b054u);
    if (level < min_level) {
        return;
    }
    void* current_handle = detail::readPtr(this, 0x40);
    if (!current_handle ||
        detail::readField<u32>(current_handle, 0x0c) != detail::readField<u32>(this, 0x44)) {
        return;
    }
    const f32 clamped = (level >= 0.0f) ? level : min_level;
    const u16 flags_54 = static_cast<u16>(detail::readField<u16>(current_handle, 0x54) | 1u);
    const u16 flags_56 = static_cast<u16>(detail::readField<u16>(current_handle, 0x56) | 1u);
    detail::writeField<f32>(current_handle, 0x58, clamped);
    detail::writeField<u16>(current_handle, 0x54, flags_54);
    detail::writeField<u16>(current_handle, 0x56, flags_56);
}

void AscendingCurrentShieldable::leave_() { botw::abi::tail_call<void>(0x020eb134u, this); }
void AscendingCurrentShieldable::loadParams_() { botw::abi::tail_call<void>(0x020eb244u, this); }

BOTW_EXPORT(0x0206b464, &AscendingCurrentShieldable::init_);
BOTW_EXPORT(0x0206b468, &AscendingCurrentShieldable::enter_);
BOTW_EXPORT(0x0206b46c, &AscendingCurrentShieldable::calc_);
BOTW_EXPORT(0x0206b514, &AscendingCurrentShieldable::leave_);
BOTW_EXPORT(0x0206b518, &AscendingCurrentShieldable::loadParams_);
BOTW_EXPORT(0x0206b410, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020ea5bcu>);
BOTW_EXPORT(0x0206b63c, &AscendingCurrentShieldable::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0206b3ac,
            &constructActionWithPad<AscendingCurrentShieldable, 0x1000b060u, 0x020ea474u, 0x3cu>);

} // namespace uking::action
