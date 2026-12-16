// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiOctarockWaterWait.h"

namespace uking::ai {

namespace {

struct OctaSub390View {
    BOTW_PAD(0x00, 0xac);
    be<s32> mStateAC{};
};
BOTW_CHECK_OFFSET(OctaSub390View, mStateAC, 0xac);

struct OctaActorView {
    BOTW_PAD(0x00, 0x390);
    gptr<OctaSub390View> mSub390{};
};
BOTW_CHECK_OFFSET(OctaActorView, mSub390, 0x390);

} // namespace

void OctarockWaterWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFloat3C = 0.0f;

    const s32 rmin = *mRiseDelayTimeMin_s;
    const s32 rmax = *mRiseDelayTimeMax_s;
    const s32 rlo = (rmin < rmax) ? rmin : rmax;
    const s32 rhi = (rmax > rmin) ? rmax : rmin;
    mRiseMin44 = rlo;
    mRiseMax48 = rhi;
    const s32 rval = (rlo == rhi)
                         ? rlo
                         : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(rhi - rlo)) +
                                            static_cast<u32>(rlo));
    mRiseTimer40 = static_cast<f32>(rval);

    const s32 fmin = *mFinishFloatDelayTimeMin_s;
    const s32 fmax = *mFinishFloatDelayTimeMax_s;
    const s32 flo = (fmin < fmax) ? fmin : fmax;
    const s32 fhi = (fmax > fmin) ? fmax : fmin;
    mFloatMin50 = flo;
    mFloatMax54 = fhi;
    const s32 fval = (flo == fhi)
                         ? flo
                         : static_cast<s32>(randomU32(globalRandom(), static_cast<u32>(fhi - flo)) +
                                            static_cast<u32>(flo));
    mFloatTimer4C = static_cast<f32>(fval);
    mFloat58 = -1.0f;

    auto* av = reinterpret_cast<OctaActorView*>(rawPtr(mActor));
    if (static_cast<s32>(rawPtr(av->mSub390)->mStateAC) == 5 ||
        botw::abi::call<u32>(0x027dedb8u, this) == 0u) {
        botw::abi::call<void>(0x027deec8u, this);
    } else {
        botw::abi::call<void>(0x027dee20u, this);
    }
}

bool OctarockWaterWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf54u, 0x1048cf58u, 0x10134e78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10134e58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10134e48u>>(type);
}

bool OctarockWaterWait::init_(sead::Heap* heap) { return true; }

void OctarockWaterWait::leave_() {
    using UnitType = sead::RuntimeTypeInfo::TypeNode<0x10488cc8u, 0x10488cccu, 0x10134e68u>;
    auto* unit = rawPtr(*reinterpret_cast<gptr<void>*>(rawPtr(mOctarockFormChangeUnit_a)));
    if (auto* form_unit = dynamicCast<UnitType>(unit, 0x0u))
        botw::abi::call<void>(0x02b442fcu, form_unit);
    virtualCall<void>(rawPtr(mActor), 0xe8u, 92u, 0u, 0.0f);
}

void OctarockWaterWait::loadParams_() {
    getStaticParam(&mNoRiseTime_s, "NoRiseTime");
    getStaticParam(&mRiseDelayTimeMin_s, "RiseDelayTimeMin");
    getStaticParam(&mRiseDelayTimeMax_s, "RiseDelayTimeMax");
    getStaticParam(&mFinishFloatDelayTimeMin_s, "FinishFloatDelayTimeMin");
    getStaticParam(&mFinishFloatDelayTimeMax_s, "FinishFloatDelayTimeMax");
    getStaticParam(&mMinHeightFromWater_s, "MinHeightFromWater");
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

BOTW_EXPORT(0x027e0880, &OctarockWaterWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027ded5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027dedb0, &OctarockWaterWait::init_);
BOTW_EXPORT(0x027deee4, &OctarockWaterWait::enter_);
BOTW_EXPORT(0x027e0320, &OctarockWaterWait::leave_);
BOTW_EXPORT(0x027e03d8, &OctarockWaterWait::loadParams_);

} // namespace uking::ai
