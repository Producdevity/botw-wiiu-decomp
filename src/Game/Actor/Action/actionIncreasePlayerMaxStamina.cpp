// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreasePlayerMaxStamina.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void IncreasePlayerMaxStamina::loadParams_() {
    getDynamicParam(&mValue_d, "Value");
    getDynamicParam(&mIsMoveCenter_d, "IsMoveCenter");
}

bool IncreasePlayerMaxStamina::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489688u, 0x1048968cu, 0x10072160u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10072150u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10072140u>>(type);
}

void IncreasePlayerMaxStamina::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* pMgrSlot = reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x10463f38u));
    auto* mgr = detail::ptrOf(*pMgrSlot);
    if (!mgr) {
        detail::setFailed(this);
        return;
    }
    const s32 val = static_cast<s32>(*detail::ptrOf(mValue_d));
    const u8 isMoveCenter = *reinterpret_cast<const u8*>(detail::ptrOf(mIsMoveCenter_d));
    const f32 curMax = botw::abi::call<f32>(0x02d49e4cu, mgr);
    const s32 newMaxInt = static_cast<s32>(curMax) + val * 200;
    botw::abi::call<void>(0x02d49dfcu, detail::ptrOf(*pMgrSlot), static_cast<f32>(newMaxInt));
    if (auto* player = botw::abi::call<void*>(0x02d497c4u, detail::ptrOf(*pMgrSlot))) {
        if (auto* sub = detail::vcallAt<void*>(player, 0xe8, 0x40c)) {
            detail::vcallAt<void>(sub, 0x00, 0x11c);
        }
    }
    auto* mgr2 = detail::ptrOf(*pMgrSlot);
    const f32 maxStam = botw::abi::call<f32>(0x02d49e9cu, mgr2);
    botw::abi::call<void>(0x02d49d70u, mgr2, maxStam);
    botw::abi::call<void>(0x02b78618u, static_cast<u32>((static_cast<u32>(val) >> 31) ^ 1u),
                          static_cast<u32>(isMoveCenter));
    const f32 maxStam2 = botw::abi::call<f32>(0x02d49e9cu, detail::ptrOf(*pMgrSlot));
    const f32 curStam = botw::abi::call<f32>(0x02d49dc0u, detail::ptrOf(*pMgrSlot));
    botw::abi::call<void>(0x03078940u, curStam, maxStam2, 2000.0f);
}

void IncreasePlayerMaxStamina::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x02b7865cu, res_2);
    if (res_3 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x022aa594, &IncreasePlayerMaxStamina::enter_);
BOTW_EXPORT(0x022aa704, &IncreasePlayerMaxStamina::calc_);
BOTW_EXPORT(0x022aa4c8, &constructAction<IncreasePlayerMaxStamina, 0x100721a8u>);
BOTW_EXPORT(0x022aa538, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022aa778, &IncreasePlayerMaxStamina::loadParams_);
BOTW_EXPORT(0x022ab054, &IncreasePlayerMaxStamina::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
