// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WizzrobeTurn::loadParams_() {
    botw::abi::call<void>(0x022a0ee4u, this); // base::loadParams_
    getStaticParam(&mIsWaitASFinish_s, "IsWaitASFinish");
    getStaticParam(&mSucEndWithASFinish_s, "SucEndWithASFinish");
}

bool WizzrobeTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b04cu, 0x1048b048u, 0x100bdeb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104895f4u, 0x104895f0u, 0x100bdea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489210u, 0x1048920cu, 0x100bde90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100bde80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bde70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bde60u>>(type);
}

bool WizzrobeTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022a0df4u, this, heap);
}
void WizzrobeTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022a0dfcu, this, params);
}
void WizzrobeTurn::leave_() { botw::abi::tail_call<void>(0x022a0ea4u, this); }

BOTW_EXPORT(0x0246c1dc, &WizzrobeTurn::init_);
BOTW_EXPORT(0x0246c1e0, &WizzrobeTurn::enter_);
BOTW_EXPORT(0x0246c240, &WizzrobeTurn::leave_);
BOTW_EXPORT(0x0246c244, &WizzrobeTurn::loadParams_);

BOTW_EXPORT(0x0246c188, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a0d8cu>);
BOTW_EXPORT(0x0246c420, &WizzrobeTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0246c118, &constructActionWithPad<WizzrobeTurn, 0x100bdef8u, 0x022a0ce4u, 0x64u>);

} // namespace uking::action
