// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOutOfScreen.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct OutOfScreenActorView {
    BOTW_PAD(0x0, 0x330);
    gptr<void> mSub330;
};
BOTW_CHECK_OFFSET(OutOfScreenActorView, mSub330, 0x330);

struct OutOfScreenSphere {
    sead::Vector3f mCenter;
    be<f32> mRadius;
};
BOTW_CHECK_SIZE(OutOfScreenSphere, 0x10);

struct MemberFnPtr {
    be<s16> delta;
    be<s16> index;
    be<u32> fn;
};
BOTW_CHECK_SIZE(MemberFnPtr, 0x8);

} // namespace

void OutOfScreen::calc_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0Cu, 25u);
    if (virtualCall<u32>(child, 0x0Cu, 4u) != 0u || virtualCall<u32>(child, 0x0Cu, 3u) != 0u)
        botw::abi::call<void>(0x027e4c64u, this);

    auto* actor = reinterpret_cast<OutOfScreenActorView*>(rawPtr(mActor));
    void* comp = botw::abi::call<void*>(0x037966a8u, actor);
    if (!comp)
        return;

    botw::GuestLocal<OutOfScreenSphere> sphere;
    const auto& zero_vec = botw::global_at<sead::Vector3f, 0x10549dd0u>();
    sphere->mCenter = zero_vec;
    sphere->mRadius = 0.0f;
    botw::abi::call<void>(0x0398749cu, rawPtr(actor->mSub330), sphere.ptr());

    const f32 radius = sphere->mRadius;
    const f32 del_dist = *rawPtr(mDeleteDistance_s);
    if (botw::abi::call<u32>(0x03191da0u, sphere.ptr(), radius, 0.009999999776482582f, del_dist) ==
            0u ||
        botw::abi::call<u32>(0x0344a6a8u, comp) != 0u) {
        botw::abi::call<void>(0x03797a04u, rawPtr(mActor), 1u, 0u, 0u);
        return;
    }

    botw::abi::call<void>(0x037924b4u, &mUpdateTimer);
    if (static_cast<f32>(mUpdateTimer) > 1.1920928955078125e-07f)
        return;

    botw::GuestLocal<sead::Vector3f> pos;
    botw::abi::call<void>(0x027e4954u, this, pos.ptr());

    botw::GuestLocal<sead::SafeString> key(rodataStr<0x10136020u>("TargetPos"));
    while (child != nullptr) {
        if ((child->mFlags.getDirect() & 0x80u) != 0u) {
            const s32 count = virtualCall<s32>(child, 0x0Cu, 23u);
            for (s32 i = 0; i < count; ++i) {
                auto* sub = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0Cu, 29u, i);
                botw::GuestLocal<MemberFnPtr> fn_ptr;
                fn_ptr->delta = 0;
                fn_ptr->index = -1;
                fn_ptr->fn = 0x027e50acu;
                botw::abi::call<void>(0x027e526cu, sub, pos.ptr(), key.ptr(), fn_ptr.ptr());
            }
            return;
        }
        botw::abi::call<void>(0x027e50acu, &child->mParams, pos.ptr(), key.ptr());
        if ((child->mFlags.getDirect() & 0x10u) == 0u)
            return;
        child = virtualCall<ksys::act::ai::ActionBase*>(child, 0x0Cu, 25u);
    }
}

bool OutOfScreen::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cfb0u, 0x1048cfacu, 0x10135fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135fb0u>>(type);
}

bool OutOfScreen::init_(sead::Heap* heap) { return true; }

void OutOfScreen::loadParams_() {
    getStaticParam(&mUpdateInterval_s, "UpdateInterval");
    getStaticParam(&mTagetDistance_s, "TagetDistance");
    getStaticParam(&mDeleteDistance_s, "DeleteDistance");
}

BOTW_EXPORT(0x027e5400, &OutOfScreen::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027e48f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027e494c, &OutOfScreen::init_);
BOTW_EXPORT(0x027e4d54, &OutOfScreen::calc_);
BOTW_EXPORT(0x027e4fd8, &OutOfScreen::loadParams_);

} // namespace uking::ai
