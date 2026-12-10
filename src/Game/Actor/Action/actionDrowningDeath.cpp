// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDrowningDeath.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DrowningDeath::loadParams_() {
    getStaticParam(&mPosBaseRagdollRbName_s, "PosBaseRagdollRbName");
}

bool DrowningDeath::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488050u, 0x10488054u, 0x100353bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100353acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003539cu>>(type);
}

void DrowningDeath::leave_() {
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x18), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x18), res_1);
}

BOTW_EXPORT(0x02171828, &DrowningDeath::leave_);
BOTW_EXPORT(0x02171868, &DrowningDeath::loadParams_);
BOTW_EXPORT(0x02171b70, &DrowningDeath::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
