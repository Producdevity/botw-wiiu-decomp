// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAngry.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Angry::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873a4u, 0x104873a8u, 0x10016ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10016cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10016cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10016cb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016ca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016c90u>>(type);
}

void Angry::calc_() { botw::abi::tail_call<void>(0x0234565cu, this); }
void Angry::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }
void Angry::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

void Angry::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10016cf4u), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x02345624u, this);
}

bool Angry::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x020c105c, &Angry::enter_);
BOTW_EXPORT(0x020c1150, &Angry::isFinished);
BOTW_EXPORT(0x020c10bc, &Angry::calc_);
BOTW_EXPORT(0x020c10c0, &Angry::leave_);
BOTW_EXPORT(0x020c10c4, &Angry::loadParams_);
BOTW_EXPORT(0x020c11a0, &Angry::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020c1328, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x020c0ff0, &constructActionWithPad<Angry, 0x10016cfcu, 0x023455c0u, 0x8u>);

} // namespace uking::action
