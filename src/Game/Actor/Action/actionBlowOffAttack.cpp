// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBlowOffAttack.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void BlowOffAttack::destroy(BlowOffAttack* self, u32 flags) {
    if (!self)
        return;

    void* cb = detail::readPtr(self, 0x58);
    detail::writeField<u32>(self, 0x60, 0x10026914u);
    if (cb != nullptr)
        detail::vcallAt<void>(cb, 0x1c, 0x64, detail::fieldPtr(self, 0x50));

    botw::abi::call<void>(0x024020ccu, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool BlowOffAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a50u, 0x10487a54u, 0x1002694cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048774cu, 0x10487750u, 0x1002693cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487744u, 0x10487748u, 0x10026904u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100268f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100268e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100268d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100268c4u>>(type);
}

bool BlowOffAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02402120u, this, heap);
}
void BlowOffAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x020f2a04u, this, params);
}
void BlowOffAttack::calc_() { botw::abi::tail_call<void>(0x020f2a8cu, this); }
void BlowOffAttack::leave_() { botw::abi::tail_call<void>(0x020f2adcu, this); }
void BlowOffAttack::loadParams_() { botw::abi::tail_call<void>(0x020f2b3cu, this); }

BOTW_EXPORT(0x0211c980, &BlowOffAttack::destroy);
BOTW_EXPORT(0x0211ca14, &BlowOffAttack::init_);
BOTW_EXPORT(0x0211ca18, &BlowOffAttack::enter_);
BOTW_EXPORT(0x0211ca1c, &BlowOffAttack::calc_);
BOTW_EXPORT(0x0211ca20, &BlowOffAttack::leave_);
BOTW_EXPORT(0x0211ca24, &BlowOffAttack::loadParams_);
BOTW_EXPORT(0x0211cadc, &BlowOffAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0211c91c, &constructActionWithPad<BlowOffAttack, 0x1002695cu, 0x020f2964u, 0x5cu>);

} // namespace uking::action
