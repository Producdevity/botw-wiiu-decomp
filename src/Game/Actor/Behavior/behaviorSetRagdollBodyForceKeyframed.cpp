// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorSetRagdollBodyForceKeyframed.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct PrintFormatterBuf {
    u8 mData[0x20];
};
BOTW_CHECK_SIZE(PrintFormatterBuf, 0x20);

struct PrintFormatterView {
    BOTW_PAD(0x00, 0x04);
    gptr<void> mOutput;
};
BOTW_CHECK_OFFSET(PrintFormatterView, mOutput, 0x04);

struct FormatSpecBuf {
    char mData[0x20];
};
BOTW_CHECK_SIZE(FormatSpecBuf, 0x20);
#endif
} // namespace

void SetRagdollBodyForceKeyframed::loadParams() {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::FixedSafeString<64>> key;
    key->mStringTop = key->mBuffer;
    key->mVtable = gptr<const void>::from_raw(0x10263950u);
    key->mBufferSize = 64;
    botw::abi::call<void>(0x030b0fbcu, key.ptr());
    key->mBuffer[0] = static_cast<char>(*botw::guest_to_host<u8>(0x10263a00u));
    key->mVtable = gptr<const void>::from_raw(0x10181e8cu);

    botw::GuestLocal<PrintFormatterBuf> fmt_buf;
    botw::GuestLocal<FormatSpecBuf> spec_buf;
    botw::GuestLocal<be<s32>> idx_val;

    for (s32 i = 0; i < 2; ++i) {
        auto* fmt = botw::abi::call<void*>(0x030afd4cu, fmt_buf.ptr(), key.ptr());
        auto* fmt_view = botw::abi::call<PrintFormatterView*>(0x030afc14u, fmt, 0x10181ec4u);
        *idx_val = i;
        if (botw::abi::call<s32>(0x030af5b4u, fmt_view, spec_buf.ptr()) != 0) {
            const char* spec = spec_buf->mData[0] != '\0' ? spec_buf->mData : nullptr;
            botw::abi::call<void>(0x030b06f8u, idx_val.ptr(), spec,
                                  static_cast<void*>(fmt_view->mOutput));
        }
        botw::abi::call<void>(0x030af868u, fmt_view);
        botw::abi::call<void>(0x030af204u, fmt_buf->mData + 0x14, 0);
        botw::abi::call<void>(0x030ff740u, this, &mBodyNames[i], key.ptr());
    }
#endif
}

BOTW_EXPORT(0x029d8ecc, &SetRagdollBodyForceKeyframed::loadParams);

void SetRagdollBodyForceKeyframed::destroy(SetRagdollBodyForceKeyframed* self, u32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    botw::abi::call<void>(0x0420cd64u, &self->mBodyNames[0], 2u, 8u, 0x029d904cu, 0u, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void SetRagdollBodyForceKeyframed::enter() {
#if BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < 2; ++i) {
        if (mBodyNames[i].cstr()[0] != '\0')
            botw::abi::call<void>(0x02959e74u, mActor.raw(), &mBodyNames[i], 1u);
    }
#endif
}

void SetRagdollBodyForceKeyframed::leave() {
#if BOTW_GUEST_LAYOUT
    for (s32 i = 0; i < 2; ++i) {
        if (mBodyNames[i].cstr()[0] != '\0')
            botw::abi::call<void>(0x02959e74u, mActor.raw(), &mBodyNames[i], 0u);
    }
#endif
}

BOTW_EXPORT(0x029d8d10, &SetRagdollBodyForceKeyframed::destroy);
BOTW_EXPORT(0x029d8d80, &SetRagdollBodyForceKeyframed::enter);
BOTW_EXPORT(0x029d8e28, &SetRagdollBodyForceKeyframed::leave);

} // namespace uking::behavior
