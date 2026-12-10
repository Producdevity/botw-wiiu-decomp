// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMultiVacuumBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool MultiVacuumBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b84u, 0x10489b80u, 0x1007eaa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007e9b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007e9a8u>>(type);
}

void MultiVacuumBase::leave_() {
#if BOTW_NATIVE_LAYOUT
    const char* src = "Vacuum0";
#else
    const char* src = reinterpret_cast<const char*>(detail::globalPtr(0x1007eb1cu));
#endif
    char* dst = detail::ptrOf(mVacuumBoneBuf);
    if (dst == src) {
        return;
    }
    s32 len = 7;
    s32 cap = static_cast<s32>(mVacuumBoneBufSize);
    if (!(len < cap)) {
        len = cap - 1;
    }
    botw::abi::call<void>(0x0200bfccu, dst, src, static_cast<u32>(len), 0);
#if BOTW_NATIVE_LAYOUT
    dst[len] = '\0';
#else
    *botw::gptr<char>::from_raw(mVacuumBoneBuf.raw() + static_cast<u32>(len)).get() = '\0';
#endif
}

void MultiVacuumBase::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAddTimeVacuuming_s, "AddTimeVacuuming");
    getStaticParam(&mAddTimeNearVacuuming_s, "AddTimeNearVacuuming");
    getStaticParam(&mVacuumNum_s, "VacuumNum");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mEndDist_s, "EndDist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mTargetAccRate_s, "TargetAccRate");
    getStaticParam(&mTargetSpeed_s, "TargetSpeed");
    getStaticParam(&mBaseWeight_s, "BaseWeight");
    getStaticParam(&mVacuumAngle_s, "VacuumAngle");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mEndAS_s, "EndAS");
    getStaticParam(&mVacuumPosOffset_s, "VacuumPosOffset");
}

BOTW_EXPORT(0x02303b9c, &MultiVacuumBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02303220, &MultiVacuumBase::leave_);
BOTW_EXPORT(0x02303300, &MultiVacuumBase::loadParams_);

} // namespace uking::action
