// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorGanonBeastFirstMessage.h"

#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct RefObjView {
    gptr<const be<u32>> mVtable;
    be<f32> mFloat4;
    be<s32> mInt8;
    be<s32> mIntC;
    u8 mByte10;
    BOTW_PAD(0x11, 3);
    be<s32> mRefCount;
};
BOTW_CHECK_OFFSET(RefObjView, mVtable, 0x00);
BOTW_CHECK_OFFSET(RefObjView, mRefCount, 0x14);
BOTW_CHECK_SIZE(RefObjView, 0x18);
#endif
} // namespace

GanonBeastFirstMessage* GanonBeastFirstMessage::construct(GanonBeastFirstMessage* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<GanonBeastFirstMessage*>(
            0x0308e578u, static_cast<u32>(sizeof(GanonBeastFirstMessage)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x030ff6a0u, self, arg);
    action::detail::writeField<u32>(self, 0x10, 0x1017c39cu);
    for (s32 i = 0; i < 4; ++i)
        self->mParams[i] = nullptr;
    self->mResetOnLeaveParam = nullptr;
    for (s32 off = 0x28; off <= 0x40; off += 8) {
        action::detail::writeField<u32>(self, off, 0x10263a00u);
        action::detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
#if !BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < 4; ++i)
        self->mStrings[i].mStringTop = "";
#endif
    self->mMessageCounter = nullptr;
    self->mParam4c = nullptr;
    self->mAtvUnitHolder = nullptr;
    self->mIsActive = 0u;
    self->mState = 0;
    self->mInt58 = 0u;
    action::detail::writeField<u32>(
        self, 0x54, static_cast<u32>(*botw::global_ptr_at<const be<u32>, 0x1017c2f0u>()));
    return self;
}

bool GanonBeastFirstMessage::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    auto* holder = static_cast<gptr<void>*>(static_cast<void*>(mParam4c));
    mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    if (!holder)
        return false;

    auto* obj = static_cast<RefObjView*>(holder->get());
    if (!obj) {
        obj = botw::abi::call<RefObjView*>(0x0308e5a0u, 24u, heap, 4u);
        if (!obj)
            return false;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x1017c2b0u);
        obj->mInt8 = 0;
        obj->mIntC = -1;
        obj->mFloat4 = 0.0f;
        obj->mByte10 = 0;
        obj->mRefCount = 1;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x1017c2d0u);
        *holder = gptr<void>::from_raw(botw::host_to_guest(obj));
        mAtvUnitHolder = gptr<gptr<void>>::from_raw(botw::host_to_guest(holder));
        mState = 0;
        return true;
    }

    auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1017c290u;
    }
    const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
        return false;

    obj->mRefCount = static_cast<s32>(obj->mRefCount) + 1;
    mState = 0;
    mAtvUnitHolder = gptr<gptr<void>>::from_raw(botw::host_to_guest(holder));
    return true;
#else
    (void)heap;
    return false;
#endif
}

void GanonBeastFirstMessage::destroy(GanonBeastFirstMessage* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if (self->mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(self->mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1017c290u;
        }
        if (obj) {
            const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
            if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
                obj = nullptr;
        }
        if (obj) {
            s32 ref = static_cast<s32>(obj->mRefCount);
            if (ref > 0) {
                --ref;
                obj->mRefCount = ref;
                if (ref <= 0) {
                    *self->mAtvUnitHolder = gptr<void>::from_raw(0u);
                    const u32 dtor_fn = static_cast<u32>(obj->mVtable[7]);
                    botw::abi::call<void>(dtor_fn, obj, 3);
                }
            }
        }
        self->mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    }
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void GanonBeastFirstMessage::enter() {
#if BOTW_GUEST_LAYOUT
    if (static_cast<s32>(mState) == 5) {
        mIsActive = 0u;
        return;
    }
    *mMessageCounter = static_cast<s32>(*mMessageCounter) + 1;
    mIsActive = 1u;
    mInt58 = 0u;
    const s32 delay = static_cast<s32>(*static_cast<const be<s32>*>(mParams[1].get()));
    if (delay > 0) {
        mState = 1;
        mFloat54 = static_cast<f32>(delay);
        return;
    }
    botw::abi::call<void>(0x029bc5dcu, this);
#endif
}

void GanonBeastFirstMessage::calc() {
#if BOTW_GUEST_LAYOUT
    auto resolve_obj = [this]() -> RefObjView* {
        if (!mAtvUnitHolder)
            return nullptr;
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1017c290u;
        }
        if (obj) {
            const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
            if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
                obj = nullptr;
        }
        return obj;
    };

    RefObjView* obj = resolve_obj();
    if (!obj || static_cast<s32>(obj->mRefCount) <= 0) {
        mState = 5;
        return;
    }

    const u32 state = static_cast<u32>(static_cast<s32>(mState));
    if (state == 1u || state == 3u) {
        const f32 step = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x1017c300u));
        botw::abi::call<void>(0x0379241cu, &mFloat54, step);
        const f32 threshold = static_cast<f32>(*botw::guest_to_host<be<f32>>(0x1017c2f0u));
        if (!(static_cast<f32>(mFloat54) > threshold))
            botw::abi::call<void>(0x029bc5dcu, this);
    } else if (state == 2u) {
        RefObjView* obj2 = resolve_obj();
        void* float_ptr = obj2 ? static_cast<void*>(&obj2->mFloat4) : nullptr;
        if (botw::abi::call<s32>(0x02b572acu, float_ptr) == 0) {
            const s32 delay = static_cast<s32>(*static_cast<const be<s32>*>(mParams[3].get()));
            if (delay > 0) {
                mState = 3;
                mFloat54 = static_cast<f32>(delay);
            } else {
                botw::abi::call<void>(0x029bc5dcu, this);
            }
        }
    }

    if (mIsActive != 0 && static_cast<s32>(mState) == 4) {
        *mMessageCounter = static_cast<s32>(*mMessageCounter) - 1;
        mIsActive = 0;
    }
#endif
}

void GanonBeastFirstMessage::leave() {
    const u8 active = mIsActive;
    if (*mResetOnLeaveParam != 0) {
        if (static_cast<s32>(mState) >= 2)
            mState = 5;
    }
    if (active == 0)
        return;
    if (static_cast<s32>(mState) > 4)
        return;
    *mMessageCounter = static_cast<s32>(*mMessageCounter) - 1;
    mIsActive = 0;
}

BOTW_EXPORT(0x029bc210, &GanonBeastFirstMessage::construct);
BOTW_EXPORT(0x029bc368, &GanonBeastFirstMessage::destroy);
BOTW_EXPORT(0x029bc474, &GanonBeastFirstMessage::init_);
BOTW_EXPORT(0x029bc814, &GanonBeastFirstMessage::enter);
BOTW_EXPORT(0x029bc8c4, &GanonBeastFirstMessage::calc);
BOTW_EXPORT(0x029bcac0, &GanonBeastFirstMessage::leave);

} // namespace uking::behavior
