// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::eft {

struct Matrix34Storage {
    be<f32> m[3][4];
};
BOTW_CHECK_SIZE(Matrix34Storage, 0x30);

struct EffectLocatorActor {
    BOTW_PAD(0x00, 0x1f8);
    Matrix34Storage mMtx;
    BOTW_PAD(0x228, 0x4c);
    be<f32> mRotX;
    be<f32> mRotY;
    be<f32> mRotZ;
    BOTW_PAD(0x280, 0x118);
    gptr<void> mEffectMgr;
};
BOTW_CHECK_OFFSET(EffectLocatorActor, mMtx, 0x1f8);
BOTW_CHECK_OFFSET(EffectLocatorActor, mRotX, 0x274);
BOTW_CHECK_OFFSET(EffectLocatorActor, mEffectMgr, 0x398);

class OneTimeEffectLocaterAction : public act::ai::ActionBase {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kActionBaseCtor = 0x0379468cu;
    static constexpr u32 kEmitEffect = 0x0383e88cu;
    static constexpr u32 kMakeR = 0x03c700fcu;
    static constexpr u32 kSetMul = 0x03c6fe90u;
    static constexpr u32 kSetHandleMtx = 0x0383f49cu;
    static constexpr u32 kIsEffectFinished = 0x0382c5a0u;
    static constexpr u32 kRequestDeleteActor = 0x037970d4u;

    static OneTimeEffectLocaterAction* construct(OneTimeEffectLocaterAction* self,
                                                 const void* param);
    bool init_(sead::Heap* heap);
    void calc_();

    u8 mEmitted;
    BOTW_PAD(0x11, 0x03);
    u8 mHandle[0x20];
};
BOTW_CHECK_OFFSET(OneTimeEffectLocaterAction, mEmitted, 0x10);
BOTW_CHECK_OFFSET(OneTimeEffectLocaterAction, mHandle, 0x14);

OneTimeEffectLocaterAction* OneTimeEffectLocaterAction::construct(OneTimeEffectLocaterAction* self,
                                                                  const void* param) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<OneTimeEffectLocaterAction*>(kOperatorNew, 0x24u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kActionBaseCtor, self, param);
    *reinterpret_cast<be<u32>*>(reinterpret_cast<u8*>(self) + 0x0c) = 0x1028e5a8u;
    self->mEmitted = 0;
    auto* handle_words = reinterpret_cast<be<u32>*>(self->mHandle);
    handle_words[0] = 0u;
    handle_words[1] = 0u;
    handle_words[2] = 0u;
    handle_words[3] = 0u;
    return self;
#else
    (void)param;
    return self;
#endif
}

bool OneTimeEffectLocaterAction::init_(sead::Heap* heap) {
    (void)heap;
    mEmitted = 0;
    return true;
}

void OneTimeEffectLocaterAction::calc_() {
#if BOTW_GUEST_LAYOUT
    if (mEmitted == 0) {
        auto* actor = reinterpret_cast<EffectLocatorActor*>(mActor.get());
        mEmitted = 1;
        if (actor && actor->mEffectMgr) {
            botw::abi::call<void>(kEmitEffect, actor->mEffectMgr.get(),
                                  botw::guest_to_host<const char>(0x1028e594u), 2, mHandle);
            botw::GuestLocal<Matrix34Storage> rot_mtx;
            botw::GuestLocal<Matrix34Storage> world_mtx;
            botw::abi::call<void>(kMakeR, rot_mtx.ptr(), static_cast<f32>(actor->mRotX),
                                  static_cast<f32>(actor->mRotY), static_cast<f32>(actor->mRotZ));
            botw::abi::call<void>(kSetMul, &actor->mMtx, rot_mtx.ptr(), world_mtx.ptr());
            botw::abi::call<void>(kSetHandleMtx, mHandle, world_mtx.ptr());
        }
    }

    auto* actor = reinterpret_cast<EffectLocatorActor*>(mActor.get());
    if (actor) {
        if (!actor->mEffectMgr ||
            botw::abi::call<bool>(kIsEffectFinished, actor->mEffectMgr.get())) {
            botw::abi::call<void>(kRequestDeleteActor, actor, 0);
        }
    }
#endif
}

BOTW_EXPORT(0x031b00a8, &OneTimeEffectLocaterAction::construct);
BOTW_EXPORT(0x031b0190, &OneTimeEffectLocaterAction::init_);
BOTW_EXPORT(0x031b01a4, &OneTimeEffectLocaterAction::calc_);

} // namespace ksys::eft
