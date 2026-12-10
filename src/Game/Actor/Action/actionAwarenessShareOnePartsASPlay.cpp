// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAwarenessShareOnePartsASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool AwarenessShareOnePartsASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877c4u, 0x104877c8u, 0x1001f654u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x1001f604u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1001f5f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1001f5e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1001f5d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001f5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001f5b4u>>(type);
}

void AwarenessShareOnePartsASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void AwarenessShareOnePartsASPlay::calc_() { botw::abi::tail_call<void>(0x0234498cu, this); }

void AwarenessShareOnePartsASPlay::loadParams_() {
    botw::abi::call<void>(0x02344994u, this);
    getStaticParam(&mPartsKey_s, "PartsKey");
}

bool AwarenessShareOnePartsASPlay::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x020f7428, &AwarenessShareOnePartsASPlay::isFinished);
BOTW_EXPORT(0x020f7110, &AwarenessShareOnePartsASPlay::loadParams_);
BOTW_EXPORT(0x020f6f54, &AwarenessShareOnePartsASPlay::enter_);
BOTW_EXPORT(0x020f6f58, &AwarenessShareOnePartsASPlay::calc_);
BOTW_EXPORT(0x020f7478, &AwarenessShareOnePartsASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
