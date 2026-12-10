#include "Game/Actor/Action/actionNPCArtistAnchorWait.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCArtistAnchorWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c88u, 0x10489c8cu, 0x10081becu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489c70u, 0x10489c74u, 0x10081bdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081bccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10081bbcu>>(type);
}

bool NPCArtistAnchorWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0230c0d8u, this, heap);
}
void NPCArtistAnchorWait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0230c168u, this, params);
}
void NPCArtistAnchorWait::calc_() { botw::abi::tail_call<void>(0x0230c508u, this); }
void NPCArtistAnchorWait::leave_() { botw::abi::tail_call<void>(0x0230c72cu, this); }
void NPCArtistAnchorWait::loadParams_() { botw::abi::tail_call<void>(0x0230c774u, this); }

BOTW_EXPORT(0x0230dac0, &NPCArtistAnchorWait::init_);
BOTW_EXPORT(0x0230dac4, &NPCArtistAnchorWait::enter_);
BOTW_EXPORT(0x0230dac8, &NPCArtistAnchorWait::calc_);
BOTW_EXPORT(0x0230dacc, &NPCArtistAnchorWait::leave_);
BOTW_EXPORT(0x0230dad0, &NPCArtistAnchorWait::loadParams_);
BOTW_EXPORT(0x0230da6c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0230c078u>);
BOTW_EXPORT(0x0230dd00, &NPCArtistAnchorWait::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0230da08,
            &constructActionWithPad<NPCArtistAnchorWait, 0x10081c1cu, 0x0230bf9cu, 0x60u>);

} // namespace uking::action
