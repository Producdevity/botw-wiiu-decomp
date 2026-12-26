// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMagneGearEmbeded.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

struct Matrix34Words {
    be<u32> m[12]{};
};
BOTW_CHECK_SIZE(Matrix34Words, 0x30);

struct Vec3Words {
    be<u32> v[3]{};
};
BOTW_CHECK_SIZE(Vec3Words, 0x0c);

struct HingeInitArg {
    gptr<void> mBodyA{};
    gptr<void> mBodyB{};
    gptr<void> mUserData{};
    be<u8> mFlag0C{};
    be<u8> mFlag0D{};
    u8 mPad0E[2]{};
    be<f32> mLimit{};
    be<u8> mFlag14{};
    u8 mPad15[3]{};
    Vec3Words mPivotA{};
    Vec3Words mPivotB{};
    Vec3Words mAxisA{};
    Vec3Words mAxisB{};
};
BOTW_CHECK_SIZE(HingeInitArg, 0x48);

struct SliderInitArg {
    gptr<void> mBodyA{};
    gptr<void> mBodyB{};
    gptr<void> mUserData{};
    be<u8> mFlag0C{};
    be<u8> mFlag0D{};
    u8 mPad0E[2]{};
    be<f32> mLimit{};
    be<u8> mFlag14{};
    u8 mPad15[3]{};
    Matrix34Words mMtxA{};
    Matrix34Words mMtxB{};
    Vec3Words mPivotA{};
    Vec3Words mPivotB{};
    Vec3Words mAxisA{};
    Vec3Words mAxisB{};
    be<f32> mMinLimit{};
    be<f32> mMaxLimit{};
};
BOTW_CHECK_SIZE(SliderInitArg, 0xb0);

struct PairData {
    be<u32> mFirst{};
    be<u32> mSecond{};
};
BOTW_CHECK_SIZE(PairData, 0x08);

struct ActorView {
    BOTW_PAD(0x00, 0xf4);
    gptr<void> mBody{};
    BOTW_PAD(0xf8, 0x108);
    be<f32> mFrontX{};
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x08);
    be<f32> mFrontY{};
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x08);
    be<f32> mFrontZ{};
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x190);
    gptr<void> mUserData{};
};
BOTW_CHECK_OFFSET(ActorView, mBody, 0xf4);
BOTW_CHECK_OFFSET(ActorView, mFrontX, 0x200);
BOTW_CHECK_OFFSET(ActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorView, mFrontY, 0x210);
BOTW_CHECK_OFFSET(ActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorView, mFrontZ, 0x220);
BOTW_CHECK_OFFSET(ActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(ActorView, mUserData, 0x3b8);

struct MagneEffectNode {
    BOTW_PAD(0x00, 0x0c);
    be<u32> mGen{};
    gptr<void> mEmitter{};
    gptr<const be<u32>> mIndexPtr{};
};
BOTW_CHECK_OFFSET(MagneEffectNode, mGen, 0x0c);
BOTW_CHECK_OFFSET(MagneEffectNode, mEmitter, 0x10);
BOTW_CHECK_OFFSET(MagneEffectNode, mIndexPtr, 0x14);

struct MagneExtraView {
    gptr<void> mEffectHandle{};
    be<u32> mEffectGen{};
};
BOTW_CHECK_SIZE(MagneExtraView, 0x08);

} // namespace

void MagneGearEmbeded::destroy(MagneGearEmbeded* self, u32 flags) {
    if (!self)
        return;

#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1007ba10u);
#endif

    if (void* hinge = detail::ptrOf(self->mHingeConstraint); hinge != nullptr) {
        botw::abi::call<void>(0x03458948u, hinge);
        self->mHingeConstraint = nullptr;
    }

    for (u32 i = 0; i < 4u; ++i) {
        if (void* slider = detail::ptrOf(self->mSliderConstraints[i]); slider != nullptr) {
            botw::abi::call<void>(0x03458948u, slider);
            self->mSliderConstraints[i] = nullptr;
        }
    }

    if (void* extra = detail::ptrOf(self->mExtraData); extra != nullptr) {
        botw::abi::call<void>(0x0308e6d0u, extra);
        self->mExtraData = nullptr;
    }

    botw::abi::call<void>(0x030eb73cu, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool MagneGearEmbeded::init_(sead::Heap* heap) {
    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    if (actor == nullptr || actor->mBody == nullptr) {
        return false;
    }

    const auto& vec_zero = *reinterpret_cast<const Vec3Words*>(detail::globalPtr(0x10549dd0u));
    const auto& vec_ez = *reinterpret_cast<const Vec3Words*>(detail::globalPtr(0x10549df4u));
    const auto& mtx_ident = *reinterpret_cast<const Matrix34Words*>(detail::globalPtr(0x10549864u));

    botw::GuestLocal<HingeInitArg> hinge_arg;
    hinge_arg.ptr()->mBodyA = actor->mBody;
    hinge_arg.ptr()->mBodyB = nullptr;
    hinge_arg.ptr()->mUserData = actor->mUserData;
    hinge_arg.ptr()->mFlag0C = 1;
    hinge_arg.ptr()->mFlag0D = 0;
    hinge_arg.ptr()->mLimit = 10.0f;
    hinge_arg.ptr()->mFlag14 = 1;
    hinge_arg.ptr()->mPivotA = vec_zero;
    hinge_arg.ptr()->mPivotB = vec_zero;
    hinge_arg.ptr()->mAxisA = vec_ez;
    hinge_arg.ptr()->mAxisB = vec_ez;
    mHingeConstraint = botw::abi::call<void*>(0x0345cde4u, hinge_arg.ptr(), heap);

    botw::GuestLocal<SliderInitArg> slider_arg;
    slider_arg.ptr()->mBodyA = actor->mBody;
    slider_arg.ptr()->mBodyB = nullptr;
    slider_arg.ptr()->mUserData = actor->mUserData;
    slider_arg.ptr()->mFlag0C = 1;
    slider_arg.ptr()->mFlag0D = 0;
    slider_arg.ptr()->mLimit = 10.0f;
    slider_arg.ptr()->mFlag14 = 1;
    slider_arg.ptr()->mMtxA = mtx_ident;
    slider_arg.ptr()->mMtxB = mtx_ident;
    slider_arg.ptr()->mPivotA = vec_zero;
    slider_arg.ptr()->mPivotB = vec_zero;
    slider_arg.ptr()->mAxisA = vec_ez;
    slider_arg.ptr()->mAxisB = vec_ez;
    slider_arg.ptr()->mMinLimit = 1.0f;
    slider_arg.ptr()->mMaxLimit = 1.0f;
    for (s32 i = 0; i < 4; ++i) {
        mSliderConstraints[i] = botw::abi::call<void*>(0x0345bec8u, slider_arg.ptr(), heap);
    }

    auto* extra = botw::abi::call<PairData*>(0x0308e5a0u, 8, heap, 4);
    if (extra != nullptr) {
        extra->mSecond = 0;
        extra->mFirst = 0;
    }
    mExtraData = extra;
    return true;
}

void MagneGearEmbeded::calc_() {
    mFlags.set(Flag_Changeable);

    auto* actor = reinterpret_cast<ActorView*>(detail::ptrOf(mActor));
    void* body = detail::ptrOf(actor->mBody);
    if (body == nullptr)
        return;

    botw::GuestLocal<Vec3Words> vel;
    botw::abi::call<void>(0x03488b8cu, body, vel.ptr());
    const f32 speed = botw::abi::call<f32>(0x03c6fcf0u, vel.ptr());

    auto* extra = reinterpret_cast<MagneExtraView*>(detail::ptrOf(mExtraData));
    if (extra == nullptr)
        return;

    auto* eff = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
    if (speed > 0.0f) {
        if (eff == nullptr || static_cast<u32>(eff->mGen) != static_cast<u32>(extra->mEffectGen)) {
            botw::abi::call<void>(0x0359bb54u, actor, detail::globalPtr(0x1007ba04u),
                                  detail::ptrOf(mExtraData));
        }
        return;
    }

    if (eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(extra->mEffectGen)) {
        void* emitter = detail::ptrOf(eff->mEmitter);
        const void* fmt = detail::globalPtr(0x1007b9bcu);
        botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                              static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
        auto* eff2 = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
        botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                              static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
        botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(extra->mEffectHandle), -1);
    }
}

void MagneGearEmbeded::leave_() {
    botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
    if (void* hinge = detail::ptrOf(mHingeConstraint); hinge != nullptr)
        botw::abi::call<void>(0x03458474u, hinge);

    for (u32 i = 0; i < 4u; ++i) {
        if (void* slider = detail::ptrOf(mSliderConstraints[i]); slider != nullptr)
            botw::abi::call<void>(0x03458474u, slider);
    }

    if (auto* extra = reinterpret_cast<MagneExtraView*>(detail::ptrOf(mExtraData));
        extra != nullptr) {
        auto* eff = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
        if (eff != nullptr && static_cast<u32>(eff->mGen) == static_cast<u32>(extra->mEffectGen)) {
            void* emitter = detail::ptrOf(eff->mEmitter);
            const void* fmt = detail::globalPtr(0x1007b9bcu);
            botw::abi::call<void>(0x03b9f470u, emitter, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff->mIndexPtr)));
            auto* eff2 = reinterpret_cast<MagneEffectNode*>(detail::ptrOf(extra->mEffectHandle));
            botw::abi::call<void>(0x03ba12a8u, emitter, eff2, fmt,
                                  static_cast<u32>(*detail::ptrOf(eff2->mIndexPtr)));
            botw::abi::call<void>(0x03b95ad8u, detail::ptrOf(extra->mEffectHandle), -1);
        }
    }
}

bool MagneGearEmbeded::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a30u, 0x10489a34u, 0x1007b98cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b97cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b96cu>>(type);
}

BOTW_EXPORT(0x022f1f18, &MagneGearEmbeded::destroy);
BOTW_EXPORT(0x022f201c, &MagneGearEmbeded::init_);
BOTW_EXPORT(0x022f2a4c, &MagneGearEmbeded::calc_);
BOTW_EXPORT(0x022f2b7c, &MagneGearEmbeded::leave_);
BOTW_EXPORT(0x022f2d74, &MagneGearEmbeded::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
