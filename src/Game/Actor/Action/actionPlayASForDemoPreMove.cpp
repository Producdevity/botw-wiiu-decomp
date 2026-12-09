// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayASForDemoPreMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayASForDemoPreMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a084u, 0x1048a088u, 0x1008dd24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x1008dd14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008dd04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008dcf4u>>(type);
}

bool PlayASForDemoPreMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02357a88u, this, heap);
}
void PlayASForDemoPreMove::leave_() { botw::abi::tail_call<void>(0x02358b30u, this); }
void PlayASForDemoPreMove::loadParams_() { botw::abi::tail_call<void>(0x02358bdcu, this); }

BOTW_EXPORT(0x02359fe4, &PlayASForDemoPreMove::init_);
BOTW_EXPORT(0x0235a214, &PlayASForDemoPreMove::leave_);
BOTW_EXPORT(0x0235a218, &PlayASForDemoPreMove::loadParams_);
BOTW_EXPORT(0x02359f90, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x0235a318, &PlayASForDemoPreMove::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02359f2c,
            &constructActionWithPad<PlayASForDemoPreMove, 0x1008dd40u, 0x02357934u, 0x68u>);

} // namespace uking::action
