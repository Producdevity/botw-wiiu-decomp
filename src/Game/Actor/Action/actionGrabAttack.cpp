// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabAttack.h"

namespace uking::action {

bool GrabAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891fcu, 0x10489200u, 0x100668fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104891ecu, 0x104891f0u, 0x100668ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100668dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100668ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100668bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100668acu>>(type);
}

void GrabAttack::loadParams_() {
    botw::abi::call<void>(0x02266eb0u, this);
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAtRigidBodyName_s, "AtRigidBodyName");
}

BOTW_EXPORT(0x02268c28, &GrabAttack::loadParams_);
BOTW_EXPORT(0x022685e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022690fc, &GrabAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
