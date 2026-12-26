// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIsMorphEndASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool IsMorphEndASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896d8u, 0x104896dcu, 0x10072ae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x10072ad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10072ac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10072ab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10072aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072a88u>>(type);
}

void IsMorphEndASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void IsMorphEndASPlay::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }
void IsMorphEndASPlay::loadParams_() { botw::abi::tail_call<void>(0x02344994u, this); }

bool IsMorphEndASPlay::isFinished() const {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        return false;
    }
    void* ptr_2 = detail::readPtr(detail::globalPtr(val_1), 0x98);
    f32 fval_3 = detail::readField<f32>(ptr_2, 0x10);
    if (!(fval_3 < 1.0f)) {
        return ((1u & 0xffu)) != 0;
    }
    u8 val_4 = detail::readField<u8>(this, 0xb);
    if ((val_4 & 1u) != 0u) {
        if ((1u & 0xffu) != 0u) {
            return ((1u & 0xffu)) != 0;
        }
        return ((0u & 0xffu)) != 0;
    } else {
        u32 res_5 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_5 != 0) {
            if ((1u & 0xffu) != 0u) {
                return ((1u & 0xffu)) != 0;
            }
            return ((0u & 0xffu)) != 0;
        } else {
            if ((0u & 0xffu) != 0u) {
                return ((1u & 0xffu)) != 0;
            }
            return ((0u & 0xffu)) != 0;
        }
    }
}

void IsMorphEndASPlay::leave_() {
    botw::abi::call<void>(0x02344990u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0370ea10u, val_1);
}

BOTW_EXPORT(0x022ad888, &IsMorphEndASPlay::isFinished);
BOTW_EXPORT(0x022ad944, &IsMorphEndASPlay::leave_);
BOTW_EXPORT(0x022ad93c, &IsMorphEndASPlay::enter_);
BOTW_EXPORT(0x022ad940, &IsMorphEndASPlay::calc_);
BOTW_EXPORT(0x022ad984, &IsMorphEndASPlay::loadParams_);
BOTW_EXPORT(0x022ada5c, &IsMorphEndASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022ad7c8, &constructActionWithPad<IsMorphEndASPlay, 0x10072b04u, 0x02344874u, 0x14u>);

} // namespace uking::action
