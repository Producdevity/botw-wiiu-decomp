// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStartHeartDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool StartHeartDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a948u, 0x1048a94cu, 0x100a8e7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8e6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8e5cu>>(type);
}

void StartHeartDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
}

void StartHeartDemo::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u8 val_3 = detail::readField<u8>(this, 0x10);
    if (val_3 == 0) {
        botw::abi::call<void>(0x030725e8u, 1u);
        botw::abi::call<void>(0x03072588u);
        detail::writeField<u8>(this, 0x10, static_cast<u8>(1u));
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x03072538u, res_2);
        if (res_4 != 0) {
            return;
        }
        detail::setFinished(this);
        return;
    }
}

BOTW_EXPORT(0x023f7efc, &StartHeartDemo::enter_);
BOTW_EXPORT(0x023f7f08, &StartHeartDemo::calc_);
BOTW_EXPORT(0x023f7ea0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f8268, &StartHeartDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
