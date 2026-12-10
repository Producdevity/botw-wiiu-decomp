// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Map/mapObject.h"

namespace ksys::map {

f32 Object::getTraverseDist(const be<u32>* actor_flags, bool double_extra, u32 unused,
                            bool skip_extra) const {
    (void)unused;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<be<f32>> extra(*botw::guest_to_host<be<f32>>(0x10284ee8u));
    if (((static_cast<u16>(mFlags6) >> 10) & 1u) != 0u && !skip_extra) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10284f38u));
        botw::abi::call<bool>(MubinIter::kTryGetParamFloatByKey, &mMubinIter, extra.ptr(),
                              key.ptr());
        if (double_extra)
            *extra = static_cast<f32>(*extra) + static_cast<f32>(*extra);
    }

    const u32 flags = static_cast<u32>(*actor_flags);
    if ((flags & 0x1000u) != 0u)
        return static_cast<f32>(*extra);

    if ((flags & 0x0400u) != 0u || (flags & 0x0200u) != 0u || (flags & 0x4000u) != 0u ||
        (flags & 0x0800u) != 0u) {
        return static_cast<f32>(mTraverseDist) + static_cast<f32>(*extra);
    }

    if ((flags & 0x2000u) != 0u)
        return static_cast<f32>(mTraverseDist);

    return static_cast<f32>(mTraverseDist) + static_cast<f32>(*extra);
#else
    (void)actor_flags;
    (void)double_extra;
    (void)skip_extra;
    return static_cast<f32>(mTraverseDist);
#endif
}

BOTW_EXPORT(0x03137d50, &Object::getTraverseDist);

} // namespace ksys::map
