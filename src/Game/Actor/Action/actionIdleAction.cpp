// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIdleAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void IdleAction::loadParams_() { getDynamicParam(&mDisablePhysics_d, "DisablePhysics"); }

bool IdleAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe04u, 0x104925ecu, 0x10281e40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281e30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10281e20u>>(type);
}

void IdleAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(detail::ptrOf(mDisablePhysics_d), 0x0) != 0u) {
        const u32 packed_state = botw::abi::call<u32>(0x037af7f8u, actor);
        detail::writeField<u8>(this, 0x14, static_cast<u8>((packed_state >> 24) & 0xffu));
    }

    actor = detail::ptrOf(mActor);
    const auto* actor_name = detail::fieldPtr<const sead::SafeString>(actor, 0x4);
    botw::GuestLocal<sead::SafeString> target_name(sead::SafeString::fromGuestAddr(0x1028203cu));
    if (!actor_name->isEqual(*target_name)) {
        return;
    }

    const char* mode_str =
        botw::abi::call<const char*>(0x031ca3a4u, detail::readGlobal<u32>(0x1046d3acu));
    botw::GuestLocal<sead::SafeString> cur_mode(mode_str);
    botw::GuestLocal<sead::SafeString> expected_mode(sead::SafeString::fromGuestAddr(0x1028204cu));
    if (!cur_mode->isEqual(*expected_mode)) {
        return;
    }

    void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (sub != nullptr) {
        botw::abi::call<void>(0x0344ae90u, sub, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344afc8u, sub, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344b964u, sub, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8));
        botw::abi::call<void>(0x0344a078u, sub);
    }
}

void IdleAction::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    detail::setFinished(this);
    mFlags.set(Flag_Changeable);
}

void IdleAction::leave_() {
    if (detail::readField<u8>(detail::ptrOf(mDisablePhysics_d), 0x0) != 0u) {
        botw::abi::call<void>(0x037af9d8u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x14));
    }

    void* actor = detail::ptrOf(mActor);
    const auto* actor_name = detail::fieldPtr<const sead::SafeString>(actor, 0x4);
    botw::GuestLocal<sead::SafeString> target_name(sead::SafeString::fromGuestAddr(0x10282058u));
    if (!actor_name->isEqual(*target_name)) {
        return;
    }

    const char* mode_str =
        botw::abi::call<const char*>(0x031ca3a4u, detail::readGlobal<u32>(0x1046d3acu));
    botw::GuestLocal<sead::SafeString> cur_mode(mode_str);
    botw::GuestLocal<sead::SafeString> mode_a(sead::SafeString::fromGuestAddr(0x10282068u));
    bool matched = true;
    if (!cur_mode->isEqual(*mode_a)) {
        botw::GuestLocal<sead::SafeString> mode_b(sead::SafeString::fromGuestAddr(0x10282074u));
        if (!cur_mode->isEqual(*mode_b)) {
            matched = false;
        }
    }

    if (matched) {
        void* sub = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
        if (sub != nullptr) {
            botw::abi::call<void>(0x0344a064u, sub);
        }
    }
}

BOTW_EXPORT(0x03115208, &IdleAction::enter_);
BOTW_EXPORT(0x03115444, &IdleAction::calc_);
BOTW_EXPORT(0x031154b4, &IdleAction::leave_);
BOTW_EXPORT(0x031151ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03115708, &IdleAction::loadParams_);
BOTW_EXPORT(0x031161fc, &IdleAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
