// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDummyDropTable.h"

namespace uking::action {

bool DummyDropTable::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd10u, 0x104925e0u, 0x10281a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fd0cu, 0x104925dcu, 0x10281a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10281a00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102819f0u>>(type);
}

void DummyDropTable::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x031142dcu, this, params);
}
void DummyDropTable::calc_() { botw::abi::tail_call<void>(0x03114450u, this); }
void DummyDropTable::leave_() { botw::abi::tail_call<void>(0x03114454u, this); }

void DummyDropTable::loadParams_() {
    botw::abi::call<void>(0x03114458u, this);
    getMapUnitParam(&mDropTable_m, "DropTable");
}

BOTW_EXPORT(0x031145ac, &DummyDropTable::loadParams_);
BOTW_EXPORT(0x031145a0, &DummyDropTable::enter_);
BOTW_EXPORT(0x031145a4, &DummyDropTable::calc_);
BOTW_EXPORT(0x031145a8, &DummyDropTable::leave_);
BOTW_EXPORT(0x03114544, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x031146e0, &DummyDropTable::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
