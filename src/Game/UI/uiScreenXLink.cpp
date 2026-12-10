// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace uking::ui {

namespace {

constexpr u32 kXLinkKillAllAddr = 0x03b9f6bcu;
constexpr u32 kXLinkEmitByNameAddr = 0x03b91130u;
constexpr u32 kLayoutMatchTagAddr = 0x03c49d3cu;
constexpr u32 kSafeStringCopyCStrAddr = 0x030b19b4u;
constexpr u32 kSafeStringAppendCStrAddr = 0x030b1ee0u;
constexpr u32 kAppendPaneNameAddr = 0x03a46dccu;
constexpr u32 kFormatPaneActionNameAddr = 0x03a46e84u;
#if BOTW_GUEST_LAYOUT
constexpr u32 kNullCharAddr = 0x10263a00u;
#endif

struct AnimSlot {
    gptr<void> mAnim;
    BOTW_PAD(0x04, 0x04);
    u8 mActive;
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(AnimSlot, 0x0c);

struct PaneEntry {
    gptr<u8> mPane;
    BOTW_PAD(0x04, 0x04);
    gptr<const char> mName;
};
BOTW_CHECK_SIZE(PaneEntry, 0x0c);

struct ScreenXLinkController {
    gptr<const void> mVtable;
    BOTW_PAD(0x04, 0x04);
    gptr<void> mUserInstance;
    be<s32> mPaneCount;
    gptr<PaneEntry> mPanes;
    BOTW_PAD(0x14, 0x04);
    gptr<AnimSlot> mAnimSlots;
    be<u16> mAnimCount;
    BOTW_PAD(0x1e, 0x02);
};
BOTW_CHECK_OFFSET(ScreenXLinkController, mUserInstance, 0x08);
BOTW_CHECK_OFFSET(ScreenXLinkController, mPaneCount, 0x0c);
BOTW_CHECK_OFFSET(ScreenXLinkController, mPanes, 0x10);
BOTW_CHECK_OFFSET(ScreenXLinkController, mAnimSlots, 0x18);
BOTW_CHECK_OFFSET(ScreenXLinkController, mAnimCount, 0x1c);

struct XLinkOwner {
    BOTW_PAD(0x00, 0x8c);
    gptr<u8> mControllerBase;
};
BOTW_CHECK_OFFSET(XLinkOwner, mControllerBase, 0x8c);

struct ActionTarget {
    BOTW_PAD(0x00, 0x08);
    gptr<void> mFirstPart;
    gptr<u8> mSecondPart;
    BOTW_PAD(0x10, 0x0e);
    be<u16> mFlags;
    BOTW_PAD(0x20, 0x14);
    gptr<void> mAltSecond;
    gptr<void> mAltFirst;
};
BOTW_CHECK_OFFSET(ActionTarget, mFirstPart, 0x08);
BOTW_CHECK_OFFSET(ActionTarget, mSecondPart, 0x0c);
BOTW_CHECK_OFFSET(ActionTarget, mFlags, 0x1e);
BOTW_CHECK_OFFSET(ActionTarget, mAltSecond, 0x34);
BOTW_CHECK_OFFSET(ActionTarget, mAltFirst, 0x38);

struct LocalFixedString256 {
    gptr<char> mStringTop;
    be<u32> mVtable;
    be<s32> mBufferSize;
    char mBuffer[256];
};
BOTW_CHECK_SIZE(LocalFixedString256, 0x10c);

[[maybe_unused]] void* resolveUserInstance(const XLinkOwner* owner) {
#if BOTW_GUEST_LAYOUT
    u32 base = owner->mControllerBase.raw();
    if (base != 0u)
        base -= 4u;
    return *botw::guest_to_host<gptr<void>>(base + 8u);
#else
    u8* base = owner->mControllerBase;
    if (base != nullptr)
        base -= 4;
    return *reinterpret_cast<gptr<void>*>(base + 8);
#endif
}

[[maybe_unused]] void initLocalString256(LocalFixedString256* str) {
    str->mStringTop = str->mBuffer;
    str->mVtable = 0u;
    str->mBufferSize = 256;
#if BOTW_GUEST_LAYOUT
    str->mBuffer[0] = static_cast<char>(*botw::guest_to_host<u8>(kNullCharAddr));
#else
    str->mBuffer[0] = '\0';
#endif
}

[[maybe_unused]] void resetAnimXLink(ScreenXLinkController* self) {
    botw::abi::call<void>(kXLinkKillAllAddr, static_cast<void*>(self->mUserInstance), 1);
    const u16 count = static_cast<u16>(self->mAnimCount);
    AnimSlot* slots = self->mAnimSlots;
    for (u16 i = 0; i < count; ++i)
        slots[i].mActive = 0;
}

template <u32 CompareFnAddr>
[[maybe_unused]] void* findPaneByName(const ScreenXLinkController* self, const void* name) {
    const u32 count = static_cast<u32>(static_cast<s32>(self->mPaneCount));
#if BOTW_GUEST_LAYOUT
    const u32 begin_raw = self->mPanes.raw();
    const u32 end_raw = begin_raw + count * static_cast<u32>(sizeof(PaneEntry));
    for (u32 it_raw = begin_raw; it_raw != end_raw; it_raw += static_cast<u32>(sizeof(PaneEntry))) {
        const auto* it = botw::guest_to_host<const PaneEntry>(it_raw);
        if (botw::abi::call<s32>(CompareFnAddr, name, static_cast<const char*>(it->mName)) != 0)
            return botw::guest_to_host<u8>(it->mPane.raw() + 0x48u);
    }
#else
    const PaneEntry* entries = self->mPanes;
    for (u32 i = 0; i < count; ++i) {
        if (botw::abi::call<s32>(CompareFnAddr, name, static_cast<const char*>(entries[i].mName)) !=
            0)
            return static_cast<u8*>(entries[i].mPane) + 0x48;
    }
#endif
    return nullptr;
}

template <u32 TagStrAddr>
[[maybe_unused]] void countTagMatches(const void* /*self*/, const void* item, be<s32>* out_count) {
#if BOTW_GUEST_LAYOUT
    const void* tag = botw::guest_to_host<const void>(TagStrAddr);
#else
    (void)TagStrAddr;
    const void* tag = nullptr;
#endif
    if (botw::abi::call<s32>(kLayoutMatchTagAddr, item, tag) != 0)
        *out_count = static_cast<s32>(*out_count) + 1;
}

template <u32 PrefixStrAddr>
[[maybe_unused]] void emitScreenXLink(const XLinkOwner* self, const ActionTarget* target,
                                      const char* suffix) {
    botw::GuestLocal<LocalFixedString256> name_buf;
    initLocalString256(name_buf.ptr());
#if BOTW_GUEST_LAYOUT
    const char* prefix = botw::guest_to_host<const char>(PrefixStrAddr);
#else
    (void)PrefixStrAddr;
    const char* prefix = "";
#endif
    botw::abi::call<void>(kSafeStringCopyCStrAddr, name_buf.ptr(), prefix, -1);
    botw::abi::call<void>(kAppendPaneNameAddr, name_buf.ptr(),
                          static_cast<void*>(target->mAltFirst),
                          static_cast<void*>(target->mAltSecond));
    botw::abi::call<void>(kSafeStringAppendCStrAddr, name_buf.ptr(), suffix, -1);
    void* user = resolveUserInstance(self);
    if (user != nullptr)
        botw::abi::call<void>(kXLinkEmitByNameAddr, user, static_cast<char*>(name_buf->mStringTop));
}

template <u32 FallbackPrefixAddr>
[[maybe_unused]] void emitScreenXLinkWithFallback(const XLinkOwner* self,
                                                  const ActionTarget* target, const char* suffix) {
    botw::GuestLocal<LocalFixedString256> name_buf;
    initLocalString256(name_buf.ptr());
    void* first = target->mFirstPart;
    u8* second = target->mSecondPart;
    if ((static_cast<u16>(target->mFlags) & 0x2000u) != 0)
        second = *reinterpret_cast<gptr<u8>*>(second + 0x50);
    botw::abi::call<void>(kFormatPaneActionNameAddr, name_buf.ptr(), first, second);
    botw::abi::call<void>(kSafeStringAppendCStrAddr, name_buf.ptr(), suffix, -1);

    void* user = resolveUserInstance(self);
    bool matched = false;
    if (user != nullptr) {
        const u64 res = botw::abi::call<u64>(kXLinkEmitByNameAddr, user,
                                             static_cast<char*>(name_buf->mStringTop));
        const u32 event_addr = static_cast<u32>(res >> 32);
        const u32 create_id = static_cast<u32>(res & 0xffffffffu);
        if (event_addr != 0u) {
#if BOTW_GUEST_LAYOUT
            const u32 stored_id = *botw::guest_to_host<const be<u32>>(event_addr + 0x0cu);
            matched = (stored_id == create_id);
#else
            (void)create_id;
            matched = true;
#endif
        }
    }
    if (matched)
        return;

#if BOTW_GUEST_LAYOUT
    const char* fallback = botw::guest_to_host<const char>(FallbackPrefixAddr);
#else
    (void)FallbackPrefixAddr;
    const char* fallback = "";
#endif
    botw::abi::call<void>(kSafeStringCopyCStrAddr, name_buf.ptr(), fallback, -1);
    botw::abi::call<void>(kSafeStringAppendCStrAddr, name_buf.ptr(), suffix, -1);
    void* fallback_user = resolveUserInstance(self);
    if (fallback_user != nullptr) {
        botw::abi::call<void>(kXLinkEmitByNameAddr, fallback_user,
                              static_cast<char*>(name_buf->mStringTop));
    }
}

} // namespace

BOTW_EXPORT(0x02f3a1a0, &resetAnimXLink);
BOTW_EXPORT(0x02f3c0b4, &resetAnimXLink);
BOTW_EXPORT(0x02f43708, &resetAnimXLink);
BOTW_EXPORT(0x02f4aeac, &resetAnimXLink);
BOTW_EXPORT(0x02f4f44c, &resetAnimXLink);
BOTW_EXPORT(0x02f5adb8, &resetAnimXLink);
BOTW_EXPORT(0x02f6d2a4, &resetAnimXLink);
BOTW_EXPORT(0x02f6f5ac, &resetAnimXLink);
BOTW_EXPORT(0x02f79424, &resetAnimXLink);
BOTW_EXPORT(0x02f7c094, &resetAnimXLink);
BOTW_EXPORT(0x02f7df28, &resetAnimXLink);
BOTW_EXPORT(0x02f830d8, &resetAnimXLink);
BOTW_EXPORT(0x02f847b8, &resetAnimXLink);
BOTW_EXPORT(0x02f85d74, &resetAnimXLink);
BOTW_EXPORT(0x02f86e7c, &resetAnimXLink);
BOTW_EXPORT(0x02f8a0b8, &resetAnimXLink);
BOTW_EXPORT(0x02f8bc1c, &resetAnimXLink);
BOTW_EXPORT(0x02f8cee8, &resetAnimXLink);
BOTW_EXPORT(0x02f8e324, &resetAnimXLink);
BOTW_EXPORT(0x02f90210, &resetAnimXLink);
BOTW_EXPORT(0x02f926d8, &resetAnimXLink);
BOTW_EXPORT(0x02f954fc, &resetAnimXLink);
BOTW_EXPORT(0x02f96504, &resetAnimXLink);
BOTW_EXPORT(0x02f987bc, &resetAnimXLink);
BOTW_EXPORT(0x02f9a578, &resetAnimXLink);
BOTW_EXPORT(0x02f9c164, &resetAnimXLink);
BOTW_EXPORT(0x02f9da54, &resetAnimXLink);
BOTW_EXPORT(0x02f9e854, &resetAnimXLink);
BOTW_EXPORT(0x02f9f868, &resetAnimXLink);
BOTW_EXPORT(0x02fa3830, &resetAnimXLink);
BOTW_EXPORT(0x02fa4c78, &resetAnimXLink);
BOTW_EXPORT(0x02fa6028, &resetAnimXLink);
BOTW_EXPORT(0x02fa748c, &resetAnimXLink);
BOTW_EXPORT(0x02fa91b4, &resetAnimXLink);
BOTW_EXPORT(0x02faa444, &resetAnimXLink);
BOTW_EXPORT(0x02fab244, &resetAnimXLink);
BOTW_EXPORT(0x02fac100, &resetAnimXLink);
BOTW_EXPORT(0x02fae52c, &resetAnimXLink);
BOTW_EXPORT(0x02fb70a8, &resetAnimXLink);
BOTW_EXPORT(0x02fb91c4, &resetAnimXLink);
BOTW_EXPORT(0x02fba59c, &resetAnimXLink);
BOTW_EXPORT(0x02fc60a8, &resetAnimXLink);
BOTW_EXPORT(0x02fcbabc, &resetAnimXLink);
BOTW_EXPORT(0x02fcde7c, &resetAnimXLink);
BOTW_EXPORT(0x02fd1f18, &resetAnimXLink);
BOTW_EXPORT(0x02fd385c, &resetAnimXLink);
BOTW_EXPORT(0x02fd5538, &resetAnimXLink);
BOTW_EXPORT(0x02fd7c78, &resetAnimXLink);
BOTW_EXPORT(0x02fd9034, &resetAnimXLink);
BOTW_EXPORT(0x02fdd7f8, &resetAnimXLink);
BOTW_EXPORT(0x02fdee94, &resetAnimXLink);
BOTW_EXPORT(0x02fdfdd4, &resetAnimXLink);
BOTW_EXPORT(0x02fe7978, &resetAnimXLink);
BOTW_EXPORT(0x02fe9390, &resetAnimXLink);
BOTW_EXPORT(0x02feadd0, &resetAnimXLink);
BOTW_EXPORT(0x02ff9468, &resetAnimXLink);
BOTW_EXPORT(0x02ffcacc, &resetAnimXLink);
BOTW_EXPORT(0x02ffe394, &resetAnimXLink);
BOTW_EXPORT(0x030005a8, &resetAnimXLink);
BOTW_EXPORT(0x03007200, &resetAnimXLink);
BOTW_EXPORT(0x0300c828, &resetAnimXLink);
BOTW_EXPORT(0x0300d754, &resetAnimXLink);
BOTW_EXPORT(0x0300e570, &resetAnimXLink);
BOTW_EXPORT(0x0300fb1c, &resetAnimXLink);
BOTW_EXPORT(0x03012c54, &resetAnimXLink);
BOTW_EXPORT(0x030157f4, &resetAnimXLink);
BOTW_EXPORT(0x0301a9bc, &resetAnimXLink);
BOTW_EXPORT(0x0301ed70, &resetAnimXLink);
BOTW_EXPORT(0x03020b2c, &resetAnimXLink);
BOTW_EXPORT(0x030228a8, &resetAnimXLink);
BOTW_EXPORT(0x030281ec, &resetAnimXLink);
BOTW_EXPORT(0x0302eda4, &resetAnimXLink);
BOTW_EXPORT(0x030311ec, &resetAnimXLink);
BOTW_EXPORT(0x03038b84, &resetAnimXLink);
BOTW_EXPORT(0x0303d29c, &resetAnimXLink);
BOTW_EXPORT(0x0303ed50, &resetAnimXLink);
BOTW_EXPORT(0x0304303c, &resetAnimXLink);
BOTW_EXPORT(0x03044424, &resetAnimXLink);
BOTW_EXPORT(0x030601d0, &resetAnimXLink);
BOTW_EXPORT(0x035ecc28, &resetAnimXLink);
BOTW_EXPORT(0x035ed984, &resetAnimXLink);
BOTW_EXPORT(0x035ef228, &resetAnimXLink);
BOTW_EXPORT(0x035f1a80, &resetAnimXLink);
BOTW_EXPORT(0x035f31a8, &resetAnimXLink);
BOTW_EXPORT(0x035f5ea0, &resetAnimXLink);
BOTW_EXPORT(0x035f70b4, &resetAnimXLink);
BOTW_EXPORT(0x035fa2a0, &resetAnimXLink);
BOTW_EXPORT(0x035fc4f0, &resetAnimXLink);
BOTW_EXPORT(0x03601ce0, &resetAnimXLink);
BOTW_EXPORT(0x03604a04, &resetAnimXLink);
BOTW_EXPORT(0x0360870c, &resetAnimXLink);
BOTW_EXPORT(0x0360c064, &resetAnimXLink);
BOTW_EXPORT(0x03615a48, &resetAnimXLink);
BOTW_EXPORT(0x02f3a3d8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f3c4d4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f446ec, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f4b9b0, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f4f520, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f5bec0, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f6e248, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f6f684, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f7aa78, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f7c174, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f7e4e8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f8387c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f848a0, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f86000, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f86f5c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f8a1ac, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f8bee8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f8d324, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f8e408, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f90448, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f92b64, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f955ec, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f965ec, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f9889c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f9a9c4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f9c398, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f9db30, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f9e940, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f9f950, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fa3dac, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fa4d58, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fa62dc, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fa756c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fa93ec, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02faa530, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fab330, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fac1ec, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fae7d8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fb7bcc, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fb92a4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fba67c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fc6d98, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fcc25c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fce0b4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fd23f4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fd3b0c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fd562c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fd827c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fd911c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fddde4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fdef70, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fdfea8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fe7e04, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02fe9464, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02feb250, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02ff9b40, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02ffd27c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02ffe47c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x030007e0, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03007780, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0300c914, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0300d834, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0300e64c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0300fdbc, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x030130d8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03015c68, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0301b174, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0301f590, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03020c14, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0302298c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03028f7c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0302fc8c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x030314a0, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x030391c0, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0303dbd8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0303f008, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x030432e8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03044508, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03060350, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035ece28, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035edb88, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035ef5dc, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035f1fc8, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035f339c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035f62f4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035f72b4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035fa49c, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x035fca40, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03601ee0, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03604c18, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x03608e50, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x0360c6ac, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x036165f4, &findPaneByName<0x02f3ad7cu>);
BOTW_EXPORT(0x02f3a4f4, &countTagMatches<0x1022aa30u>);
BOTW_EXPORT(0x02f3c5f0, &countTagMatches<0x1022b34cu>);
BOTW_EXPORT(0x02f44818, &countTagMatches<0x1022bcd4u>);
BOTW_EXPORT(0x02f4bacc, &countTagMatches<0x1022cf08u>);
BOTW_EXPORT(0x02f4f63c, &countTagMatches<0x1022d9b4u>);
BOTW_EXPORT(0x02f5bfdc, &countTagMatches<0x1022e5b4u>);
BOTW_EXPORT(0x02f6e364, &countTagMatches<0x1022f724u>);
BOTW_EXPORT(0x02f6f7a0, &countTagMatches<0x1023089cu>);
BOTW_EXPORT(0x02f7aba4, &countTagMatches<0x10231370u>);
BOTW_EXPORT(0x02f7c290, &countTagMatches<0x102323ecu>);
BOTW_EXPORT(0x02f7e604, &countTagMatches<0x10232bacu>);
BOTW_EXPORT(0x02f83998, &countTagMatches<0x102333fcu>);
BOTW_EXPORT(0x02f849bc, &countTagMatches<0x10233e18u>);
BOTW_EXPORT(0x02f8611c, &countTagMatches<0x10234524u>);
BOTW_EXPORT(0x02f87078, &countTagMatches<0x10234becu>);
BOTW_EXPORT(0x02f8a2d8, &countTagMatches<0x10235390u>);
BOTW_EXPORT(0x02f8c004, &countTagMatches<0x10235d24u>);
BOTW_EXPORT(0x02f8d440, &countTagMatches<0x102366e4u>);
BOTW_EXPORT(0x02f8e524, &countTagMatches<0x10236dd8u>);
BOTW_EXPORT(0x02f90564, &countTagMatches<0x10237488u>);
BOTW_EXPORT(0x02f92c90, &countTagMatches<0x10237e8cu>);
BOTW_EXPORT(0x02f95708, &countTagMatches<0x102387b4u>);
BOTW_EXPORT(0x02f96708, &countTagMatches<0x102390acu>);
BOTW_EXPORT(0x02f989b8, &countTagMatches<0x10239768u>);
BOTW_EXPORT(0x02f9aae0, &countTagMatches<0x10239efcu>);
BOTW_EXPORT(0x02f9c4b4, &countTagMatches<0x1023a6ecu>);
BOTW_EXPORT(0x02f9dc4c, &countTagMatches<0x1023af14u>);
BOTW_EXPORT(0x02f9ea5c, &countTagMatches<0x1023b5e4u>);
BOTW_EXPORT(0x02f9fa6c, &countTagMatches<0x1023bc7cu>);
BOTW_EXPORT(0x02fa3ec8, &countTagMatches<0x1023c3e0u>);
BOTW_EXPORT(0x02fa4e74, &countTagMatches<0x1023d3a4u>);
BOTW_EXPORT(0x02fa63f8, &countTagMatches<0x1023dabcu>);
BOTW_EXPORT(0x02fa7688, &countTagMatches<0x1023e1acu>);
BOTW_EXPORT(0x02fa9508, &countTagMatches<0x1023e870u>);
BOTW_EXPORT(0x02faa64c, &countTagMatches<0x1023f12cu>);
BOTW_EXPORT(0x02fab44c, &countTagMatches<0x1023f7ecu>);
BOTW_EXPORT(0x02fac308, &countTagMatches<0x1023fe9cu>);
BOTW_EXPORT(0x02fae8f4, &countTagMatches<0x10240594u>);
BOTW_EXPORT(0x02fb7ce8, &countTagMatches<0x10241028u>);
BOTW_EXPORT(0x02fb93c0, &countTagMatches<0x10241b4cu>);
BOTW_EXPORT(0x02fba798, &countTagMatches<0x10242244u>);
BOTW_EXPORT(0x02fc6eb4, &countTagMatches<0x10242cd8u>);
BOTW_EXPORT(0x02fcc378, &countTagMatches<0x10243b24u>);
BOTW_EXPORT(0x02fce1d0, &countTagMatches<0x10244550u>);
BOTW_EXPORT(0x02fd2510, &countTagMatches<0x10244f8cu>);
BOTW_EXPORT(0x02fd3c28, &countTagMatches<0x102458c4u>);
BOTW_EXPORT(0x02fd5748, &countTagMatches<0x10245fbcu>);
BOTW_EXPORT(0x02fd8398, &countTagMatches<0x10246a5cu>);
BOTW_EXPORT(0x02fd9238, &countTagMatches<0x102472d0u>);
BOTW_EXPORT(0x02fddf00, &countTagMatches<0x10247aacu>);
BOTW_EXPORT(0x02fdf08c, &countTagMatches<0x1024838cu>);
BOTW_EXPORT(0x02fdffc4, &countTagMatches<0x10248a2cu>);
BOTW_EXPORT(0x02fe7f20, &countTagMatches<0x102492f0u>);
BOTW_EXPORT(0x02fe9580, &countTagMatches<0x10249be4u>);
BOTW_EXPORT(0x02feb36c, &countTagMatches<0x1024a404u>);
BOTW_EXPORT(0x02ff9c5c, &countTagMatches<0x1024ac74u>);
BOTW_EXPORT(0x02ffd398, &countTagMatches<0x1024bf38u>);
BOTW_EXPORT(0x02ffe598, &countTagMatches<0x1024c8e4u>);
BOTW_EXPORT(0x030008fc, &countTagMatches<0x1024cfccu>);
BOTW_EXPORT(0x0300789c, &countTagMatches<0x1024dc04u>);
BOTW_EXPORT(0x0300ca30, &countTagMatches<0x1024f0b8u>);
BOTW_EXPORT(0x0300d950, &countTagMatches<0x1024f74cu>);
BOTW_EXPORT(0x0300e768, &countTagMatches<0x1024fdf4u>);
BOTW_EXPORT(0x0300fed8, &countTagMatches<0x102504f4u>);
BOTW_EXPORT(0x03013204, &countTagMatches<0x10250dacu>);
BOTW_EXPORT(0x03015d84, &countTagMatches<0x10251714u>);
BOTW_EXPORT(0x0301b290, &countTagMatches<0x10252244u>);
BOTW_EXPORT(0x0301f6ac, &countTagMatches<0x10252e14u>);
BOTW_EXPORT(0x03020d30, &countTagMatches<0x10253624u>);
BOTW_EXPORT(0x03022aa8, &countTagMatches<0x10253d1cu>);
BOTW_EXPORT(0x03029098, &countTagMatches<0x10254788u>);
BOTW_EXPORT(0x0302fda8, &countTagMatches<0x102555f8u>);
BOTW_EXPORT(0x030315bc, &countTagMatches<0x1025647cu>);
BOTW_EXPORT(0x030392dc, &countTagMatches<0x10256c94u>);
BOTW_EXPORT(0x0303dcf4, &countTagMatches<0x10257838u>);
BOTW_EXPORT(0x0303f124, &countTagMatches<0x102580ecu>);
BOTW_EXPORT(0x03043404, &countTagMatches<0x1025884cu>);
BOTW_EXPORT(0x03044624, &countTagMatches<0x102592f4u>);
BOTW_EXPORT(0x0306046c, &countTagMatches<0x1025ad18u>);
BOTW_EXPORT(0x035ecf44, &countTagMatches<0x102f2b28u>);
BOTW_EXPORT(0x035edca4, &countTagMatches<0x102f3114u>);
BOTW_EXPORT(0x035ef6f8, &countTagMatches<0x102f3774u>);
BOTW_EXPORT(0x035f20e4, &countTagMatches<0x102f3e14u>);
BOTW_EXPORT(0x035f34b8, &countTagMatches<0x102f5128u>);
BOTW_EXPORT(0x035f6410, &countTagMatches<0x102f57bcu>);
BOTW_EXPORT(0x035f73d0, &countTagMatches<0x102f61a4u>);
BOTW_EXPORT(0x035fa5b8, &countTagMatches<0x102f6c04u>);
BOTW_EXPORT(0x035fcb5c, &countTagMatches<0x102f72f4u>);
BOTW_EXPORT(0x03601ffc, &countTagMatches<0x102f7e24u>);
BOTW_EXPORT(0x03604d34, &countTagMatches<0x102f8b60u>);
BOTW_EXPORT(0x03608f6c, &countTagMatches<0x102f918cu>);
BOTW_EXPORT(0x0360c7c8, &countTagMatches<0x102fa230u>);
BOTW_EXPORT(0x03616710, &countTagMatches<0x102fafa8u>);
BOTW_EXPORT(0x02f3aafc, &emitScreenXLink<0x1022a98cu>);
BOTW_EXPORT(0x02f3cbf8, &emitScreenXLink<0x1022b208u>);
BOTW_EXPORT(0x02f44e20, &emitScreenXLink<0x1022ba0cu>);
BOTW_EXPORT(0x02f4c0d4, &emitScreenXLink<0x1022cc44u>);
BOTW_EXPORT(0x02f4fc44, &emitScreenXLink<0x1022d910u>);
BOTW_EXPORT(0x02f5c5e4, &emitScreenXLink<0x1022e2c8u>);
BOTW_EXPORT(0x02f6e96c, &emitScreenXLink<0x1022f2f4u>);
BOTW_EXPORT(0x02f6fda8, &emitScreenXLink<0x102307e8u>);
BOTW_EXPORT(0x02f7b1ac, &emitScreenXLink<0x10230eb8u>);
BOTW_EXPORT(0x02f7c898, &emitScreenXLink<0x10232348u>);
BOTW_EXPORT(0x02f7ec0c, &emitScreenXLink<0x10232a68u>);
BOTW_EXPORT(0x02f83fa0, &emitScreenXLink<0x10233220u>);
BOTW_EXPORT(0x02f84fc4, &emitScreenXLink<0x10233d68u>);
BOTW_EXPORT(0x02f86724, &emitScreenXLink<0x10234408u>);
BOTW_EXPORT(0x02f87680, &emitScreenXLink<0x10234b48u>);
BOTW_EXPORT(0x02f8a8e0, &emitScreenXLink<0x10235230u>);
BOTW_EXPORT(0x02f8c60c, &emitScreenXLink<0x10235c18u>);
BOTW_EXPORT(0x02f8da48, &emitScreenXLink<0x102365a0u>);
BOTW_EXPORT(0x02f8eb2c, &emitScreenXLink<0x10236d28u>);
BOTW_EXPORT(0x02f90b6c, &emitScreenXLink<0x102373e4u>);
BOTW_EXPORT(0x02f93298, &emitScreenXLink<0x10237cd8u>);
BOTW_EXPORT(0x02f95d10, &emitScreenXLink<0x10238710u>);
BOTW_EXPORT(0x02f96d10, &emitScreenXLink<0x10239008u>);
BOTW_EXPORT(0x02f98fc0, &emitScreenXLink<0x102396b0u>);
BOTW_EXPORT(0x02f9b0e8, &emitScreenXLink<0x10239db8u>);
BOTW_EXPORT(0x02f9cabc, &emitScreenXLink<0x1023a648u>);
BOTW_EXPORT(0x02f9e254, &emitScreenXLink<0x1023ae70u>);
BOTW_EXPORT(0x02f9f064, &emitScreenXLink<0x1023b540u>);
BOTW_EXPORT(0x02fa0074, &emitScreenXLink<0x1023bbd8u>);
BOTW_EXPORT(0x02fa44d0, &emitScreenXLink<0x1023c2c8u>);
BOTW_EXPORT(0x02fa547c, &emitScreenXLink<0x1023d300u>);
BOTW_EXPORT(0x02fa6a00, &emitScreenXLink<0x1023d9b0u>);
BOTW_EXPORT(0x02fa7c90, &emitScreenXLink<0x1023e108u>);
BOTW_EXPORT(0x02fa9b10, &emitScreenXLink<0x1023e7ccu>);
BOTW_EXPORT(0x02faac54, &emitScreenXLink<0x1023f078u>);
BOTW_EXPORT(0x02faba54, &emitScreenXLink<0x1023f748u>);
BOTW_EXPORT(0x02fac910, &emitScreenXLink<0x1023fde8u>);
BOTW_EXPORT(0x02faeefc, &emitScreenXLink<0x10240488u>);
BOTW_EXPORT(0x02fb82f0, &emitScreenXLink<0x10240d04u>);
BOTW_EXPORT(0x02fb99c8, &emitScreenXLink<0x10241aa8u>);
BOTW_EXPORT(0x02fbada0, &emitScreenXLink<0x102421a0u>);
BOTW_EXPORT(0x02fc74bc, &emitScreenXLink<0x102429dcu>);
BOTW_EXPORT(0x02fcc980, &emitScreenXLink<0x10243948u>);
BOTW_EXPORT(0x02fce7d8, &emitScreenXLink<0x102444acu>);
BOTW_EXPORT(0x02fd2b18, &emitScreenXLink<0x10244da8u>);
BOTW_EXPORT(0x02fd4230, &emitScreenXLink<0x102457b8u>);
BOTW_EXPORT(0x02fd5d50, &emitScreenXLink<0x10245f18u>);
BOTW_EXPORT(0x02fd89a0, &emitScreenXLink<0x102468b0u>);
BOTW_EXPORT(0x02fd9840, &emitScreenXLink<0x10247220u>);
BOTW_EXPORT(0x02fde508, &emitScreenXLink<0x102478d0u>);
BOTW_EXPORT(0x02fdf694, &emitScreenXLink<0x102482e8u>);
BOTW_EXPORT(0x02fe05cc, &emitScreenXLink<0x10248988u>);
BOTW_EXPORT(0x02fe8528, &emitScreenXLink<0x10249104u>);
BOTW_EXPORT(0x02fe9b88, &emitScreenXLink<0x10249b40u>);
BOTW_EXPORT(0x02feb974, &emitScreenXLink<0x1024a260u>);
BOTW_EXPORT(0x02ffa264, &emitScreenXLink<0x1024ab58u>);
BOTW_EXPORT(0x02ffd9a0, &emitScreenXLink<0x1024bcdcu>);
BOTW_EXPORT(0x02ffeba0, &emitScreenXLink<0x1024c840u>);
BOTW_EXPORT(0x03000f04, &emitScreenXLink<0x1024cf18u>);
BOTW_EXPORT(0x03007ea4, &emitScreenXLink<0x1024da68u>);
BOTW_EXPORT(0x0300d038, &emitScreenXLink<0x1024efb4u>);
BOTW_EXPORT(0x0300df58, &emitScreenXLink<0x1024f6a8u>);
BOTW_EXPORT(0x0300ed70, &emitScreenXLink<0x1024fd50u>);
BOTW_EXPORT(0x030104e0, &emitScreenXLink<0x102503e8u>);
BOTW_EXPORT(0x0301380c, &emitScreenXLink<0x10250bf8u>);
BOTW_EXPORT(0x0301638c, &emitScreenXLink<0x10251590u>);
BOTW_EXPORT(0x0301b898, &emitScreenXLink<0x10252020u>);
BOTW_EXPORT(0x0301fcb4, &emitScreenXLink<0x10252ba0u>);
BOTW_EXPORT(0x03021338, &emitScreenXLink<0x10253580u>);
BOTW_EXPORT(0x030230b0, &emitScreenXLink<0x10253c78u>);
BOTW_EXPORT(0x030296a0, &emitScreenXLink<0x1025445cu>);
BOTW_EXPORT(0x030303b0, &emitScreenXLink<0x102552dcu>);
BOTW_EXPORT(0x03031bc4, &emitScreenXLink<0x10256370u>);
BOTW_EXPORT(0x030398e4, &emitScreenXLink<0x10256b20u>);
BOTW_EXPORT(0x0303e2fc, &emitScreenXLink<0x102575ecu>);
BOTW_EXPORT(0x0303f72c, &emitScreenXLink<0x10257fe0u>);
BOTW_EXPORT(0x03043a0c, &emitScreenXLink<0x102586f0u>);
BOTW_EXPORT(0x03044c2c, &emitScreenXLink<0x10259250u>);
BOTW_EXPORT(0x03060a74, &emitScreenXLink<0x1025ac38u>);
BOTW_EXPORT(0x035ed54c, &emitScreenXLink<0x102f2a88u>);
BOTW_EXPORT(0x035ee2ac, &emitScreenXLink<0x102f3068u>);
BOTW_EXPORT(0x035efd00, &emitScreenXLink<0x102f3668u>);
BOTW_EXPORT(0x035f26ec, &emitScreenXLink<0x102f3c98u>);
BOTW_EXPORT(0x035f3ac0, &emitScreenXLink<0x102f5088u>);
BOTW_EXPORT(0x035f6a18, &emitScreenXLink<0x102f5670u>);
BOTW_EXPORT(0x035f79d8, &emitScreenXLink<0x102f6100u>);
BOTW_EXPORT(0x035fabc0, &emitScreenXLink<0x102f6b60u>);
BOTW_EXPORT(0x035fd164, &emitScreenXLink<0x102f7148u>);
BOTW_EXPORT(0x03602604, &emitScreenXLink<0x102f7d80u>);
BOTW_EXPORT(0x0360533c, &emitScreenXLink<0x102f89e8u>);
BOTW_EXPORT(0x03609574, &emitScreenXLink<0x102f8f60u>);
BOTW_EXPORT(0x0360cdd0, &emitScreenXLink<0x102fa024u>);
BOTW_EXPORT(0x03616d18, &emitScreenXLink<0x102fabc8u>);
BOTW_EXPORT(0x03a420dc, &emitScreenXLink<0x1035d8a0u>);
BOTW_EXPORT(0x02f3a9a0, &emitScreenXLinkWithFallback<0x1022a9a8u>);
BOTW_EXPORT(0x02f3ca9c, &emitScreenXLinkWithFallback<0x1022b224u>);
BOTW_EXPORT(0x02f44cc4, &emitScreenXLinkWithFallback<0x1022ba28u>);
BOTW_EXPORT(0x02f4bf78, &emitScreenXLinkWithFallback<0x1022cc60u>);
BOTW_EXPORT(0x02f4fae8, &emitScreenXLinkWithFallback<0x1022d92cu>);
BOTW_EXPORT(0x02f5c488, &emitScreenXLinkWithFallback<0x1022e2e4u>);
BOTW_EXPORT(0x02f6e810, &emitScreenXLinkWithFallback<0x1022f310u>);
BOTW_EXPORT(0x02f6fc4c, &emitScreenXLinkWithFallback<0x10230804u>);
BOTW_EXPORT(0x02f7b050, &emitScreenXLinkWithFallback<0x10230ed4u>);
BOTW_EXPORT(0x02f7c73c, &emitScreenXLinkWithFallback<0x10232364u>);
BOTW_EXPORT(0x02f7eab0, &emitScreenXLinkWithFallback<0x10232a84u>);
BOTW_EXPORT(0x02f83e44, &emitScreenXLinkWithFallback<0x1023323cu>);
BOTW_EXPORT(0x02f84e68, &emitScreenXLinkWithFallback<0x10233d84u>);
BOTW_EXPORT(0x02f865c8, &emitScreenXLinkWithFallback<0x10234424u>);
BOTW_EXPORT(0x02f87524, &emitScreenXLinkWithFallback<0x10234b64u>);
BOTW_EXPORT(0x02f8a784, &emitScreenXLinkWithFallback<0x1023524cu>);
BOTW_EXPORT(0x02f8c4b0, &emitScreenXLinkWithFallback<0x10235c34u>);
BOTW_EXPORT(0x02f8d8ec, &emitScreenXLinkWithFallback<0x102365bcu>);
BOTW_EXPORT(0x02f8e9d0, &emitScreenXLinkWithFallback<0x10236d44u>);
BOTW_EXPORT(0x02f90a10, &emitScreenXLinkWithFallback<0x10237400u>);
BOTW_EXPORT(0x02f9313c, &emitScreenXLinkWithFallback<0x10237cf4u>);
BOTW_EXPORT(0x02f95bb4, &emitScreenXLinkWithFallback<0x1023872cu>);
BOTW_EXPORT(0x02f96bb4, &emitScreenXLinkWithFallback<0x10239024u>);
BOTW_EXPORT(0x02f98e64, &emitScreenXLinkWithFallback<0x102396ccu>);
BOTW_EXPORT(0x02f9af8c, &emitScreenXLinkWithFallback<0x10239dd4u>);
BOTW_EXPORT(0x02f9c960, &emitScreenXLinkWithFallback<0x1023a664u>);
BOTW_EXPORT(0x02f9e0f8, &emitScreenXLinkWithFallback<0x1023ae8cu>);
BOTW_EXPORT(0x02f9ef08, &emitScreenXLinkWithFallback<0x1023b55cu>);
BOTW_EXPORT(0x02f9ff18, &emitScreenXLinkWithFallback<0x1023bbf4u>);
BOTW_EXPORT(0x02fa4374, &emitScreenXLinkWithFallback<0x1023c2e4u>);
BOTW_EXPORT(0x02fa5320, &emitScreenXLinkWithFallback<0x1023d31cu>);
BOTW_EXPORT(0x02fa68a4, &emitScreenXLinkWithFallback<0x1023d9ccu>);
BOTW_EXPORT(0x02fa7b34, &emitScreenXLinkWithFallback<0x1023e124u>);
BOTW_EXPORT(0x02fa99b4, &emitScreenXLinkWithFallback<0x1023e7e8u>);
BOTW_EXPORT(0x02faaaf8, &emitScreenXLinkWithFallback<0x1023f094u>);
BOTW_EXPORT(0x02fab8f8, &emitScreenXLinkWithFallback<0x1023f764u>);
BOTW_EXPORT(0x02fac7b4, &emitScreenXLinkWithFallback<0x1023fe04u>);
BOTW_EXPORT(0x02faeda0, &emitScreenXLinkWithFallback<0x102404a4u>);
BOTW_EXPORT(0x02fb8194, &emitScreenXLinkWithFallback<0x10240d20u>);
BOTW_EXPORT(0x02fb986c, &emitScreenXLinkWithFallback<0x10241ac4u>);
BOTW_EXPORT(0x02fbac44, &emitScreenXLinkWithFallback<0x102421bcu>);
BOTW_EXPORT(0x02fc7360, &emitScreenXLinkWithFallback<0x102429f8u>);
BOTW_EXPORT(0x02fcc824, &emitScreenXLinkWithFallback<0x10243964u>);
BOTW_EXPORT(0x02fce67c, &emitScreenXLinkWithFallback<0x102444c8u>);
BOTW_EXPORT(0x02fd29bc, &emitScreenXLinkWithFallback<0x10244dc4u>);
BOTW_EXPORT(0x02fd40d4, &emitScreenXLinkWithFallback<0x102457d4u>);
BOTW_EXPORT(0x02fd5bf4, &emitScreenXLinkWithFallback<0x10245f34u>);
BOTW_EXPORT(0x02fd8844, &emitScreenXLinkWithFallback<0x102468ccu>);
BOTW_EXPORT(0x02fd96e4, &emitScreenXLinkWithFallback<0x1024723cu>);
BOTW_EXPORT(0x02fde3ac, &emitScreenXLinkWithFallback<0x102478ecu>);
BOTW_EXPORT(0x02fdf538, &emitScreenXLinkWithFallback<0x10248304u>);
BOTW_EXPORT(0x02fe0470, &emitScreenXLinkWithFallback<0x102489a4u>);
BOTW_EXPORT(0x02fe83cc, &emitScreenXLinkWithFallback<0x10249120u>);
BOTW_EXPORT(0x02fe9a2c, &emitScreenXLinkWithFallback<0x10249b5cu>);
BOTW_EXPORT(0x02feb818, &emitScreenXLinkWithFallback<0x1024a27cu>);
BOTW_EXPORT(0x02ffa108, &emitScreenXLinkWithFallback<0x1024ab74u>);
BOTW_EXPORT(0x02ffd844, &emitScreenXLinkWithFallback<0x1024bcf8u>);
BOTW_EXPORT(0x02ffea44, &emitScreenXLinkWithFallback<0x1024c85cu>);
BOTW_EXPORT(0x03000da8, &emitScreenXLinkWithFallback<0x1024cf34u>);
BOTW_EXPORT(0x03007d48, &emitScreenXLinkWithFallback<0x1024da84u>);
BOTW_EXPORT(0x0300cedc, &emitScreenXLinkWithFallback<0x1024efd0u>);
BOTW_EXPORT(0x0300ddfc, &emitScreenXLinkWithFallback<0x1024f6c4u>);
BOTW_EXPORT(0x0300ec14, &emitScreenXLinkWithFallback<0x1024fd6cu>);
BOTW_EXPORT(0x03010384, &emitScreenXLinkWithFallback<0x10250404u>);
BOTW_EXPORT(0x030136b0, &emitScreenXLinkWithFallback<0x10250c14u>);
BOTW_EXPORT(0x03016230, &emitScreenXLinkWithFallback<0x102515acu>);
BOTW_EXPORT(0x0301b73c, &emitScreenXLinkWithFallback<0x1025203cu>);
BOTW_EXPORT(0x0301fb58, &emitScreenXLinkWithFallback<0x10252bbcu>);
BOTW_EXPORT(0x030211dc, &emitScreenXLinkWithFallback<0x1025359cu>);
BOTW_EXPORT(0x03022f54, &emitScreenXLinkWithFallback<0x10253c94u>);
BOTW_EXPORT(0x03029544, &emitScreenXLinkWithFallback<0x10254478u>);
BOTW_EXPORT(0x03030254, &emitScreenXLinkWithFallback<0x102552f8u>);
BOTW_EXPORT(0x03031a68, &emitScreenXLinkWithFallback<0x1025638cu>);
BOTW_EXPORT(0x03039788, &emitScreenXLinkWithFallback<0x10256b3cu>);
BOTW_EXPORT(0x0303e1a0, &emitScreenXLinkWithFallback<0x10257608u>);
BOTW_EXPORT(0x0303f5d0, &emitScreenXLinkWithFallback<0x10257ffcu>);
BOTW_EXPORT(0x030438b0, &emitScreenXLinkWithFallback<0x1025870cu>);
BOTW_EXPORT(0x03044ad0, &emitScreenXLinkWithFallback<0x1025926cu>);
BOTW_EXPORT(0x03060918, &emitScreenXLinkWithFallback<0x1025ac54u>);
BOTW_EXPORT(0x035ed3f0, &emitScreenXLinkWithFallback<0x102f2aa4u>);
BOTW_EXPORT(0x035ee150, &emitScreenXLinkWithFallback<0x102f3084u>);
BOTW_EXPORT(0x035efba4, &emitScreenXLinkWithFallback<0x102f3684u>);
BOTW_EXPORT(0x035f2590, &emitScreenXLinkWithFallback<0x102f3cb4u>);
BOTW_EXPORT(0x035f3964, &emitScreenXLinkWithFallback<0x102f50a4u>);
BOTW_EXPORT(0x035f68bc, &emitScreenXLinkWithFallback<0x102f568cu>);
BOTW_EXPORT(0x035f787c, &emitScreenXLinkWithFallback<0x102f611cu>);
BOTW_EXPORT(0x035faa64, &emitScreenXLinkWithFallback<0x102f6b7cu>);
BOTW_EXPORT(0x035fd008, &emitScreenXLinkWithFallback<0x102f7164u>);
BOTW_EXPORT(0x036024a8, &emitScreenXLinkWithFallback<0x102f7d9cu>);
BOTW_EXPORT(0x036051e0, &emitScreenXLinkWithFallback<0x102f8a1cu>);
BOTW_EXPORT(0x03609418, &emitScreenXLinkWithFallback<0x102f8f7cu>);
BOTW_EXPORT(0x0360cc74, &emitScreenXLinkWithFallback<0x102fa040u>);
BOTW_EXPORT(0x03616bbc, &emitScreenXLinkWithFallback<0x102fabf4u>);
BOTW_EXPORT(0x03a41f80, &emitScreenXLinkWithFallback<0x1035d8b8u>);

} // namespace uking::ui
