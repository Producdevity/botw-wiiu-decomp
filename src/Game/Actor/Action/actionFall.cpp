// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFall.h"

namespace uking::action {

bool Fall::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488620u, 0x1048861cu, 0x10045c48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10045c38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045c28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045c18u>>(type);
}

BOTW_EXPORT(0x021cf5a0, &Fall::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021cf6a4, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
