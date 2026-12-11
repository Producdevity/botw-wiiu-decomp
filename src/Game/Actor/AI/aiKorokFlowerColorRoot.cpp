// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokFlowerColorRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct KorokFlowerActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModelSub{};
};
BOTW_CHECK_OFFSET(KorokFlowerActorView, mModelSub, 0x394);

struct MemberFuncPtr {
    be<u32> mDelta{};
    be<u32> mAddr{};
};
BOTW_CHECK_SIZE(MemberFuncPtr, 0x08);

} // namespace

void KorokFlowerColorRoot::loadParams_() {
    getMapUnitParam(&mKorokFlowerColorNum_m, "KorokFlowerColorNum");
}

bool KorokFlowerColorRoot::init_(sead::Heap* heap) { return true; }

void KorokFlowerColorRoot::calc_() {
    auto* actor = reinterpret_cast<const KorokFlowerActorView*>(rawPtr(mActor));
    void* model_sub = rawPtr(actor->mModelSub);
    if (!model_sub)
        return;

    const bool active = botw::abi::call<bool>(0x0339a0d0u, rawPtr(mActor));
    const char* change_name = rodataStr<0x10117e20u>("Change");
    if (active) {
        if (static_cast<u8>(mIsChanged) == 0u) {
            mIsChanged = 1u;
            botw::abi::call<void>(0x0383e968u, rawPtr(mActor), change_name, 2u, mSubobject28);
            const u32 color = static_cast<u32>(static_cast<s32>(*mKorokFlowerColorNum_m));
            if (color >= 1u && color <= 5u) {
                const auto& table = botw::global_at<gptr<const char>[6], 0x10117e24u>();
                botw::abi::call<void>(0x0383e968u, rawPtr(mActor), rawPtr(table[color]), 2u,
                                      mSubobject28);
            }
        }
        botw::GuestLocal<MemberFuncPtr> set_fn;
        set_fn->mDelta = 0x0000ffffu;
        set_fn->mAddr = 0x03716258u;
        botw::abi::call<void>(0x0370e720u, model_sub, 0u, 0u, set_fn.ptr(), 1.0f);
    } else {
        if (static_cast<u8>(mIsChanged) != 0u) {
            mIsChanged = 0u;
            botw::abi::call<void>(0x0383e968u, rawPtr(mActor), change_name, 2u, mSubobject28);
            botw::abi::call<void>(0x0383e968u, rawPtr(mActor),
                                  rodataStr<0x10117e3cu>("ChangeColor_Failed"), 2u, mSubobject28);
        }
        botw::GuestLocal<MemberFuncPtr> set_fn;
        set_fn->mDelta = 0x0000ffffu;
        set_fn->mAddr = 0x03716258u;
        botw::abi::call<void>(0x0370e720u, model_sub, 0u, 0u, set_fn.ptr(), 0.0f);
    }
}

void KorokFlowerColorRoot::leave_() {}

bool KorokFlowerColorRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7e4u, 0x1048c7e8u, 0x10117dfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10117decu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117ddcu>>(type);
}

BOTW_EXPORT(0x026ea0dc, &KorokFlowerColorRoot::loadParams_);

BOTW_EXPORT(0x026e9e10, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026e9e64, &KorokFlowerColorRoot::init_);
BOTW_EXPORT(0x026e9f70, &KorokFlowerColorRoot::calc_);
BOTW_EXPORT(0x026ea0d8, &KorokFlowerColorRoot::leave_);
BOTW_EXPORT(0x026ea394, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026ea3dc, &KorokFlowerColorRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
