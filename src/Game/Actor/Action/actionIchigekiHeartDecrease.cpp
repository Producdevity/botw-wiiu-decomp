// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIchigekiHeartDecrease.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"
#include "Game/Actor/actorHelpers.h"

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

void IchigekiHeartDecrease::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x1000e9b8u);
    const f32 target_offset = detail::readGlobal<f32>(0x1000e9bcu);
    const s32 mode = static_cast<s32>(*detail::ptrOf(mIsUseConstSpeed_d));

    auto notify_life_ui = [&](s32 life) {
        if (static_cast<s32>(mTargetLife) != life && (static_cast<u32>(life) & 3u) == 0u &&
            static_cast<f32>(mElapsedTime) != zero) {
            if (void* screen = getHeartScreen()) {
                if (life >= 4) {
                    if (life > 4) {
                        detail::vcallAt<void>(screen, 0x0c, 0x214, detail::globalPtr(0x1000e9d8u));
                    } else {
                        botw::abi::call<void>(0x02fb8aa4u, screen);
                        botw::GuestLocal<sead::SafeString> msg(
                            botw::global_ptr_at<const char, 0x1000e9c8u>());
                        botw::abi::call<void>(0x0359bd24u, msg.ptr(), 0u);
                        detail::writeField<u8>(detail::readGlobalPtr(0x1046989cu), 0x26, 1u);
                    }
                }
            }
        }
    };

    f32 use_frame_f = 0.0f;
    f32 elapsed = 0.0f;
    bool need_reload = true;

    if (mode == 0 || mode == 1) {
        use_frame_f = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mUseFrame_d)));
        elapsed = static_cast<f32>(mElapsedTime);
        const f32 start_life = static_cast<f32>(static_cast<s32>(mStartLife));
        const f32 base_life =
            (mode == 0) ? static_cast<f32>(detail::readGlobal<s32>(0x10462ea0u)) : start_life;
        const f32 speed = (base_life - target_offset) / use_frame_f;
        const f32 life_f = detail::nmsub(speed, elapsed, start_life);
        s32 life = actor::toInt(life_f);
        if (static_cast<f32>(life) != life_f && !(life_f < zero))
            life += 1;
        if (mode == 0 && life < 1)
            life = 1;

        if (void* mgr = detail::readGlobalPtr(0x10463f38u)) {
            botw::abi::call<void>(0x02d49a0cu, mgr, life);
            notify_life_ui(life);
            mTargetLife = life;
        } else {
            need_reload = false;
        }
    }

    if (need_reload) {
        use_frame_f = static_cast<f32>(static_cast<s32>(*detail::ptrOf(mUseFrame_d)));
        elapsed = static_cast<f32>(mElapsedTime);
    }

    if (!(elapsed < use_frame_f)) {
        detail::setFinished(this);
        mFlags.set(Flag_Changeable);
    }

    auto* vfr = detail::readGlobalPtr<u8>(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 offset = 0xc0 + (slot < 3u ? static_cast<s32>(slot * 4u) : 0);
    const auto* time_ptr = detail::readPtr<const be<f32>>(vfr, offset);
    mElapsedTime = static_cast<f32>(mElapsedTime) + detail::readField<f32>(time_ptr, 0);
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
BOTW_EXPORT(0x0207ee3c, &IchigekiHeartDecrease::calc_);
BOTW_EXPORT(0x0207fa14, &IchigekiHeartDecrease::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
