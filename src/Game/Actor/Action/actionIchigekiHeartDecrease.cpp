// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIchigekiHeartDecrease.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct IchigekiLifeView {
    BOTW_PAD(0x00, 0x1c);
    be<s32> mVal1c{};
    be<s32> mSub20{};
};
BOTW_CHECK_OFFSET(IchigekiLifeView, mVal1c, 0x1c);
BOTW_CHECK_OFFSET(IchigekiLifeView, mSub20, 0x20);

struct IchigekiMgrView {
    BOTW_PAD(0x00, 0x30);
    gptr<void> mActor30{};
};
BOTW_CHECK_OFFSET(IchigekiMgrView, mActor30, 0x30);

struct IchigekiUiMgrView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mCount{};
    gptr<gptr<void>> mScreens{};
};
BOTW_CHECK_OFFSET(IchigekiUiMgrView, mCount, 0x14);
BOTW_CHECK_OFFSET(IchigekiUiMgrView, mScreens, 0x18);

void* getHeartScreen() {
    const auto* mgr = detail::readGlobalPtr<const IchigekiUiMgrView>(0x1047e650u);
    auto* screens = detail::ptrOf(mgr->mScreens);
    void* screen = static_cast<u32>(mgr->mCount) > 36u ? detail::ptrOf(screens[36])
                                                       : detail::ptrOf(screens[0]);
    if (detail::readGlobal<s32>(0x10486fe4u) == 0) {
        detail::writeGlobal<u32>(0x10486fe8u, 0x1000e9a8u);
        detail::writeGlobal<s32>(0x10486fe4u, 1);
    }
    if (screen && detail::vcallAt<s32>(screen, 0x0c, 0x14, detail::globalPtr(0x10486fe8u)) == 0)
        screen = nullptr;
    return screen;
}

} // namespace

void IchigekiHeartDecrease::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mElapsedTime = detail::readGlobal<f32>(0x1000e9b8u);
    mStartLife = botw::abi::call<s32>(0x02d49a54u, detail::readGlobalPtr(0x10463f38u));
    const auto* life = detail::readGlobalPtr<const IchigekiLifeView>(0x1046989cu);
    if (static_cast<s32>(life->mSub20) != 0) {
        const s32 diff = static_cast<s32>(life->mVal1c) - static_cast<s32>(life->mSub20);
        mStartLife = diff;
        mTargetLife = diff;
        const auto* mgr = detail::readGlobalPtr<const IchigekiMgrView>(0x10463f38u);
        detail::vcallAt<void>(detail::ptrOf(mgr->mActor30), 0xe8, 0xa24, 0);
    }

    if (void* screen = getHeartScreen()) {
        if (botw::abi::call<s32>(0x03a3e880u, screen) == 0) {
            detail::vcallAt<void>(screen, 0x0c, 0x2c, 1);
        }
    } else {
        botw::abi::call<void>(0x03080a14u, 36, 0);
        if (void* screen2 = getHeartScreen()) {
            detail::vcallAt<void>(screen2, 0x0c, 0x2c, 1);
        }
    }
}

void IchigekiHeartDecrease::leave_() {
    if (void* mgr = detail::readGlobalPtr(0x10463f38u)) {
        botw::abi::call<void>(0x02d49a0cu, mgr, 1u);
    }
}

void IchigekiHeartDecrease::loadParams_() {
    getDynamicParam(&mUseFrame_d, "UseFrame");
    getDynamicParam(&mIsUseConstSpeed_d, "IsUseConstSpeed");
}

bool IchigekiHeartDecrease::init_(sead::Heap* heap) { return true; }

bool IchigekiHeartDecrease::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ff0u, 0x10486ff4u, 0x1000e968u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e948u>>(type);
}

BOTW_EXPORT(0x0207f2d8, &IchigekiHeartDecrease::leave_);
BOTW_EXPORT(0x0207f2f0, &IchigekiHeartDecrease::loadParams_);

BOTW_EXPORT(0x0207ec1c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207ec70, &IchigekiHeartDecrease::init_);
BOTW_EXPORT(0x0207ec78, &IchigekiHeartDecrease::enter_);
BOTW_EXPORT(0x0207fa14, &IchigekiHeartDecrease::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
