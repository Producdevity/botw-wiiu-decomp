// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseFreeze.h"

namespace uking::action {

bool HorseFreeze::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487488u, 0x1048748cu, 0x1006c5a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006c598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006c588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006c578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006c568u>>(type);
}

BOTW_EXPORT(0x02283af0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0228459c, &HorseFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
