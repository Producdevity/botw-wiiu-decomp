#include "Game/Actor/AI/aiDragonIceWaitRunel.h"

namespace uking::ai {

bool DragonIceWaitRunel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bae4u, 0x1048bae8u, 0x100e3638u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e3628u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e3618u>>(type);
}

BOTW_EXPORT(0x02574efc, (&constructAiZero<DragonIceWaitRunel, kAiCtor, 0x100e36ccu>));
BOTW_EXPORT(0x02574f60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02575310, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0257534c, &aiPostLeave);
BOTW_EXPORT(0x02575358, &DragonIceWaitRunel::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
