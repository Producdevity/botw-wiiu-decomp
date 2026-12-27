// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWeaponRootAI.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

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

void WeaponRootAI::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    fieldAt<u8>(this, 0x78u) = 0u;
    fieldAt<u8>(this, 0x7cu) = 0u;
    mFlag94 = 0u;
    fieldAt<u8>(this, 0x7bu) = 0u;
    fieldAt<u8>(this, 0x79u) = 0u;

    u32 res_df84 = 0u;
    if (fieldAt<u8>(this, 0x95u) != 0u) {
        botw::GuestLocal<sead::SafeString> key_df84(sead::SafeString::fromGuestAddr(0x1029df84u));
        res_df84 = botw::abi::call<u32>(0x0339f5c8u, rawPtr(mActor), key_df84.ptr(), 0u);
        fieldAt<u8>(this, 0x95u) = 0u;
    }

    fieldAt<be<u32>>(this, 0x24u) = botw::abi::call<u32>(0x0327a910u, this);

    void* wpn = dynamicCast<WeaponType>(rawPtr(mActor), 0xe8u);
    if (wpn == nullptr) {
        return;
    }

    virtualCall<void>(wpn, 0xe8u, 201u, 0u);

    if (void* sub_398 = rawPtr(fieldAt<gptr<void>>(wpn, 0x398u))) {
        if (fieldAt<u8>(sub_398, 0x57u) != 0u) {
            botw::GuestLocal<be<u32>> one{};
            *one = 1u;
            botw::abi::call<void>(0x03828af8u, sub_398, one.ptr());
        }
    }

    botw::abi::call<void>(0x0327a954u, this, 1u);

    if (void* sub_3a0 = rawPtr(fieldAt<gptr<void>>(wpn, 0x3a0u))) {
        botw::abi::call<void>(0x034c4218u, sub_3a0, 1u, 0u);
    }

    if (void* body_6ec = virtualCall<void*>(wpn, 0xe8u, 220u)) {
        botw::abi::call<void>(0x03485f68u, body_6ec);
    }

    if (virtualCall<u32>(wpn, 0xe8u, 184u) != 0u) {
        fieldAt<u8>(this, 0x21u) = 0u;
        botw::abi::call<void>(0x0327acc8u, this);
        return;
    }

    if (virtualCall<u32>(wpn, 0xe8u, 190u) != 0u) {
        fieldAt<u8>(this, 0x21u) = 1u;
        virtualCall<void>(wpn, 0xe8u, 200u);
        botw::abi::call<void>(0x0327ad98u, this);
        return;
    }

    void* root_ai = rawPtr(fieldAt<gptr<void>>(wpn, 0x390u));
    if (static_cast<s32>(fieldAt<be<s32>>(root_ai, 0xacu)) == 2) {
        virtualCall<void>(wpn, 0xe8u, 177u, detail::addOffset(rawPtr(mActor), 0x25c));
        virtualCall<void>(wpn, 0xe8u, 198u);
        botw::abi::call<void>(0x0327ae24u, this);
        fieldAt<u8>(this, 0x21u) = 1u;
        botw::abi::call<void>(0x0327af08u, this);

        void* body_6ec = virtualCall<void*>(wpn, 0xe8u, 220u);
        if (body_6ec != nullptr && (botw::abi::call<u32>(0x03486c10u, body_6ec) != 0u ||
                                    botw::abi::call<u32>(0x03485c18u, body_6ec) != 0u)) {
            if (void* body_f4 = rawPtr(fieldAt<gptr<void>>(wpn, 0xf4u))) {
                botw::abi::call<void>(0x03485f68u, body_f4);
            }
        }
        return;
    }

    if (detail::readField<u8>(rawPtr(mIsFixedPlace_m), 0x0u) != 0u) {
        botw::abi::call<void>(0x0327b138u, this);
        return;
    }

    bool has_attr = false;
    if (virtualCall<u32>(wpn, 0xe8u, 218u) != 0u) {
        botw::GuestLocal<sead::SafeString> key_df78(sead::SafeString::fromGuestAddr(0x1029df78u));
        if (botw::abi::call<u32>(0x0339f5c8u, wpn, key_df78.ptr(), 0u) != 0u) {
            has_attr = true;
        }
    }
    if (has_attr) {
        mFlag94 = 1u;
    }

    fieldAt<u8>(this, 0x21u) = 1u;
    botw::abi::call<void>(0x0327b1dcu, this);

    if (res_df84 != 0u &&
        botw::abi::call<u32>(0x0327b2d8u, this, 1u, detail::readGlobal<f32>(0x1029df18u)) != 0u) {
        vcallSelf<void, 0x11cu>(this);
        const u32 val_df74 = detail::readGlobal<u32>(0x1029df74u);
        const u32 val_deec = detail::readGlobal<u32>(0x1029deecu);
        fieldAt<be<u32>>(this, 0x28u) = val_df74;
        fieldAt<be<u32>>(this, 0x30u) = val_deec;
        fieldAt<be<u32>>(this, 0x2cu) = val_df74;
    }

    fieldAt<u8>(this, 0x7au) = 1u;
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

bool WeaponRootAI::handleMessage_(const ksys::Message* message) {
    if (message == nullptr) {
        return false;
    }

    const void* first_type_ptr = virtualCall<const void*>(message, 0u, 3u);
    if (fieldAt<u8>(this, 0x79u) == 0u && msgType(*message) == 0x05800000u) {
        void* wpn = dynamicCast<WeaponType>(rawPtr(mActor), 0xe8u);
        if (wpn != nullptr && virtualCall<u32>(wpn, 0xe8u, 149u) == 0u &&
            botw::abi::call<void*>(0x0378af6cu, wpn) == nullptr) {
            fieldAt<u8>(this, 0x79u) = 1u;
            return true;
        }
        return false;
    }

    if (msgType(*message) == 0x01800006u || msgType(*message) == 0x01800009u) {
        const auto* data = static_cast<const u8*>(msgData(*message));
        if (data != nullptr && *data == 1u &&
            botw::abi::call<u32>(0x033a4a58u, rawPtr(mActor), 0u) != 0u) {
            botw::GuestLocal<sead::SafeString> key_094(
                sead::SafeString::fromGuestAddr(0x1029e094u));
            if (botw::abi::call<bool>(kAiIsCurrentChild, this, key_094.ptr())) {
                botw::abi::call<void>(0x0327bcbcu, this, 0u);
            }
            const u32 cur_type = msgType(*message);
            botw::abi::call<void>(0x0327d91cu, this, cur_type != 0x01800009u ? 1u : 0u);
            return true;
        }
        return false;
    }

    if (detail::readField<u32>(first_type_ptr, 0x00) != 0x03000003u) {
        return false;
    }

    botw::GuestLocal<sead::SafeString> key_09c(sead::SafeString::fromGuestAddr(0x1029e09cu));
    if (!botw::abi::call<bool>(kAiIsCurrentChild, this, key_09c.ptr())) {
        return false;
    }

    void* wpn = dynamicCast<WeaponType>(rawPtr(mActor), 0xe8u);
    if (wpn == nullptr) {
        return false;
    }

    void* sub_63c = virtualCall<void*>(wpn, 0xe8u, 198u);
    botw::abi::call<void>(0x0327b1dcu, this);
    if (sub_63c != nullptr) {
        const u32 val_deec = detail::readGlobal<u32>(0x1029deecu);
        const u32 val_df74 = detail::readGlobal<u32>(0x1029df74u);
        fieldAt<be<u32>>(this, 0x30u) = val_deec;
        fieldAt<be<u32>>(this, 0x28u) = val_df74;
        fieldAt<be<u32>>(this, 0x2cu) = val_df74;
        vcallSelf<void, 0x11cu>(this);
        botw::abi::call<void>(0x0327b0a8u, this, 0u);
    }
    botw::abi::call<void>(0x0327bea0u, this);
    return false;
}

bool WeaponRootAI::isChangeable() const { return true; }

BOTW_EXPORT(0x0327a614, &WeaponRootAI::construct);
BOTW_EXPORT(0x0327b808, &WeaponRootAI::enter_);
BOTW_EXPORT(0x0327d5ac, &WeaponRootAI::calc_);
BOTW_EXPORT(0x0327d848, &WeaponRootAI::loadParams_);
BOTW_EXPORT(0x0327db68, &WeaponRootAI::handleMessage_);

BOTW_EXPORT(0x0327a840, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0327e65c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0327e698, &aiPostLeave);
BOTW_EXPORT(0x0327e6a4, &WeaponRootAI::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02504b28, &WeaponRootAI::isChangeable);

} // namespace uking::ai
