#include "Game/Actor/AI/aiGolemSleepTypeSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

bool safeStringEquals(sead::SafeString* lhs, const char* rhs_str) {
    botw::GuestLocal<sead::SafeString> rhs(rhs_str);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(lhs, 0x4u, 2);
    virtualCall<void>(rhs.ptr(), 0x4u, 2);
    const char* a = lhs->cstr();
    const char* b = rhs->cstr();
    if (a == b)
        return true;
    for (u32 i = 0; i <= 0x80000u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == 0u)
            return true;
    }
    return false;
}

} // namespace

void GolemSleepTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (safeStringEquals(&mSleepType_s, rodataStr<0x10103f00u>("SleepForward_A"))) {
        botw::abi::call<void>(0x037b8284u, this, rodataStr<0x10103f10u>("仰向けA"), params);
        return;
    }
    if (safeStringEquals(&mSleepType_s, rodataStr<0x10103f1cu>("SleepForward_B"))) {
        botw::abi::call<void>(0x037b8284u, this, rodataStr<0x10103f2cu>("仰向けB"), params);
        return;
    }
    if (safeStringEquals(&mSleepType_s, rodataStr<0x10103ec8u>("SleepBack_A"))) {
        botw::abi::call<void>(0x037b8284u, this, rodataStr<0x10103ee0u>("うつ伏せA"), params);
        return;
    }
    if (safeStringEquals(&mSleepType_s, rodataStr<0x10103ed4u>("SleepBack_B"))) {
        botw::abi::call<void>(0x037b8284u, this, rodataStr<0x10103ef0u>("うつ伏せB"), params);
        return;
    }
    botw::abi::call<void>(0x037b8284u, this, rodataStr<0x10103f10u>("仰向けA"), params);
}

bool GolemSleepTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c2dcu, 0x1048c2e0u, 0x10103eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10103ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10103e98u>>(type);
}

bool GolemSleepTypeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool GolemSleepTypeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x026656e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02665744, &GolemSleepTypeSelect::enter_);
BOTW_EXPORT(0x02665ae4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02665b20, &aiPostLeave);
BOTW_EXPORT(0x02665b2c, &GolemSleepTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02665be8, &GolemSleepTypeSelect::isFinished);

BOTW_EXPORT(0x02665c24, &GolemSleepTypeSelect::isFailed);

} // namespace uking::ai
