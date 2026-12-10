// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionItemAmiiboCreateFromDropTable.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896ecu, 0x104896e8u, 0x10072d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072c20u>>(type);
}

void ItemAmiiboCreateFromDropTable::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x8bd);
    if (val_1 != 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(this, 0x8b4);
    botw::abi::tail_call<void>(0x0348ec20u, val_2);
}

BOTW_EXPORT(0x022b3704, &ItemAmiiboCreateFromDropTable::leave_);
BOTW_EXPORT(0x022b5370, &ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
