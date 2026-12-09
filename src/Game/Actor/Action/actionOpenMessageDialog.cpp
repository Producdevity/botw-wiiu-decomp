// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMessageDialog.h"

namespace uking::action {

bool OpenMessageDialog::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a024u, 0x1048a028u, 0x1008c7c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a01cu, 0x1048a020u, 0x1008c7b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c7a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c798u>>(type);
}

BOTW_EXPORT(0x0234f85c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0234ff10u>);
BOTW_EXPORT(0x0234fce0, &OpenMessageDialog::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
