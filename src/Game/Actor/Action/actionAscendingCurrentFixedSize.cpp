// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAscendingCurrentFixedSize.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void AscendingCurrentFixedSize::loadParams_() {
    botw::abi::call<void>(0x020eb244u, this); // base::loadParams_
    getStaticParam(&mDisableInDemo_s, "DisableInDemo");
    getStaticParam(&mSize_s, "Size");
}

bool AscendingCurrentFixedSize::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104876e0u, 0x104876e4u, 0x1001d624u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d68u, 0x10486d6cu, 0x1001d614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001d604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001d5f4u>>(type);
}

void AscendingCurrentFixedSize::calc_() { botw::abi::tail_call<void>(0x020eb100u, this); }
void AscendingCurrentFixedSize::leave_() { botw::abi::tail_call<void>(0x020eb134u, this); }

BOTW_EXPORT(0x020eb610, &AscendingCurrentFixedSize::calc_);
BOTW_EXPORT(0x020eb614, &AscendingCurrentFixedSize::leave_);
BOTW_EXPORT(0x020eb618, &AscendingCurrentFixedSize::loadParams_);

BOTW_EXPORT(0x020eb51c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020ea5bcu>);
BOTW_EXPORT(0x020eb7a0, &AscendingCurrentFixedSize::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020eb4ac,
            &constructActionWithPad<AscendingCurrentFixedSize, 0x1001d654u, 0x020ea474u, 0x3cu>);

} // namespace uking::action
