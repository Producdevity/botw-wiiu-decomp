// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeaponRootAI.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using WeaponType = sead::RuntimeTypeInfo::TypeNode<0x10486348u, 0x104864bcu, 0x1029ded8u>;

struct WeaponRootActorView {
    BOTW_PAD(0x00, 0x388);
    gptr<void> mField388{};
};
BOTW_CHECK_OFFSET(WeaponRootActorView, mField388, 0x388);

struct WeaponChemView {
    BOTW_PAD(0x00, 0x08);
    be<u32> mFlags08{};
    BOTW_PAD(0x0c, 0x7c);
    u8 mState88{};
};
BOTW_CHECK_OFFSET(WeaponChemView, mFlags08, 0x08);
BOTW_CHECK_OFFSET(WeaponChemView, mState88, 0x88);

} // namespace

WeaponRootAI* WeaponRootAI::construct(WeaponRootAI* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<WeaponRootAI*>(kOperatorNew, 0xa8u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1029e0e4u);

    const be<u32> val_dee8 = botw::global_at<be<u32>, 0x1029dee8u>();
    const be<u32> val_deec = botw::global_at<be<u32>, 0x1029deecu>();

    fieldAt<u8>(self, 0x20u) = 0u;
    fieldAt<u8>(self, 0x21u) = 0u;
    fieldAt<be<u32>>(self, 0x24u) = 1u;

    for (u32 off = 0x28u; off <= 0x58u; off += 12u) {
        fieldAt<be<u32>>(self, off) = val_dee8;
        fieldAt<be<u32>>(self, off + 4u) = val_dee8;
        fieldAt<be<u32>>(self, off + 8u) = val_deec;
    }

    for (u32 off = 0x64u; off <= 0x74u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    for (u32 off = 0x78u; off <= 0x7cu; ++off)
        fieldAt<u8>(self, off) = 0u;

    fieldAt<be<u32>>(self, 0x80u) = val_dee8;
    fieldAt<be<u32>>(self, 0x84u) = val_dee8;
    fieldAt<be<u32>>(self, 0x88u) = val_dee8;
    fieldAt<be<u32>>(self, 0x8cu) = val_dee8;
    fieldAt<be<u32>>(self, 0x90u) = val_dee8;
    fieldAt<u8>(self, 0x94u) = 0u;
    fieldAt<u8>(self, 0x95u) = 1u;

    botw::abi::call<void>(0x04211384u, reinterpret_cast<u8*>(self) + 0x98u, 0x10u);
    for (u32 off = 0x98u; off <= 0xa4u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

void WeaponRootAI::calc_() {
    if (mFlag94 != 0u) {
        if (void* wpn = dynamicCast<WeaponType>(rawPtr(mActor), 0xe8u)) {
            virtualCall<void>(wpn, 0xe8u, 219);
            return;
        }
    }

    auto* actorView = reinterpret_cast<WeaponRootActorView*>(rawPtr(mActor));
    if (void* obj = rawPtr(actorView->mField388)) {
        void* sub = virtualCall<void*>(obj, 0x04u, 7);
        virtualCall<void>(sub, 0x00u, 8, 1, 0.0f);
    }

    botw::abi::call<void>(0x0327c454u, this);

    if (vcallSelf<s32, 0x14cu>(this) != 0) {
        vcallSelf<void, 0x15cu>(this);
        if (auto* chem = virtualCall<WeaponChemView*>(rawPtr(mActor), 0xe8u, 96))
            chem->mFlags08 = static_cast<u32>(chem->mFlags08) | 0x20u;
    } else if (vcallSelf<s32, 0x154u>(this) != 0) {
        vcallSelf<void, 0x164u>(this);
        if (auto* chem = virtualCall<WeaponChemView*>(rawPtr(mActor), 0xe8u, 96))
            chem->mFlags08 = static_cast<u32>(chem->mFlags08) & ~0x20u;
    }

    botw::GuestLocal<sead::SafeString> kEquip(sead::SafeString::fromGuestAddr(0x1029de90u));
    if (botw::abi::call<s32>(0x037b82e8u, this, kEquip.ptr()) == 0)
        return;

    void* wpn = dynamicCast<WeaponType>(rawPtr(mActor), 0xe8u);
    if (!wpn)
        return;
    if (virtualCall<s32>(wpn, 0xe8u, 152) == 0)
        return;
    if (virtualCall<s32>(wpn, 0xe8u, 225) == 0)
        return;
    if (auto* chem = virtualCall<WeaponChemView*>(wpn, 0xe8u, 96)) {
        if (chem->mState88 == 2u)
            botw::abi::call<void>(0x03195b04u, chem);
    }
}

void WeaponRootAI::loadParams_() {
    getStaticParam(&mBlinkFrame_s, "BlinkFrame");
    getStaticParam(&mFallOutSpeed_s, "FallOutSpeed");
    getStaticParam(&mLandNoiseLevel_s, "LandNoiseLevel");
    getMapUnitParam(&mIsFixedPlace_m, "IsFixedPlace");
    getMapUnitParam(&mIsEmitLandNoise_m, "IsEmitLandNoise");
}

bool WeaponRootAI::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b520u, 0x1048b524u, 0x1029deb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1029dea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029de98u>>(type);
}

bool WeaponRootAI::isChangeable() const { return true; }

BOTW_EXPORT(0x0327a614, &WeaponRootAI::construct);
BOTW_EXPORT(0x0327d5ac, &WeaponRootAI::calc_);
BOTW_EXPORT(0x0327d848, &WeaponRootAI::loadParams_);

BOTW_EXPORT(0x0327a840, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0327e65c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0327e698, &aiPostLeave);
BOTW_EXPORT(0x0327e6a4, &WeaponRootAI::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02504b28, &WeaponRootAI::isChangeable);

} // namespace uking::ai
