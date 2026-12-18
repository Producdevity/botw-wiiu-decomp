#include "Game/Actor/Action/actionSceneSoundSetStartProcAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

[[maybe_unused]] bool isEqualToConst(const sead::SafeString& lhs, u32 rhs_cstr_addr) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::NoInitTag{});
    rhs->mStringTop = gptr<const char>::from_raw(rhs_cstr_addr);
    rhs->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);

    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    detail::vcallAt<void>(&lhs, 0x04, 0x1c);
    const char* a = lhs.cstr();
    detail::vcallAt<void>(rhs.ptr(), 0x04, 0x1c);
    const char* b = rhs->cstr();
    if (a == b) {
        return true;
    }

    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb) {
            return false;
        }
        if (ca == nul) {
            return true;
        }
    }
    return false;
#else
    (void)lhs;
    (void)rhs_cstr_addr;
    return false;
#endif
}

} // namespace

bool SceneSoundSetStartProcAction::oneShot_() {
#if BOTW_GUEST_LAYOUT
    s32 bgm_type = 6;
    if (isEqualToConst(mBgmCtrlType_d, 0x102d3094u)) {
        bgm_type = 8;
    } else if (isEqualToConst(mBgmCtrlType_d, 0x102d30ccu)) {
        bgm_type = 4;
    } else if (isEqualToConst(mBgmCtrlType_d, 0x102d30acu)) {
        bgm_type = 5;
    } else if (isEqualToConst(mBgmCtrlType_d, 0x102d309cu)) {
        bgm_type = 3;
    } else if (isEqualToConst(mBgmCtrlType_d, 0x102d30a4u)) {
        bgm_type = 0;
    }

    s32 se_type = 3;
    if (isEqualToConst(mSeCtrlType_d, 0x102d30c0u)) {
        se_type = 1;
    } else if (isEqualToConst(mSeCtrlType_d, 0x102d30a4u)) {
        se_type = 0;
    }

    auto* mgr = detail::readGlobalPtr(0x1047c390u);
    auto* obj = detail::readPtr(mgr, 0x4c);
    botw::GuestLocal<be<s32>> bgm_arg(bgm_type);
    botw::GuestLocal<be<s32>> se_arg(se_type);
    if (detail::readField<u8>(obj, 0x4e8) != 0u) {
        botw::abi::call<void>(0x03575230u, obj, bgm_arg.ptr(), se_arg.ptr());
    } else {
        botw::abi::call<void>(0x03573590u, obj, bgm_arg.ptr(), se_arg.ptr());
    }
    return true;
#else
    return true;
#endif
}

bool SceneSoundSetStartProcAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900fcu, 0x1049408cu, 0x102d3084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d3074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d3064u>>(type);
}

void SceneSoundSetStartProcAction::loadParams_() {
    getDynamicParam(&mBgmCtrlType_d, "BgmCtrlType");
    getDynamicParam(&mSeCtrlType_d, "SeCtrlType");
}

BOTW_EXPORT(0x0350935c, &SceneSoundSetStartProcAction::oneShot_);
BOTW_EXPORT(0x03509838, &SceneSoundSetStartProcAction::loadParams_);
BOTW_EXPORT(0x03509308, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03509db0, &SceneSoundSetStartProcAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
