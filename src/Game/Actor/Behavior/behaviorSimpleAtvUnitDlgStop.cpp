// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSimpleAtvUnitDlgStop.h"
#include "Game/Actor/Behavior/behaviorCommon.h"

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

bool SimpleAtvUnitDlgStop::init_(void* heap) {
#if BOTW_GUEST_LAYOUT
    auto* holder = mAtvUnitParam.get();
    mAtvUnitHolder = gptr<gptr<void>>::from_raw(0u);
    if (!holder)
        return false;

    auto* obj = static_cast<RefObjView*>(holder->get());
    if (!obj) {
        obj = botw::abi::call<RefObjView*>(0x0308e5a0u, 24u, heap, 4u);
        if (!obj)
            return false;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x1018282cu);
        obj->mInt8 = 0;
        obj->mIntC = -1;
        obj->mFloat4 = 0.0f;
        obj->mByte10 = 0;
        obj->mRefCount = 1;
        obj->mVtable = gptr<const be<u32>>::from_raw(0x1018284cu);
        *holder = gptr<void>::from_raw(botw::host_to_guest(obj));
        mAtvUnitHolder = gptr<gptr<void>>::from_raw(botw::host_to_guest(holder));
        return true;
    }

    auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
    auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *rtti = 0x1018280cu;
    }
    const u32 check_fn = static_cast<u32>(obj->mVtable[3]);
    if (botw::abi::call<s32>(check_fn, obj, rtti) == 0)
        return false;

    obj->mRefCount = static_cast<s32>(obj->mRefCount) + 1;
    mAtvUnitHolder = gptr<gptr<void>>::from_raw(botw::host_to_guest(holder));
    return true;
#else
    (void)heap;
    return false;
#endif
}

void SimpleAtvUnitDlgStop::destroy(SimpleAtvUnitDlgStop* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if (self->mAtvUnitHolder) {
        auto* guard = botw::guest_to_host<be<u32>>(0x10488980u);
        auto* rtti = botw::guest_to_host<be<u32>>(0x10488984u);
        auto* obj = static_cast<RefObjView*>(self->mAtvUnitHolder->get());
        if (static_cast<u32>(*guard) == 0u) {
            *guard = 1u;
            *rtti = 0x1018280cu;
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

void SimpleAtvUnitDlgStop::enter() {
#if BOTW_GUEST_LAYOUT
    static constexpr RuntimeType kDialogUnitType{0x10488980u, 0x10488984u, 0x1018280cu};
    static constexpr s32 kUnitVtableOffset = 0x00;

    const auto* holder = detail::ptrOf(mAtvUnitHolder);
    if (holder == nullptr)
        return;
    const auto* unit =
        dynamicCast<RefObjView, kDialogUnitType, kUnitVtableOffset>(detail::ptrOf(*holder));
    if (unit == nullptr || static_cast<s32>(unit->mRefCount) <= 0)
        return;

    auto* dialog = dynamicCast<RefObjView, kDialogUnitType, kUnitVtableOffset>(
        detail::ptrOf(*detail::ptrOf(mAtvUnitHolder)));
    botw::abi::call<void>(0x02b57278u, dialog != nullptr ? &dialog->mFloat4 : nullptr);
#endif
}

BOTW_EXPORT(0x029db99c, &SimpleAtvUnitDlgStop::enter);
BOTW_EXPORT(0x029db730, &SimpleAtvUnitDlgStop::destroy);
BOTW_EXPORT(0x029db83c, &SimpleAtvUnitDlgStop::init_);

} // namespace uking::behavior
