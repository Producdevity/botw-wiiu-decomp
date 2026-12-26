// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantPunchAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GiantPunchAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489158u, 0x1048915cu, 0x10065114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489118u, 0x1048911cu, 0x10065104u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100650f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100650e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100650d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100650c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100650b4u>>(type);
}

bool GiantPunchAttack::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02367be0u, this, heap);
}
void GiantPunchAttack::leave_() { botw::abi::tail_call<void>(0x02367fdcu, this); }

void GiantPunchAttack::loadParams_() {
    botw::abi::call<void>(0x0236801cu, this);
    getStaticParam(&mCoBodyName_s, "CoBodyName");
}

void GiantPunchAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02367be8u, this);
    detail::writeField<u8>(this, 0x74, static_cast<u8>(0u));
}

void GiantPunchAttack::calc_() {
    botw::abi::call<void>(0x02367f38u, this);
    detail::vcallAt<void>(this, 0xc, 0x104);
}

bool GiantPunchAttack::isFinished() const {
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

BOTW_EXPORT(0x0225efc0, &GiantPunchAttack::enter_);
BOTW_EXPORT(0x0225eff4, &GiantPunchAttack::calc_);
BOTW_EXPORT(0x0225f1f8, &GiantPunchAttack::isFinished);
BOTW_EXPORT(0x0225f038, &GiantPunchAttack::loadParams_);
BOTW_EXPORT(0x0225efbc, &GiantPunchAttack::init_);
BOTW_EXPORT(0x0225f034, &GiantPunchAttack::leave_);
BOTW_EXPORT(0x0225ef68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02367b30u>);
BOTW_EXPORT(0x0225f248, &GiantPunchAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
