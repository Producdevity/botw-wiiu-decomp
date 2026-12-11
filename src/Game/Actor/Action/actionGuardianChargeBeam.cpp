// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianChargeBeam.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HardModeMgrView {
    BOTW_PAD(0x00, 0x14);
    be<u32> mMask14{};
    be<u32> mFlags18{};
};
BOTW_CHECK_OFFSET(HardModeMgrView, mMask14, 0x14);
BOTW_CHECK_OFFSET(HardModeMgrView, mFlags18, 0x18);

} // namespace

void GuardianChargeBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mElapsed = 0.0f;
    mTargetTime = static_cast<f32>(static_cast<f64>(static_cast<f32>(*detail::ptrOf(mTime_s))));
    auto* mgr = detail::ptrOf(
        *reinterpret_cast<const gptr<HardModeMgrView>*>(detail::globalPtr(0x1046ce34u)));
    if (mgr && (static_cast<u32>(mgr->mFlags18) & 1u) != 0 &&
        (static_cast<u32>(mgr->mMask14) & (1u << 6)) != 0) {
        auto* rng =
            detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
        const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
        if (static_cast<u32>((static_cast<u64>(r) * 5ull) >> 32) == 0) {
            mTargetTime =
                static_cast<f32>(mTargetTime) + static_cast<f32>(*detail::ptrOf(mTimeRand_s));
        }
    }
}

void GuardianChargeBeam::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mChargeRadius_s, "ChargeRadius");
    getStaticParam(&mColor_s, "Color");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool GuardianChargeBeam::init_(sead::Heap* heap) { return true; }

void GuardianChargeBeam::leave_() {}

bool GuardianChargeBeam::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048929cu, 0x104892a0u, 0x10068308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100682f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100682e8u>>(type);
}

BOTW_EXPORT(0x0226e574, &GuardianChargeBeam::loadParams_);

BOTW_EXPORT(0x0226e3c8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0226e41c, &GuardianChargeBeam::init_);
BOTW_EXPORT(0x0226e424, &GuardianChargeBeam::enter_);
BOTW_EXPORT(0x0226e570, &GuardianChargeBeam::leave_);
BOTW_EXPORT(0x0226ea0c, &GuardianChargeBeam::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
