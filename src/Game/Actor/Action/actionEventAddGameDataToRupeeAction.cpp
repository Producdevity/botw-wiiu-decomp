// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAddGameDataToRupeeAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct GameDataMgrView {
    BOTW_PAD(0x00, 0x710);
    gptr<gptr<void>> mFlagMgr{};
    be<u8> mFlag714{};
};
BOTW_CHECK_OFFSET(GameDataMgrView, mFlagMgr, 0x710);
BOTW_CHECK_OFFSET(GameDataMgrView, mFlag714, 0x714);

} // namespace

void EventAddGameDataToRupeeAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gdm = detail::ptrOf(
        *reinterpret_cast<const gptr<GameDataMgrView>*>(detail::globalPtr(0x1046d5b0u)));
    botw::GuestLocal<be<s32>> addValue;
    *addValue = 0;
    auto* flagMgr = detail::ptrOf(*detail::ptrOf(gdm->mFlagMgr));
    if (botw::abi::call<u32>(0x0320fadcu, flagMgr, addValue.ptr(), &mGameDataIntAddValueName_d,
                             static_cast<u32>(gdm->mFlag714), 1u) != 0) {
        s32 delta = static_cast<s32>(*addValue);
        if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsSignInversion_d)) != 0) {
            delta = -delta;
            *addValue = delta;
        }
        botw::GuestLocal<sead::SafeString> rupeeKey(
            reinterpret_cast<const char*>(detail::globalPtr(0x1003baecu)));
        botw::abi::call<void>(0x03204a14u, gdm, delta, rupeeKey.ptr());
    }
    botw::abi::call<void>(0x03392248u);
}

void EventAddGameDataToRupeeAction::loadParams_() {
    getDynamicParam(&mIsSignInversion_d, "IsSignInversion");
    getDynamicParam(&mGameDataIntAddValueName_d, "GameDataIntAddValueName");
}

bool EventAddGameDataToRupeeAction::init_(sead::Heap* heap) { return true; }

void EventAddGameDataToRupeeAction::leave_() {}

bool EventAddGameDataToRupeeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882bcu, 0x104882c0u, 0x1003badcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003baccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003babcu>>(type);
}

void EventAddGameDataToRupeeAction::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03392260u, this);
    if (res_1 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0219732c, &EventAddGameDataToRupeeAction::enter_);
BOTW_EXPORT(0x021973d4, &EventAddGameDataToRupeeAction::calc_);
BOTW_EXPORT(0x02197414, &EventAddGameDataToRupeeAction::loadParams_);

BOTW_EXPORT(0x021972d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02197324, &EventAddGameDataToRupeeAction::init_);
BOTW_EXPORT(0x02197410, &EventAddGameDataToRupeeAction::leave_);
BOTW_EXPORT(0x02197ac4, &EventAddGameDataToRupeeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
