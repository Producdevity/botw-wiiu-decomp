// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTurnIgnite.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TurnIgnite::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad60u, 0x1048ad5cu, 0x100b4f84u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a98cu, 0x1048a988u, 0x100b4f74u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100b4f64u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100b4f54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b4f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b4f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b4f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b4f14u>>(type);
}

bool TurnIgnite::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023fd8f0u, this, heap);
}
void TurnIgnite::leave_() { botw::abi::tail_call<void>(0x023fd984u, this); }

void TurnIgnite::loadParams_() {
    botw::abi::call<void>(0x023fd988u, this);
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TurnIgnite::isFinished() const {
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

BOTW_EXPORT(0x0243a880, &TurnIgnite::isFinished);
BOTW_EXPORT(0x0243a438, &TurnIgnite::loadParams_);
BOTW_EXPORT(0x02439d60, &TurnIgnite::init_);
BOTW_EXPORT(0x0243a434, &TurnIgnite::leave_);
BOTW_EXPORT(0x0243a8d0, &TurnIgnite::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
