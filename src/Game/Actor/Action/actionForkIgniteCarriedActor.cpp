// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkIgniteCarriedActor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkIgniteCarriedActor::calc_() {
    botw::abi::call<void>(0x0221da14u, this);
    detail::vcallAt<void>(mSubObject, 0x08, 0x4c);
    const s32 state = static_cast<s32>(mState);
    if (state == 3) {
        botw::abi::call<void>(0x0221da90u, this);
    } else if (state == 4) {
        botw::abi::call<void>(0x030ea2e0u, this);
    }
}

bool ForkIgniteCarriedActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488bb0u, 0x10488bb4u, 0x10054c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10054bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10054becu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10054bdcu>>(type);
}

BOTW_EXPORT(0x0220e990, &ForkIgniteCarriedActor::calc_);
BOTW_EXPORT(0x0220eb6c, &ForkIgniteCarriedActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
