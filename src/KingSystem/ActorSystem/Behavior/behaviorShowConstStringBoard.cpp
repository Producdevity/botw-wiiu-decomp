// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::act::ai {

struct EmptyBufferedString {
    sead::SafeString mBase;
    be<s32> mBufferSize;
};
BOTW_CHECK_SIZE(EmptyBufferedString, 0x0c);

class ShowConstStringBoard {
  public:
    static constexpr u32 kOperatorDelete = 0x0308e6d0u;
    static constexpr u32 kGetStaticParamStr = 0x030ff740u;
    static constexpr u32 kGetStaticParamInt = 0x030ff7a8u;
    static constexpr u32 kGetStaticParamFloat = 0x030ff7dcu;
    static constexpr u32 kCopyString = 0x030b0cb8u;

    static void destroy(ShowConstStringBoard* self, s32 flags);
    void loadParams();

    BOTW_PAD(0x00, 0x14);
    gptr<const be<s32>> mParamInt0;
    gptr<const be<s32>> mParamInt1;
    gptr<const be<s32>> mParamInt2;
    gptr<const be<s32>> mParamInt3;
    sead::SafeString mText;
    gptr<const be<f32>> mParamFloat0;
    gptr<const be<f32>> mParamFloat1;
    gptr<const be<f32>> mParamFloat2;
    gptr<const be<f32>> mParamFloat3;
    gptr<const be<f32>> mParamFloat4;
    gptr<const be<f32>> mParamFloat5;
    gptr<const be<f32>> mParamFloat6;
};
BOTW_CHECK_OFFSET(ShowConstStringBoard, mParamInt0, 0x14);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mText, 0x24);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mParamFloat0, 0x2c);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mParamFloat6, 0x44);

void ShowConstStringBoard::destroy(ShowConstStringBoard* self, s32 flags) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        return;
    if ((flags & 1) != 0)
        botw::abi::call<void>(kOperatorDelete, self);
#else
    (void)self;
    (void)flags;
#endif
}

void ShowConstStringBoard::loadParams() {
#if BOTW_GUEST_LAYOUT
    auto load_int = [this](gptr<const be<s32>>* out, u32 key_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(kGetStaticParamInt, this, out, key.ptr());
    };
    auto load_f32 = [this](gptr<const be<f32>>* out, u32 key_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(kGetStaticParamFloat, this, out, key.ptr());
    };

    load_int(&mParamInt0, 0x102885f4u);
    load_int(&mParamInt1, 0x10288624u);
    load_int(&mParamInt2, 0x102885c4u);
    load_int(&mParamInt3, 0x10288600u);

    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102885dcu));
        botw::abi::call<void>(kGetStaticParamStr, this, &mText, key.ptr());
    }

    load_f32(&mParamFloat0, 0x1028860cu);
    load_f32(&mParamFloat1, 0x10288634u);
    load_f32(&mParamFloat2, 0x102885e4u);
    load_f32(&mParamFloat3, 0x102885ccu);
    load_f32(&mParamFloat4, 0x10288648u);
    load_f32(&mParamFloat5, 0x102885d4u);
    load_f32(&mParamFloat6, 0x10288618u);

    botw::GuestLocal<EmptyBufferedString> empty;
    empty->mBase = sead::SafeString::fromGuestAddr(0x10263a00u);
    empty->mBufferSize = 0;
    botw::abi::call<void>(kCopyString, empty.ptr(), &mText);
#endif
}

BOTW_EXPORT(0x0315ea0c, &ShowConstStringBoard::loadParams);
BOTW_EXPORT(0x0315ec54, &ShowConstStringBoard::destroy);

} // namespace ksys::act::ai
