// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterFloatElectricParalysis.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaterFloatElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af50u, 0x1048af54u, 0x100bb090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f9cu, 0x10489fa0u, 0x100bb080u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x100bb070u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100bb060u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bb050u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bb040u>>(type);
}

void WaterFloatElectricParalysis::loadParams_() { botw::abi::tail_call<void>(0x02345a8cu, this); }

BOTW_EXPORT(0x0245d218, &WaterFloatElectricParalysis::loadParams_);
BOTW_EXPORT(0x0245d4e4, &WaterFloatElectricParalysis::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0245d090,
            &constructActionWithPad<WaterFloatElectricParalysis, 0x100bb0e4u, 0x02345928u, 0x38u>);

} // namespace uking::action
