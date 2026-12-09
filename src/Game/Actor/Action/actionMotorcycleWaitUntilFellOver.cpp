// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMotorcycleWaitUntilFellOver.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MotorcycleWaitUntilFellOver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048709cu, 0x104870a0u, 0x1000ffe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048708cu, 0x10487090u, 0x1000ffd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000ffc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000ffb0u>>(type);
}

bool MotorcycleWaitUntilFellOver::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0208640cu, this, heap);
}
void MotorcycleWaitUntilFellOver::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02086414u, this, params);
}
void MotorcycleWaitUntilFellOver::leave_() { botw::abi::tail_call<void>(0x020865a0u, this); }
void MotorcycleWaitUntilFellOver::loadParams_() { botw::abi::tail_call<void>(0x020865a4u, this); }

BOTW_EXPORT(0x02086be0, &MotorcycleWaitUntilFellOver::init_);
BOTW_EXPORT(0x02086be4, &MotorcycleWaitUntilFellOver::enter_);
BOTW_EXPORT(0x02086c94, &MotorcycleWaitUntilFellOver::leave_);
BOTW_EXPORT(0x02086c98, &MotorcycleWaitUntilFellOver::loadParams_);
BOTW_EXPORT(0x02086b8c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020863b8u>);
BOTW_EXPORT(0x02086d90, &MotorcycleWaitUntilFellOver::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02086b28,
            &constructActionWithPad<MotorcycleWaitUntilFellOver, 0x10010028u, 0x02086354u, 0x0u>);

} // namespace uking::action
