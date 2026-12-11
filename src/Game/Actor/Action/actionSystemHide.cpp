// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemHide.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HideSub388View {
    BOTW_PAD(0x00, 0x54);
    be<u8> mFlag54{};
};
BOTW_CHECK_OFFSET(HideSub388View, mFlag54, 0x54);

struct HideActorView {
    BOTW_PAD(0x00, 0x364);
    be<u32> mFlags364{};
    BOTW_PAD(0x368, 0x20);
    gptr<HideSub388View> mSub388{};
    BOTW_PAD(0x38c, 0x68c);
    be<u32> mFieldA18{};
};
BOTW_CHECK_OFFSET(HideActorView, mFlags364, 0x364);
BOTW_CHECK_OFFSET(HideActorView, mSub388, 0x388);
BOTW_CHECK_OFFSET(HideActorView, mFieldA18, 0xa18);

} // namespace

void SystemHide::loadParams_() {
    getStaticParam(&mIsOnAttention_s, "IsOnAttention");
    getStaticParam(&mASName_s, "ASName");
}

bool SystemHide::init_(sead::Heap* heap) { return true; }

void SystemHide::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02419cd4u, this);

    auto* actor = reinterpret_cast<HideActorView*>(detail::ptrOf(mActor));
    actor->mFlags364 = static_cast<u32>(actor->mFlags364) | 1u;

    if (detail::readBool(*detail::ptrOf(mIsOnAttention_s))) {
        botw::GuestLocal<sead::SafeString> key;
        *reinterpret_cast<be<u32>*>(key.ptr()) = 0x100aeeb8u;
        *(reinterpret_cast<be<u32>*>(key.ptr()) + 1) = 0x10263910u;
        botw::abi::call<void>(0x0339bd38u, detail::ptrOf(mActor), key.ptr());

        *reinterpret_cast<be<u32>*>(key.ptr()) = 0x100aeeb0u;
        *(reinterpret_cast<be<u32>*>(key.ptr()) + 1) = 0x10263910u;
        botw::abi::call<void>(0x0339bd38u, detail::ptrOf(mActor), key.ptr());
    }

    const u8 empty_ch = detail::readGlobal<u8>(0x10263a00u);
    if (static_cast<u8>(mASName_s.cstr()[0]) != empty_ch) {
        detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 0, 0, 0,
                              detail::readGlobal<f32>(0x100aeeacu));
    }

    auto* rtti_guard = detail::globalPtr<be<u32>>(0x104867bcu);
    auto* rtti_slot = detail::globalPtr<be<u32>>(0x104867b8u);
    auto* cur_actor = reinterpret_cast<HideActorView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(*rtti_guard) == 0u) {
        *rtti_guard = 1u;
        *rtti_slot = 0x100aee9cu;
    }
    if (cur_actor != nullptr && detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, rtti_slot) != 0u) {
        mSavedField1c = cur_actor->mFieldA18;
        cur_actor->mFieldA18 = 1u;
    }

    auto* actor2 = reinterpret_cast<HideActorView*>(detail::ptrOf(mActor));
    if (auto* sub388 = detail::ptrOf(actor2->mSub388)) {
        sub388->mFlag54 = 1;
    }
    mFlags.set(Flag_Changeable);
}

bool SystemHide::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048900cu, 0x10489010u, 0x100aee5cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aee4cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aee3cu>>(type);
}

BOTW_EXPORT(0x0241a21c, &SystemHide::loadParams_);

BOTW_EXPORT(0x02419b50, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02419ba4, &SystemHide::init_);
BOTW_EXPORT(0x02419d64, &SystemHide::enter_);
BOTW_EXPORT(0x0241a564, &SystemHide::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
