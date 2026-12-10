// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardWithAS.h"

namespace uking::action {

bool GuardWithAS::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489394u, 0x10489398u, 0x1006a70cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489250u, 0x1048924cu, 0x1006a6fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x1006a6ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006a6dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a6ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a6bcu>>(type);
}

void GuardWithAS::loadParams_() {
    botw::abi::call<void>(0x0226b3ccu, this);
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02279c48, &GuardWithAS::loadParams_);
BOTW_EXPORT(0x02279e78, &GuardWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
