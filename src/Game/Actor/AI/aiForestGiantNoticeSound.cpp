#include "Game/Actor/AI/aiForestGiantNoticeSound.h"

namespace uking::ai {

void ForestGiantNoticeSound::leave_() { botw::abi::call<void>(0x025cf2b0u, this); }

bool ForestGiantNoticeSound::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c028u, 0x1048c024u, 0x100f9408u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bda4u, 0x1048bda8u, 0x100f93f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f93e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f93d8u>>(type);
}

BOTW_EXPORT(0x026217ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02621850, &ForestGiantNoticeSound::leave_);
BOTW_EXPORT(0x02621cd0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02621d0c, &aiPostLeave);
BOTW_EXPORT(0x02621dc0, &ForestGiantNoticeSound::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0262177c, (&constructAiZero<ForestGiantNoticeSound, 0x025cf150u, 0x100f944cu, 0x8u>));

} // namespace uking::ai
