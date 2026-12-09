#include "Game/Actor/Action/actionCustomDuckingEndAction.h"

namespace uking::action {

bool CustomDuckingEndAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fce4u, 0x10493fd8u, 0x102d0f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d0f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d0f60u>>(type);
}

BOTW_EXPORT(0x034fd700, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x034fd8b4, &CustomDuckingEndAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
