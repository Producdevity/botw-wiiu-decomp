// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPointCheck.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkGanonBeastWeakPointCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b3cu, 0x10488b38u, 0x100539d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053880u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053870u>>(type);
}

void ForkGanonBeastWeakPointCheck::loadParams_() {
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mLastWeakCounter_s, "LastWeakCounter");
    getStaticParam(&mLastWeakSlowEndSafeTime_s, "LastWeakSlowEndSafeTime");
    getAITreeVariable(&mLastDamageWeakPointIdx_a, "LastDamageWeakPointIdx");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
    getAITreeVariable(&mWeakPointAliveFlag_a, "WeakPointAliveFlag");
    getAITreeVariable(&mGanonBeastWeakPointXLinkHandle_a, "GanonBeastWeakPointXLinkHandle");
    getAITreeVariable(&mWeakPointCounter_a, "WeakPointCounter");
}

void ForkGanonBeastWeakPointCheck::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsWeakPointAppearMode_a), 0x0);
    detail::writeField<u8>(this, 0x104, static_cast<u8>(val_1));
    u32 res_2 = botw::abi::call<u32>(0x030ea2f4u, this);
    if (res_2 == 0) {
        u32 val_3 = detail::readField<u32>(this, 0xe0);
        if (val_3 != 0) {
            u32 val_4 = detail::readField<u32>(this, 0xc4);
            if (val_4 != 0) {
                detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
                detail::writeField<f32>(this, 0xfc, 0.0f);
                detail::writeField<f32>(this, 0x100, 0.0f);
                return;
            }
            botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 5u,
                                  detail::fieldPtr(this, 0xbc));
            detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
            detail::writeField<f32>(this, 0xfc, 0.0f);
            detail::writeField<f32>(this, 0x100, 0.0f);
            return;
        } else {
            botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 0u,
                                  detail::fieldPtr(this, 0xd8));
            u32 val_5 = detail::readField<u32>(this, 0xc4);
            if (val_5 != 0) {
                detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
                detail::writeField<f32>(this, 0xfc, 0.0f);
                detail::writeField<f32>(this, 0x100, 0.0f);
                return;
            }
            botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 5u,
                                  detail::fieldPtr(this, 0xbc));
            detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
            detail::writeField<f32>(this, 0xfc, 0.0f);
            detail::writeField<f32>(this, 0x100, 0.0f);
            return;
        }
    } else {
        botw::abi::call<void>(0x02b2b15cu, detail::ptrOf(mActor), 0u);
        u32 val_6 = detail::readField<u32>(this, 0xe0);
        if (val_6 != 0) {
            u32 val_7 = detail::readField<u32>(this, 0xc4);
            if (val_7 != 0) {
                detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
                detail::writeField<f32>(this, 0xfc, 0.0f);
                detail::writeField<f32>(this, 0x100, 0.0f);
                return;
            }
            botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 5u,
                                  detail::fieldPtr(this, 0xbc));
            detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
            detail::writeField<f32>(this, 0xfc, 0.0f);
            detail::writeField<f32>(this, 0x100, 0.0f);
            return;
        } else {
            botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 0u,
                                  detail::fieldPtr(this, 0xd8));
            u32 val_8 = detail::readField<u32>(this, 0xc4);
            if (val_8 != 0) {
                detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
                detail::writeField<f32>(this, 0xfc, 0.0f);
                detail::writeField<f32>(this, 0x100, 0.0f);
                return;
            }
            botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 5u,
                                  detail::fieldPtr(this, 0xbc));
            detail::writeField<u8>(this, 0x105, static_cast<u8>(0u));
            detail::writeField<f32>(this, 0xfc, 0.0f);
            detail::writeField<f32>(this, 0x100, 0.0f);
            return;
        }
    }
}

void ForkGanonBeastWeakPointCheck::leave_() {
    u32 val_1 = detail::readField<u32>(this, 0xe0);
    if (val_1 == 0) {
        u32 val_2 = detail::readField<u32>(this, 0xc4);
        if (val_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0xbc));
        return;
    } else {
        botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0xd8));
        u32 val_3 = detail::readField<u32>(this, 0xc4);
        if (val_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0xbc));
        return;
    }
}

BOTW_EXPORT(0x02209f94, &ForkGanonBeastWeakPointCheck::enter_);
BOTW_EXPORT(0x0220afc8, &ForkGanonBeastWeakPointCheck::leave_);
BOTW_EXPORT(0x0220bccc, &ForkGanonBeastWeakPointCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220b020, &ForkGanonBeastWeakPointCheck::loadParams_);

} // namespace uking::action
