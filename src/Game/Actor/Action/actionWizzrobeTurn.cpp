// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWizzrobeTurn.h"

#include "Game/Actor/Action/actionCommon.h"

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

void WizzrobeTurn::calc_() {
    botw::abi::call<void>(0x022a0ea0u, this);
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mSucEndWithASFinish_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

bool WizzrobeTurn::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x124);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0246c1e4, &WizzrobeTurn::calc_);
BOTW_EXPORT(0x0246c5a0, &WizzrobeTurn::isFinished);
BOTW_EXPORT(0x0246c1dc, &WizzrobeTurn::init_);
BOTW_EXPORT(0x0246c1e0, &WizzrobeTurn::enter_);
BOTW_EXPORT(0x0246c240, &WizzrobeTurn::leave_);
BOTW_EXPORT(0x0246c244, &WizzrobeTurn::loadParams_);

BOTW_EXPORT(0x0246c188, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a0d8cu>);
BOTW_EXPORT(0x0246c420, &WizzrobeTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0246c118, &constructActionWithPad<WizzrobeTurn, 0x100bdef8u, 0x022a0ce4u, 0x64u>);

} // namespace uking::action
