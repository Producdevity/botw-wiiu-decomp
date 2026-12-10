// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmTimingBackWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnmTimingBackWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487590u, 0x10487594u, 0x10019c30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487588u, 0x1048758cu, 0x10019c20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487580u, 0x10487584u, 0x10019c10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487578u, 0x1048757cu, 0x10019c00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10019bf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019be0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019bd0u>>(type);
}

bool AnmTimingBackWalk::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0230b0c4u, this, heap);
}
void AnmTimingBackWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02100a58u, this, params);
}
void AnmTimingBackWalk::leave_() { botw::abi::tail_call<void>(0x0230b264u, this); }

void AnmTimingBackWalk::loadParams_() {
    botw::abi::call<void>(0x02100b60u, this);
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
}

BOTW_EXPORT(0x020d2678, &AnmTimingBackWalk::loadParams_);
BOTW_EXPORT(0x020d2568, &AnmTimingBackWalk::init_);
BOTW_EXPORT(0x020d256c, &AnmTimingBackWalk::enter_);
BOTW_EXPORT(0x020d2674, &AnmTimingBackWalk::leave_);
BOTW_EXPORT(0x020d2514, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02100a04u>);
BOTW_EXPORT(0x020d27e4, &AnmTimingBackWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020d24a4,
            &constructActionWithPad<AnmTimingBackWalk, 0x10019c6cu, 0x02100970u, 0x80u>);

} // namespace uking::action
