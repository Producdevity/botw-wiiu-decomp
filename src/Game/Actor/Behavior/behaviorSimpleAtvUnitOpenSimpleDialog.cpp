// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitOpenSimpleDialog.h"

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

bool SimpleAtvUnitOpenSimpleDialog::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    const u32 holder_raw = static_cast<u32>(mState38);
    mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    if (holder_raw == 0u)
        return false;

    auto* holder = botw::guest_to_host<gptr<void>>(holder_raw);
    auto* obj = static_cast<RefObjView*>(holder->get());
    if (!obj) {
        obj = botw::abi::call<RefObjView*>(0x0308e5a0u, 24u, heap, 4u);
        if (!obj)
            return false;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x10182d70u);
        obj->mInt8 = 0;
        obj->mIntC = -1;
        obj->mFloat4 = 0.0f;
        obj->mByte10 = 0;
        obj->mRefCount = 1;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x10182da0u);
        *holder = gptr<void>::from_raw(botw::host_to_guest(obj));
        mAtvUnitHolder = gptr<gptr<void>>::from_raw(holder_raw);
        mIsOpened = 0;
        return true;
    }

    auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x10182dc0u;
    }
    const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
        return false;

    obj->mRefCount = static_cast<s32>(obj->mRefCount) + 1;
    mIsOpened = 0;
    mAtvUnitHolder = gptr<gptr<void>>::from_raw(holder_raw);
    return true;
#else
    (void)heap;
    return false;
#endif
}

void SimpleAtvUnitOpenSimpleDialog::enter() {
#if BOTW_GUEST_LAYOUT
    if (mIsOpened != 0)
        return;
    const auto* vtbl = reinterpret_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 fn = static_cast<u32>(vtbl[0x84u / 4u]);
    botw::abi::call<void>(fn, this);
#endif
}

BOTW_EXPORT(0x029dd1dc, &SimpleAtvUnitOpenSimpleDialog::enter);

void SimpleAtvUnitOpenSimpleDialog::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* vtable = static_cast<const be<u32>*>(static_cast<const void*>(mVtable));
    const u32 check_fn = static_cast<u32>(vtable[0x7cu / 4u]);
    if (botw::abi::call<s32>(check_fn, this) != 0)
        return;
    if (mIsOpened != 0 || mIsReady != 0)
        return;
    if (static_cast<f32>(mWaitTimer) > 0.0f)
        botw::abi::call<void>(0x0379241cu, &mWaitTimer, -1.0f);
    else
        botw::abi::call<void>(0x029dd1f8u, this);
#endif
}

BOTW_EXPORT(0x029dd380, &SimpleAtvUnitOpenSimpleDialog::calc);

SimpleAtvUnitOpenSimpleDialog*
SimpleAtvUnitOpenSimpleDialog::construct(SimpleAtvUnitOpenSimpleDialog* self, const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SimpleAtvUnitOpenSimpleDialog*>(
            kOperatorNew, static_cast<u32>(sizeof(SimpleAtvUnitOpenSimpleDialog)));
    if (self) {
        botw::abi::call<void>(kBehaviorCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(0x10182e40u);
        for (s32 i = 0; i < 5; ++i)
            self->mParams[i] = gptr<void>::from_raw(0u);
        self->mStrA.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mStrA.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mStrB.mStringTop = gptr<const char>::from_raw(0x10263a00u);
        self->mStrB.mVtable = gptr<const void>::from_raw(0x10263910u);
        self->mState38 = 0u;
        self->mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
        self->mWaitTimer = 0.0f;
        self->mIsReady = 0;
        self->mIsOpened = 0;
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool SimpleAtvUnitOpenSimpleDialog::updateForPreDelete() {
#if BOTW_GUEST_LAYOUT
    if (mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x10182dc0u;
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
                    *mAtvUnitHolder = gptr<void>::from_raw(0u);
                    const u32 dtor_fn = static_cast<u32>(obj->mVtable[7]);
                    botw::abi::call<void>(dtor_fn, obj, 3);
                }
            }
        }
        mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    }
#endif
    return true;
}

void SimpleAtvUnitOpenSimpleDialog::destroy(SimpleAtvUnitOpenSimpleDialog* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if (self->mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(self->mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x10182dc0u;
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

BOTW_EXPORT(0x029dce50, &SimpleAtvUnitOpenSimpleDialog::construct);
BOTW_EXPORT(0x029dcf60, &SimpleAtvUnitOpenSimpleDialog::destroy);
BOTW_EXPORT(0x029dd06c, &SimpleAtvUnitOpenSimpleDialog::init_);
BOTW_EXPORT(0x029dd74c, &SimpleAtvUnitOpenSimpleDialog::updateForPreDelete);

} // namespace uking::behavior
