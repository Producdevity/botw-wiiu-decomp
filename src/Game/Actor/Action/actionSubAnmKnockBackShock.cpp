// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSubAnmKnockBackShock.h"

namespace uking::action {

bool SubAnmKnockBackShock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9f0u, 0x1048a9f4u, 0x100ab058u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048982cu, 0x10489830u, 0x100ab048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489824u, 0x10489828u, 0x100ab038u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab018u>>(type);
}

bool SubAnmKnockBackShock::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022c57a4u, this, heap);
}
void SubAnmKnockBackShock::calc_() { botw::abi::tail_call<void>(0x022c582cu, this); }

void SubAnmKnockBackShock::loadParams_() {
    botw::abi::call<void>(0x022c587cu, this);
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

BOTW_EXPORT(0x0240450c, &SubAnmKnockBackShock::loadParams_);
BOTW_EXPORT(0x02404420, &SubAnmKnockBackShock::init_);
BOTW_EXPORT(0x02404488, &SubAnmKnockBackShock::calc_);
BOTW_EXPORT(0x024043cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c5750u>);
BOTW_EXPORT(0x02404648, &SubAnmKnockBackShock::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
