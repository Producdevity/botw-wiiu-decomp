// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace al {
class ByamlIter;
} // namespace al

namespace ksys::eft {

class InfoData {
  public:
    static constexpr u32 kOperatorNew = 0x0308e578u;
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kResHandleDtor = 0x037e6024u;
    static constexpr u32 kTryGetStringByKey = 0x0396c384u;

    static void destroy(InfoData* self, s32 flags);
    sead::SafeString* getEffectSettingUserName(sead::SafeString* out,
                                               const al::ByamlIter* iter) const;

    BOTW_PAD(0x00, 0x10);
    gptr<al::ByamlIter> mIter;
    u8 mResHandle[0x30];
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};
BOTW_CHECK_OFFSET(InfoData, mIter, 0x10);
BOTW_CHECK_OFFSET(InfoData, mResHandle, 0x14);
BOTW_CHECK_OFFSET(InfoData, mVtable, 0x44);

void InfoData::destroy(InfoData* self, s32 flags) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x1032b7e0u);
    botw::abi::call<void>(kOperatorDelete, static_cast<al::ByamlIter*>(self->mIter));
    botw::abi::call<void>(kResHandleDtor, self->mResHandle, 2u);
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)flags;
#endif
}

sead::SafeString* InfoData::getEffectSettingUserName(sead::SafeString* out,
                                                     const al::ByamlIter* iter) const {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<gptr<const char>> val(gptr<const char>::from_raw(0x1032b7b0u));
    botw::abi::call<bool>(kTryGetStringByKey, iter, val.ptr(),
                          botw::guest_to_host<const char>(0x1032b7b8u));
    gptr<const char> str = *val;
    if (!out)
        out = botw::abi::call<sead::SafeString*>(kOperatorNew, 8u);
    if (out) {
        out->mStringTop = str;
        out->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
    }
    return out;
#else
    (void)iter;
    return out;
#endif
}

BOTW_EXPORT(0x0387fa4c, &InfoData::destroy);
BOTW_EXPORT(0x0387fc5c, &InfoData::getEffectSettingUserName);

} // namespace ksys::eft
