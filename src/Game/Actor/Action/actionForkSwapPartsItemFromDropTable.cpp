// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSwapPartsItemFromDropTable.h"

namespace uking::action {

bool ForkSwapPartsItemFromDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488e2cu, 0x10488e30u, 0x1005a56cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1005a4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a4d4u>>(type);
}

bool ForkSwapPartsItemFromDropTable::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}

void ForkSwapPartsItemFromDropTable::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkSwapPartsItemFromDropTable::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this); // base::loadParams_
    getStaticParam(&mPartsKey0_s, "PartsKey0");
    getStaticParam(&mPartsKey1_s, "PartsKey1");
    getStaticParam(&mPartsKey2_s, "PartsKey2");
    getStaticParam(&mPartsKey3_s, "PartsKey3");
    getStaticParam(&mPartsKey4_s, "PartsKey4");
}

BOTW_EXPORT(0x02224b20, &ForkSwapPartsItemFromDropTable::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02223f04, &ForkSwapPartsItemFromDropTable::init_);
BOTW_EXPORT(0x022244ec, &ForkSwapPartsItemFromDropTable::leave_);
BOTW_EXPORT(0x022244f0, &ForkSwapPartsItemFromDropTable::loadParams_);

} // namespace uking::action
