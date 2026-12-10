// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoEnemyReset.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool DemoEnemyReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e20u, 0x10487e24u, 0x1002ffb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ffa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ff98u>>(type);
}

void DemoEnemyReset::calc_() {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    if (val_1 == 0) {
        detail::setFinished(this);
    }
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

BOTW_EXPORT(0x021570b8, &DemoEnemyReset::calc_);
BOTW_EXPORT(0x02156e84, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021573a4, &DemoEnemyReset::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
