// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPointCheck.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

ForkGanonBeastWeakPointCheck*
ForkGanonBeastWeakPointCheck::construct(ForkGanonBeastWeakPointCheck* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<ForkGanonBeastWeakPointCheck*>(detail::allocObject(0x108u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x10053c10u);

    for (s32 off = 0x10; off <= 0x30; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x34, 0x10053950u);
    detail::writeField<u32>(self, 0x38, 0u);
    detail::writeGuestPtr(self, 0x3c, 0x10053950u);
    detail::writeField<u32>(self, 0x40, 0u);

    detail::writeGuestPtr(self, 0x44, 0x10053a20u);
    botw::abi::call<void>(0x0200c00cu, detail::fieldPtr(self, 0x48), 4u, 20u, 0x0220b9f0u);

    const u32 f_val = detail::readGlobal<u32>(0x10053a80u);
    detail::writeGuestPtr(self, 0x98, 0x100539a0u);
    detail::writeField<u32>(self, 0x9c, f_val);

    const u32 self_addr = detail::guestAddrOf(self);
    for (s32 off = 0xa0; off <= 0xac; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0xb0, 0x10053bc0u);
    detail::writeField<u32>(self, 0xb4, self_addr);
    detail::writeField<u32>(self, 0xb8, 0u);

    for (s32 off = 0xbc; off <= 0xc8; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0xcc, 0x10053be8u);
    detail::writeField<u32>(self, 0xd0, self_addr);
    detail::writeField<u32>(self, 0xd4, 0x12u);

    for (s32 off = 0xd8; off <= 0xe4; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0xe8, 0x10053b98u);

    for (s32 off = 0xec; off <= 0xf8; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeField<u32>(self, 0xfc, f_val);
    detail::writeField<u32>(self, 0x100, f_val);
    detail::writeField<u8>(self, 0x104, 0u);
    detail::writeField<u8>(self, 0x105, 0u);
    return self;
}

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

bool ForkGanonBeastWeakPointCheck::init_(sead::Heap* heap) {
    constexpr u32 kKillLog = 0x10053a50u;
    constexpr u32 kFadeLog = 0x10053a68u;
    constexpr u32 kAllWeakPoints = 0x23fff;
    (void)heap;
    mAliveFlag.mValue = kAllWeakPoints;
    mActiveFlag.mValue = 0;
    detail::writePtr(detail::ptrOf(mWeakPointActiveFlag_a), 0, &mActiveFlag);
    detail::writePtr(detail::ptrOf(mWeakPointAliveFlag_a), 0, &mAliveFlag);
    detail::writePtr(detail::ptrOf(mGanonBeastWeakPointXLinkHandle_a), 0, &mEffects);
    for (auto& effect : mEffects.mValue) {
        if (effect.mWeakPointIdx < 0)
            continue;
        effect.mWeakPointIdx = -1;
        effect.mEffect.kill(kKillLog);
        effect.mSound.fade(kFadeLog);
    }
    detail::writePtr(detail::ptrOf(mWeakPointCounter_a), 0, &mCounter);
    mCounter.mValue = 0.0f;
    return true;
}

BOTW_EXPORT(0x02209934, &ForkGanonBeastWeakPointCheck::construct);
BOTW_EXPORT(0x02209f94, &ForkGanonBeastWeakPointCheck::enter_);
BOTW_EXPORT(0x0220afc8, &ForkGanonBeastWeakPointCheck::leave_);
BOTW_EXPORT(0x0220bccc, &ForkGanonBeastWeakPointCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0220b020, &ForkGanonBeastWeakPointCheck::loadParams_);
BOTW_EXPORT(0x02209e24, &ForkGanonBeastWeakPointCheck::init_);

} // namespace uking::action
