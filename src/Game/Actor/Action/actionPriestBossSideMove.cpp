// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossSideMove.h"

namespace uking::action {

bool PriestBossSideMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487168u, 0x10487164u, 0x10011788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x10011778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10011768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011748u>>(type);
}

void PriestBossSideMove::calc_() { botw::abi::tail_call<void>(0x022f90a4u, this); }
void PriestBossSideMove::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }

void PriestBossSideMove::loadParams_() {
    botw::abi::call<void>(0x022f9758u, this);
    getStaticParam(&mRotDir_s, "RotDir");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x020904f8, &PriestBossSideMove::loadParams_);
BOTW_EXPORT(0x020904f0, &PriestBossSideMove::calc_);
BOTW_EXPORT(0x020904f4, &PriestBossSideMove::leave_);
BOTW_EXPORT(0x02090744, &PriestBossSideMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
