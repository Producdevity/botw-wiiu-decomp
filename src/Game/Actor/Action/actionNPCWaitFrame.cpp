// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCWaitFrame.h"

namespace uking::action {

bool NPCWaitFrame::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489edcu, 0x10489ee0u, 0x10088888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489eccu, 0x10489ed0u, 0x10088878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088858u>>(type);
}

BOTW_EXPORT(0x0233c12c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0233ab60u>);
BOTW_EXPORT(0x0233c394, &NPCWaitFrame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
