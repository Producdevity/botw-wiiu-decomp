// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreasePlayerMaxHeart.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void IncreasePlayerMaxHeart::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mIsMoveCenter_d, "IsMoveCenter");
}

bool IncreasePlayerMaxHeart::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489680u, 0x10489684u, 0x10072000u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071fe0u>>(type);
}

void IncreasePlayerMaxHeart::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 val_3 = detail::readField<u32>(this, 0x18);
    if (val_3 < 1u) {
        botw::abi::call<void>(0x030725e8u, 1u);
        detail::writeField<u32>(this, 0x18, static_cast<u32>(1u));
        return;
    }
    if (val_3 == 1u) {
        botw::abi::call<void>(0x03072588u, res_2);
        detail::writeField<u32>(this, 0x18, static_cast<u32>(2u));
        return;
    }
    if (val_3 < 3u) {
        u32 res_4 = botw::abi::call<u32>(0x03072538u, res_2);
        if (res_4 != 0) {
            return;
        }
        detail::setFinished(this);
        detail::writeField<u32>(this, 0x18, static_cast<u32>(3u));
        return;
    } else {
        if (val_3 == 3u) {
            return;
        }
        detail::setFailed(this);
        return;
    }
}

BOTW_EXPORT(0x022a9a48, &IncreasePlayerMaxHeart::calc_);
BOTW_EXPORT(0x022a98a4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a9b30, &IncreasePlayerMaxHeart::loadParams_);
BOTW_EXPORT(0x022aa40c, &IncreasePlayerMaxHeart::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
