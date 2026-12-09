// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkMultiSleep.h"

namespace uking::action {

bool ForkMultiSleep::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c40u, 0x10488c44u, 0x100561a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10056198u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10056188u>>(type);
}

void ForkMultiSleep::leave_() {}

void ForkMultiSleep::loadParams_() {
    getStaticParam(&mNum_s, "Num");
    getStaticParam(&mPartsBaseName_s, "PartsBaseName");
}

void ForkMultiSleep::calc_() {}

BOTW_EXPORT(0x02214510, &ForkMultiSleep::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02214000, &ForkMultiSleep::leave_);
BOTW_EXPORT(0x02214004, &ForkMultiSleep::loadParams_);

BOTW_EXPORT(0x02213ffc, &ForkMultiSleep::calc_);

} // namespace uking::action
