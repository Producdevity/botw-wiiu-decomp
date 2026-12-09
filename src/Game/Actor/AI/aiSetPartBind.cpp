// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSetPartBind.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool SetPartBind::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da00u, 0x1048da04u, 0x10151cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10151cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10151cb0u>>(type);
}

void SetPartBind::loadParams_() {
    getStaticParam(&mBaseNodeName_s, "BaseNodeName");
    getStaticParam(&mPartialNodeName_s, "PartialNodeName");
}

void SetPartBind::leave_() { botw::abi::call<void>(0x02899efcu, this); }

bool SetPartBind::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool SetPartBind::isFailed() const { return forwardChildBool<0x24u>(this); }

bool SetPartBind::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x0289a0a4, &SetPartBind::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02899bf0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02899f6c, &SetPartBind::loadParams_);

BOTW_EXPORT(0x02899f68, &SetPartBind::leave_);
BOTW_EXPORT(0x0289a160, &SetPartBind::isChangeable);
BOTW_EXPORT(0x0289a19c, &SetPartBind::isFailed);
BOTW_EXPORT(0x0289a1d8, &SetPartBind::isFinished);

} // namespace uking::ai
