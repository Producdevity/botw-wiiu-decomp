// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseMoveToSafePos.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseMoveToSafePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489448u, 0x1048944cu, 0x1006c82cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x1006c79cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006c78cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006c77cu>>(type);
}

bool HorseMoveToSafePos::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032ca8b0u, this, heap);
}

void HorseMoveToSafePos::loadParams_() {
    botw::abi::call<void>(0x032cbc04u, this); // uking::action::AnimalMoveGuidedBase::loadParams_
    getStaticParam(&mSearchRadius_s, "SearchRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getStaticParam(&mResolvePenetrationRadiusScale_s, "ResolvePenetrationRadiusScale");
    getStaticParam(&mResolvePenetrationSearchRadius_s, "ResolvePenetrationSearchRadius");
    getStaticParam(&mSetEndIfCurrentFaceIsSafe_s, "SetEndIfCurrentFaceIsSafe");
}

void HorseMoveToSafePos::leave_() {
    botw::abi::call<void>(0x032cbc00u, this);
    u8 val_1 = detail::readField<u8>(this, 0x58);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(this, 0x54);
        if (val_2 == 0) {
            return;
        }
        auto* gval_3 = detail::readGlobalPtr(0x1046fe50u);
        botw::abi::call<void>(0x03479bc8u, gval_3, val_2);
        detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
        return;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x16c);
        if (res_4 == 0) {
            detail::writeField<u8>(this, 0x58, static_cast<u8>(0u));
            u32 val_5 = detail::readField<u32>(this, 0x54);
            if (val_5 == 0) {
                return;
            }
            auto* gval_6 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_6, val_5);
            detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
            return;
        } else {
            botw::abi::call<void>(0x034666c4u, res_4);
            detail::writeField<u8>(this, 0x58, static_cast<u8>(0u));
            u32 val_7 = detail::readField<u32>(this, 0x54);
            if (val_7 == 0) {
                return;
            }
            auto* gval_8 = detail::readGlobalPtr(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_8, val_7);
            detail::writeField<u32>(this, 0x54, static_cast<u32>(0u));
            return;
        }
    }
}

BOTW_EXPORT(0x022851ac, &HorseMoveToSafePos::leave_);
BOTW_EXPORT(0x022854c4, &HorseMoveToSafePos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02284858, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022848ac, &HorseMoveToSafePos::init_);
BOTW_EXPORT(0x02285230, &HorseMoveToSafePos::loadParams_);

} // namespace uking::action
