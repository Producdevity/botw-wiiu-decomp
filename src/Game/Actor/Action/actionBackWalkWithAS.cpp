// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackWalkWithAS.h"

namespace uking::action {

bool BackWalkWithAS::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487588u, 0x1048758cu, 0x100210ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487580u, 0x10487584u, 0x100210bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x100210acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002109cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002108cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002107cu>>(type);
}

void BackWalkWithAS::loadParams_() {
    botw::abi::call<void>(0x0230b268u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x02100b60, &BackWalkWithAS::loadParams_);
BOTW_EXPORT(0x02100a04, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230b068u>);
BOTW_EXPORT(0x02100c90, &BackWalkWithAS::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
