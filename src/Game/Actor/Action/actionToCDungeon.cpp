// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionToCDungeon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ToCDungeon::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048acc4u, 0x1048acc8u, 0x100b2e54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487bbcu, 0x10487bc0u, 0x100b2e44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2e34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2e24u>>(type);
}

bool ToCDungeon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021399c4u, this, heap);
}
void ToCDungeon::calc_() { botw::abi::tail_call<void>(0x021399ecu, this); }
void ToCDungeon::leave_() { botw::abi::tail_call<void>(0x021399f0u, this); }
void ToCDungeon::loadParams_() { botw::abi::tail_call<void>(0x021399f4u, this); }

BOTW_EXPORT(0x0242c258, &ToCDungeon::init_);
BOTW_EXPORT(0x0242c4f8, &ToCDungeon::calc_);
BOTW_EXPORT(0x0242c4fc, &ToCDungeon::leave_);
BOTW_EXPORT(0x0242c500, &ToCDungeon::loadParams_);
BOTW_EXPORT(0x0242c204, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02139970u>);
BOTW_EXPORT(0x0242d160, &ToCDungeon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0242c1a0, &constructActionWithPad<ToCDungeon, 0x100b30e8u, 0x02139884u, 0x18u>);

} // namespace uking::action
