// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::evt {

struct InfoDataSub {
    BOTW_PAD(0x00, 0xac);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_OFFSET(InfoDataSub, mVtable, 0xac);

class InfoData {
  public:
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kResHandleDtor = 0x037e6024u;

    static void destroy(InfoData* self, s32 flags);
    bool getSceneChangeEventTraverseLimit(const sead::SafeString& name) const;

    BOTW_PAD(0x00, 0x10);
    gptr<void> mIter;
    u8 mResHandle[0x30];
    gptr<InfoDataSub> mSub;
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_OFFSET(InfoData, mIter, 0x10);
BOTW_CHECK_OFFSET(InfoData, mResHandle, 0x14);
BOTW_CHECK_OFFSET(InfoData, mSub, 0x44);
BOTW_CHECK_OFFSET(InfoData, mVtable, 0x48);

void InfoData::destroy(InfoData* self, s32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10290b48u);
    botw::abi::call<void>(kOperatorDelete, static_cast<void*>(self->mIter));
    InfoDataSub* sub = self->mSub;
    if (sub) {
        const u32 dtor_fn = *botw::guest_to_host<be<u32>>(sub->mVtable.raw() + 0x0cu);
        botw::abi::call<void>(dtor_fn, sub, 3u);
    }
    botw::abi::call<void>(kResHandleDtor, self->mResHandle, 2u);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)flags;
#endif
}

bool InfoData::getSceneChangeEventTraverseLimit(const sead::SafeString& name) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlIterCtor = 0x0396bd98u;
    constexpr u32 kGetEntry = 0x031c786cu;
    constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;

    botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(0x10290b18u));
    name.callAssureTermination();
    name.callAssureTermination();
    const u32 target_assure_fn =
        static_cast<u32>(*botw::guest_to_host<const be<u32>>(target->mVtable.raw() + 0x1cu));
    botw::abi::call<void>(target_assure_fn, target.ptr());

    const char* a = name.mStringTop.get();
    const char* b = target->mStringTop.get();
    bool equal = (a == b);
    if (!equal) {
        const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);
        for (u32 i = 0; i <= 0x80000u; ++i) {
            const u8 ca = static_cast<u8>(a[i]);
            const u8 cb = static_cast<u8>(b[i]);
            if (ca != cb)
                break;
            if (ca == nul) {
                equal = true;
                break;
            }
        }
    }
    if (equal)
        return true;

    struct ByamlIterStorage {
        u8 data[0x08];
    };
    botw::GuestLocal<ByamlIterStorage> iter;
    botw::abi::call<void>(kByamlIterCtor, iter.ptr());

    botw::GuestLocal<sead::SafeString> entry_point(sead::SafeString::fromGuestAddr(0x10290b14u));
    if (botw::abi::call<u32>(kGetEntry, this, iter.ptr(), &name, entry_point.ptr()) == 0)
        return false;

    const f32 threshold = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x10290b10u));
    botw::GuestLocal<be<f32>> limit(threshold);
    if (botw::abi::call<u32>(kByamlTryGetFloatByKey, iter.ptr(), limit.ptr(),
                             botw::guest_to_host<const char>(0x10290b28u)) == 0) {
        return false;
    }

    return static_cast<f32>(*limit) > threshold;
#else
    (void)name;
    return false;
#endif
}

BOTW_EXPORT(0x031c7698, &InfoData::destroy);
BOTW_EXPORT(0x031c79b4, &InfoData::getSceneChangeEventTraverseLimit);

} // namespace ksys::evt
