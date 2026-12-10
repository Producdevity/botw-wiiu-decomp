// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCInfoOffHorse.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCInfoOffHorse::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d30u, 0x10489d34u, 0x10083ce8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10083cd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10083cc8u>>(type);
}

bool NPCInfoOffHorse::oneShot_() {
    u32 res_1 = botw::abi::call<u32>(0x03076b58u, this);
    if (res_1 == 0) {
        return false;
    }
    botw::abi::call<void>(0x03076a7cu, res_1);
    return true;
}

BOTW_EXPORT(0x023179c8, &NPCInfoOffHorse::oneShot_);
BOTW_EXPORT(0x02317910, &constructAction<NPCInfoOffHorse, 0x10083d0cu>);
BOTW_EXPORT(0x02317974, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02317cd0, &NPCInfoOffHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
