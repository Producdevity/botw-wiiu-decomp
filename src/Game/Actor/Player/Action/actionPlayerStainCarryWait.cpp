// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerStainCarryWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerStainCarryWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049003cu, 0x104910d8u, 0x101d9244u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d9234u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d9224u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d9214u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d9204u>>(type);
}

void PlayerStainCarryWait::calc_() {
    void* carry_mgr = detail::readGlobalPtr(0x104636b0u);
    if (carry_mgr) {
        if (botw::abi::call<u32>(0x02a10218u, carry_mgr) == 0u) {
            botw::abi::call<void>(0x02d4b3d4u, detail::ptrOf(mActor), 1u);
        } else {
            botw::GuestLocal<sead::SafeString> expected_anim(
                sead::SafeString::fromGuestAddr(0x101d9288u));
            void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
            auto* cur_anim = botw::abi::call<sead::SafeString*>(0x0370e458u, as_ctrl, 1u, 1u);
            cur_anim->callAssureTermination();
            cur_anim->callAssureTermination();
            const char* cur_str = cur_anim->cstr();
            expected_anim->callAssureTermination();
            const char* exp_str = expected_anim->cstr();
            bool equal = (cur_str == exp_str);
            if (!equal) {
                const u8 nul = detail::readGlobal<u8>(0x10263a00u);
                for (s32 i = 0; i < 0x80001; ++i) {
                    if (cur_str[i] != exp_str[i]) {
                        break;
                    }
                    if (static_cast<u8>(cur_str[i]) == nul) {
                        equal = true;
                        break;
                    }
                }
            }
            if (!equal) {
                botw::GuestLocal<sead::SafeString> slot_name(
                    sead::SafeString::fromGuestAddr(0x101d9264u));
                botw::abi::call<void>(0x0370ee34u, detail::readPtr(detail::ptrOf(mActor), 0x394),
                                      0x31u, slot_name.ptr(), 0u);
                botw::abi::call<void>(0x02d4b14cu, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d9288u), 0u,
                                      detail::readGlobal<f32>(0x101d9254u));
            }
            if (static_cast<u8>(mReceivedReleaseMsg) != 0u) {
                botw::abi::call<void>(0x02d4b8bcu, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d926cu));
                mReceivedReleaseMsg = 0;
            }
        }
    }
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    detail::setFinished(this);
}

void PlayerStainCarryWait::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10469978u);
    if (gval_1 == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x02eb6e94u, gval_1);
}

bool PlayerStainCarryWait::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) != 0x08000003u)
        return false;
    mReceivedReleaseMsg = 1;
    return true;
}

void PlayerStainCarryWait::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr s32 kPlayerFlags = 0x8dc;
    constexpr s32 kASList = 0x394;
    constexpr u32 kDemoWait = 0x101d9258u;
    botw::abi::call<void>(0x02c64378u, this, params);
    auto* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, kPlayerFlags,
                            detail::readField<u32>(player, kPlayerFlags) | 1u);
    botw::GuestLocal<sead::SafeString> demo_wait(sead::SafeString::fromGuestAddr(kDemoWait));
    const auto* current_as = botw::abi::call<const sead::SafeString*>(
        0x0370e458u, detail::readPtr(detail::ptrOf(mActor), kASList), 0, 0);
    if (!current_as->isEqual(*demo_wait)) {
        botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor),
                              detail::globalPtr<const char>(kDemoWait), 1, -1.0f);
    }
    mReceivedReleaseMsg = 0;
}

BOTW_EXPORT(0x02cdadd4, &PlayerStainCarryWait::calc_);
BOTW_EXPORT(0x02cdaf60, &PlayerStainCarryWait::leave_);
BOTW_EXPORT(0x02cdaf74, &PlayerStainCarryWait::handleMessage_);
BOTW_EXPORT(0x02cdb2a8, &PlayerStainCarryWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cdb3e8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cdaca8, &PlayerStainCarryWait::enter_);

} // namespace uking::action
