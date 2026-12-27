#include "Game/Actor/Action/actionSceneSoundCtrlAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

template <u32 GuestAddr> const char* rodataCstr(const char* literal) {
#if BOTW_GUEST_LAYOUT
    (void)literal;
    return detail::globalPtr<const char>(GuestAddr);
#else
    return literal;
#endif
}

bool isEqualToConst(const sead::SafeString& lhs, const char* rhs_cstr) {
    botw::GuestLocal<sead::SafeString> rhs(rhs_cstr);
    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    const char* const lhs_cstr = lhs.cstr();
    detail::vcallAt<void>(rhs.ptr(), 0x04, 0x1c);
    const char* const rhs_str = rhs->cstr();
    if (lhs_cstr == rhs_str) {
        return true;
    }

    const u8 terminator = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ch_a = static_cast<u8>(lhs_cstr[i]);
        const u8 ch_b = static_cast<u8>(rhs_str[i]);
        if (ch_a != ch_b) {
            return false;
        }
        if (ch_a == terminator) {
            return true;
        }
    }
    return false;
}

} // namespace

bool SceneSoundCtrlAction::oneShot_() {
    s32 bgm_type = 0;
    if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2ac0u>("Start"))) {
        bgm_type = 1;
    } else if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2ae0u>("StartWithFade"))) {
        bgm_type = 2;
    } else if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2ac8u>("Stop"))) {
        bgm_type = 3;
    } else if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2b20u>("StopWithFade"))) {
        bgm_type = 4;
    } else if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2ad0u>("Reduce"))) {
        bgm_type = 6;
    } else if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2af0u>("ReduceOff"))) {
        bgm_type = 7;
    } else if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2ad8u>("Mute"))) {
        bgm_type = 8;
    } else if (isEqualToConst(mBgmCtrlType_d, rodataCstr<0x102d2ab8u>("MuteOff"))) {
        bgm_type = 9;
    }

    s32 se_type = 0;
    if (isEqualToConst(mSeCtrlType_d, rodataCstr<0x102d2afcu>("EnvReduce"))) {
        se_type = 3;
    } else if (isEqualToConst(mSeCtrlType_d, rodataCstr<0x102d2b30u>("EnvReduceOff"))) {
        se_type = 4;
    } else if (isEqualToConst(mSeCtrlType_d, rodataCstr<0x102d2b08u>("WorldMute"))) {
        se_type = 1;
    } else if (isEqualToConst(mSeCtrlType_d, rodataCstr<0x102d2b40u>("WorldMuteOff"))) {
        se_type = 2;
    } else if (isEqualToConst(mSeCtrlType_d, rodataCstr<0x102d2b14u>("TitleMute"))) {
        se_type = 5;
    }

    auto* mgr = detail::readGlobalPtr(0x1047c390u);
    auto* sound_ctrl = detail::readPtr(mgr, 0x4c);
    botw::GuestLocal<be<s32>> bgm_arg(bgm_type);
    botw::GuestLocal<be<s32>> se_arg(se_type);
    botw::abi::call<void>(0x03573590u, sound_ctrl, bgm_arg.ptr(), se_arg.ptr());
    return true;
}

bool SceneSoundCtrlAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900ecu, 0x1049407cu, 0x102d2aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d2a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d2a88u>>(type);
}

void SceneSoundCtrlAction::loadParams_() {
    getDynamicParam(&mBgmCtrlType_d, "BgmCtrlType");
    getDynamicParam(&mSeCtrlType_d, "SeCtrlType");
}

BOTW_EXPORT(0x03506ebc, &SceneSoundCtrlAction::oneShot_);
BOTW_EXPORT(0x03507718, &SceneSoundCtrlAction::loadParams_);
BOTW_EXPORT(0x03506e68, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03507c90, &SceneSoundCtrlAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
