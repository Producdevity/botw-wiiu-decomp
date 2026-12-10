// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::act {

class ActorParam {
  public:
    bool setPriority(const sead::SafeString& priority_name);

    BOTW_PAD(0x00, 0x60);
    be<s32> mPriority;
};
BOTW_CHECK_OFFSET(ActorParam, mPriority, 0x60);

bool ActorParam::setPriority(const sead::SafeString& priority_name) {
#if BOTW_GUEST_LAYOUT
    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);

    const auto equals = [&](u32 lit_addr) -> bool {
        botw::GuestLocal<sead::SafeString> lit(sead::SafeString::fromGuestAddr(lit_addr));
        priority_name.callAssureTermination();
        priority_name.callAssureTermination();
        const char* a = priority_name.mStringTop.get();
        lit->callAssureTermination();
        const char* b = lit->mStringTop.get();
        if (a == b)
            return true;
        for (u32 i = 0; i <= 0x80000u; ++i) {
            const u8 ca = static_cast<u8>(a[i]);
            const u8 cb = static_cast<u8>(b[i]);
            if (ca != cb)
                return false;
            if (ca == nul)
                return true;
        }
        return false;
    };

    if (equals(0x1030e170u)) {
        mPriority = 0;
        return true;
    }
    if (equals(0x1030e15cu)) {
        mPriority = 3;
        return true;
    }
    if (equals(0x1030e164u)) {
        mPriority = 2;
        return true;
    }
    if (equals(0x1030e180u)) {
        mPriority = 3;
        return true;
    }
    return false;
#else
    (void)priority_name;
    return false;
#endif
}

BOTW_EXPORT(0x037435a0, &ActorParam::setPriority);

} // namespace ksys::act
