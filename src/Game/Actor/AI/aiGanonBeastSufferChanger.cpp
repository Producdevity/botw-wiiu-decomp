// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonBeastSufferChanger.h"

namespace uking::ai {

bool GanonBeastSufferChanger::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c12cu, 0x1048c130u, 0x100fd060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fd050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fd040u>>(type);
}

void GanonBeastSufferChanger::leave_() {}

void GanonBeastSufferChanger::loadParams_() {
    getStaticParam(&mWeakPoint1Time_s, "WeakPoint1Time");
    getStaticParam(&mWeakPoint2Time_s, "WeakPoint2Time");
    getStaticParam(&mWeakPoint3Time_s, "WeakPoint3Time");
    getStaticParam(&mWeakPoint4Time_s, "WeakPoint4Time");
    getStaticParam(&mCloseOption_s, "CloseOption");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mmstxtName_s, "mstxtName");
    getStaticParam(&mlabelName_s, "labelName");
    getStaticParam(&mlabelName2_s, "labelName2");
    getStaticParam(&mlabelName3_s, "labelName3");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
    getAITreeVariable(&mSufferChangeStopCounter_a, "SufferChangeStopCounter");
    getAITreeVariable(&mSimpleDialogUnit_a, "SimpleDialogUnit");
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
}

BOTW_EXPORT(0x0263accc, &GanonBeastSufferChanger::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0263a8d0, &GanonBeastSufferChanger::leave_);
BOTW_EXPORT(0x0263a8d4, &GanonBeastSufferChanger::loadParams_);

} // namespace uking::ai
