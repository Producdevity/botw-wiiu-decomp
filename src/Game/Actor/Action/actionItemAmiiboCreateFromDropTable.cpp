// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionItemAmiiboCreateFromDropTable.h"

namespace uking::action {

bool ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896ecu, 0x104896e8u, 0x10072d10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072c20u>>(type);
}

BOTW_EXPORT(0x022b5370, &ItemAmiiboCreateFromDropTable::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
