// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNoAtTackleMove.h"

namespace uking::action {

bool NoAtTackleMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c38u, 0x10489c3cu, 0x10080dbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489c30u, 0x10489c34u, 0x10080dacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10080d9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10080d8cu>>(type);
}

bool NoAtTackleMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0241bd34u, this, heap);
}
void NoAtTackleMove::calc_() { botw::abi::tail_call<void>(0x0241be5cu, this); }
void NoAtTackleMove::leave_() { botw::abi::tail_call<void>(0x0241c470u, this); }

void NoAtTackleMove::loadParams_() {
    botw::abi::call<void>(0x0241c474u, this);
    getStaticParam(&mAS_s, "AS");
}

BOTW_EXPORT(0x0230a0a8, &NoAtTackleMove::loadParams_);
BOTW_EXPORT(0x0230a030, &NoAtTackleMove::init_);
BOTW_EXPORT(0x0230a0a0, &NoAtTackleMove::calc_);
BOTW_EXPORT(0x0230a0a4, &NoAtTackleMove::leave_);
BOTW_EXPORT(0x02309fdc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0241bce0u>);
BOTW_EXPORT(0x0230a1b4, &NoAtTackleMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
