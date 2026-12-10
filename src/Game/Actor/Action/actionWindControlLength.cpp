// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindControlLength.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WindControlLength::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871d8u, 0x104871dcu, 0x100129a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104871d0u, 0x104871d4u, 0x10012998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012988u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10012978u>>(type);
}

bool WindControlLength::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0246822cu, this, heap);
}
void WindControlLength::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02468350u, this, params);
}
void WindControlLength::calc_() { botw::abi::tail_call<void>(0x0246841cu, this); }
void WindControlLength::leave_() { botw::abi::tail_call<void>(0x024688f0u, this); }

void WindControlLength::loadParams_() {
    botw::abi::call<void>(0x0246893cu, this);
    getMapUnitParam(&mWindLength_m, "WindLength");
}

BOTW_EXPORT(0x02093ea8, &WindControlLength::loadParams_);
BOTW_EXPORT(0x02093e98, &WindControlLength::init_);
BOTW_EXPORT(0x02093e9c, &WindControlLength::enter_);
BOTW_EXPORT(0x02093ea0, &WindControlLength::calc_);
BOTW_EXPORT(0x02093ea4, &WindControlLength::leave_);
BOTW_EXPORT(0x02093ff4, &WindControlLength::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02093db0,
            &constructActionWithPad<WindControlLength, 0x100129ccu, 0x0246812cu, 0x108u>);

} // namespace uking::action
