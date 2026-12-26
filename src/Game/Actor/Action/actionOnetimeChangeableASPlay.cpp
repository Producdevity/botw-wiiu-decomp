// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnetimeChangeableASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OnetimeChangeableASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f7cu, 0x10489f80u, 0x1008a504u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1008a4f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1008a4e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1008a4d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008a4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008a4b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008a4a4u>>(type);
}

void OnetimeChangeableASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void OnetimeChangeableASPlay::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }
void OnetimeChangeableASPlay::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }
void OnetimeChangeableASPlay::loadParams_() { botw::abi::tail_call<void>(0x02344994u, this); }

bool OnetimeChangeableASPlay::isFinished() const {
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

BOTW_EXPORT(0x02343ba0, &OnetimeChangeableASPlay::isFinished);
BOTW_EXPORT(0x02343b08, &OnetimeChangeableASPlay::enter_);
BOTW_EXPORT(0x02343b0c, &OnetimeChangeableASPlay::calc_);
BOTW_EXPORT(0x02343b10, &OnetimeChangeableASPlay::leave_);
BOTW_EXPORT(0x02343b14, &OnetimeChangeableASPlay::loadParams_);
BOTW_EXPORT(0x02343bf0, &OnetimeChangeableASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02343a40,
            &constructActionWithPad<OnetimeChangeableASPlay, 0x1008a514u, 0x02344874u, 0x14u>);

} // namespace uking::action
