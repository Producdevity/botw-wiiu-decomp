#include "Game/Actor/AI/aiAssassinBossFirstRoot.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct SafeStringRaw {
    be<u32> word0{};
    be<u32> word1{};
};
BOTW_CHECK_SIZE(SafeStringRaw, 0x08);

struct ActorAsView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> asCtrl{};
};
BOTW_CHECK_OFFSET(ActorAsView, asCtrl, 0x394);

template <u32 Addr> bool isCurrentChild(void* self, const char* fallback) {
    botw::GuestLocal<SafeStringView> name;
    name->vtable = 0x10263910u;
    name->cstr = rodataStr<Addr>(fallback);
    return botw::abi::call<u32>(0x037b82e8u, self, name.ptr()) != 0;
}

} // namespace

bool AssassinBossFirstRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x024f5ed4u, this, heap);
}

void AssassinBossFirstRoot::calc_() {
    botw::abi::call<void>(0x024f60dcu, this);
    if (isCurrentChild<0x100ce4a0u>(this, "Demo"))
        return;

    const s32 maxLife = virtualCall<s32>(rawPtr(mActor), 0xe8u, 29);
    const s32 threshold = static_cast<s32>(static_cast<f32>(maxLife) *
                                           static_cast<f32>(*rawPtr(mChangeModeLifeRatio_s)));
    botw::abi::call<void>(0x024f7124u, this, threshold);

    if (mFlag1c9 != 0)
        mFlag1c9 = 0;

    auto* actor = reinterpret_cast<ActorAsView*>(rawPtr(mActor));
    botw::GuestLocal<SafeStringRaw> asTag;
    asTag->word0 = botw::global_at<be<u32>, 0x100ce3b8u>();
    asTag->word1 = botw::global_at<be<u32>, 0x100ce3bcu>();

    const bool playing =
        botw::abi::call<u32>(0x0370f324u, rawPtr(actor->asCtrl), 14, 0, 0, 0, asTag.ptr(), 1) != 0;
    if (playing) {
        if (mFlag1cc == 0) {
            botw::GuestLocal<SafeStringView> effectName;
            effectName->vtable = 0x10263910u;
            effectName->cstr = rodataStr<0x100ce4a8u>("Barrier");
            botw::abi::call<void>(0x02c1a6bcu, actor, effectName.ptr());
            mFlag1cc = 1;
        }
    } else if (mFlag1cc != 0) {
        botw::GuestLocal<SafeStringView> effectName;
        effectName->vtable = 0x10263910u;
        effectName->cstr = rodataStr<0x100ce4a8u>("Barrier");
        botw::abi::call<void>(0x02c1a8b0u, actor, effectName.ptr());
        mFlag1cc = 0;
    }

    if (isCurrentChild<0x100ce4b4u>(this, "Battle")) {
        auto* curActor = reinterpret_cast<ActorAsView*>(rawPtr(mActor));
        botw::GuestLocal<SafeStringRaw> asTag2;
        asTag2->word0 = botw::global_at<be<u32>, 0x100ce3b8u>();
        asTag2->word1 = botw::global_at<be<u32>, 0x100ce3bcu>();
        if (botw::abi::call<u32>(0x0370f324u, rawPtr(curActor->asCtrl), 14, 0, 0, 0, asTag2.ptr(),
                                 1) != 0) {
            botw::abi::call<void>(0x0294f720u, rawPtr(mActor), 0, &mField1b4);
        } else {
            botw::abi::call<void>(0x0294f828u, rawPtr(mActor), &mField1b4);
        }
        return;
    }

    botw::abi::call<void>(0x0294f720u, rawPtr(mActor), 0, &mField1b4);
    if (mFlag1c8 != 0)
        vcallSelf<void, 0x174u>(this);
}

void AssassinBossFirstRoot::loadParams_() { botw::abi::call<void>(0x024f6a10u, this); }

BOTW_EXPORT(0x024f1000, &AssassinBossFirstRoot::init_);
BOTW_EXPORT(0x024f105c, &AssassinBossFirstRoot::calc_);
BOTW_EXPORT(0x024f1624, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f1660, &aiPostLeave);

BOTW_EXPORT(0x024f131c, &AssassinBossFirstRoot::loadParams_);

} // namespace uking::ai
