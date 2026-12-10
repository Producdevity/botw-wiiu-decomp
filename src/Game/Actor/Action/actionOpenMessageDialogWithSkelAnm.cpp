// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenMessageDialogWithSkelAnm.h"

namespace uking::action {

bool OpenMessageDialogWithSkelAnm::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a034u, 0x1048a038u, 0x1008cd9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a01cu, 0x1048a020u, 0x1008cd8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008cd7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008cd6cu>>(type);
}

bool OpenMessageDialogWithSkelAnm::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0234ff70u, this, heap);
}
void OpenMessageDialogWithSkelAnm::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0234ff78u, this, params);
}
void OpenMessageDialogWithSkelAnm::calc_() { botw::abi::tail_call<void>(0x02350390u, this); }
void OpenMessageDialogWithSkelAnm::leave_() { botw::abi::tail_call<void>(0x02351034u, this); }

void OpenMessageDialogWithSkelAnm::loadParams_() {
    botw::abi::call<void>(0x02351094u, this);
    getDynamicParam(&mAnimName_d, "AnimName");
}

BOTW_EXPORT(0x0235398c, &OpenMessageDialogWithSkelAnm::loadParams_);
BOTW_EXPORT(0x0235397c, &OpenMessageDialogWithSkelAnm::init_);
BOTW_EXPORT(0x02353980, &OpenMessageDialogWithSkelAnm::enter_);
BOTW_EXPORT(0x02353984, &OpenMessageDialogWithSkelAnm::calc_);
BOTW_EXPORT(0x02353988, &OpenMessageDialogWithSkelAnm::leave_);
BOTW_EXPORT(0x02353928, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0234ff10u>);
BOTW_EXPORT(0x02353e10, &OpenMessageDialogWithSkelAnm::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
