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
    void calc();
    void loadParams();

    gptr<u8> mActor;
    BOTW_PAD(0x04, 0x10);
    gptr<const be<f32>> mParamInt0;
    gptr<const be<f32>> mParamInt1;
    gptr<const be<f32>> mParamInt2;
    gptr<const be<f32>> mParamInt3;
    sead::SafeString mText;
    gptr<const be<f32>> mParamFloat0;
    gptr<const be<f32>> mParamFloat1;
    gptr<const be<f32>> mParamFloat2;
    gptr<const be<f32>> mParamFloat3;
    gptr<const be<f32>> mParamFloat4;
    gptr<const be<f32>> mParamFloat5;
    gptr<const be<f32>> mParamFloat6;
    BOTW_PAD(0x48, 0x04);
    be<u32> mField4c;
    sead::SafeString mBoardText;
    be<f32> mField58;
    BOTW_PAD(0x5c, 0x04);
    be<f32> mColor0[4];
    be<f32> mColor1[4];
    be<f32> mOffset0[2];
    be<f32> mOffset1[2];
    be<f32> mColor2[4];
    be<u32> mVec3a[3];
    BOTW_PAD(0xac, 0x08);
    be<f32> mFieldB4;
    be<f32> mActorPos[3];
    be<f32> mVec3b[3];
    be<f32> mFieldD0;
};
BOTW_CHECK_OFFSET(ShowConstStringBoard, mParamInt0, 0x14);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mText, 0x24);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mParamFloat0, 0x2c);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mParamFloat6, 0x44);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mField4c, 0x4c);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mBoardText, 0x50);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mField58, 0x58);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mColor0, 0x60);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mColor1, 0x70);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mOffset0, 0x80);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mOffset1, 0x88);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mColor2, 0x90);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mVec3a, 0xa0);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mFieldB4, 0xb4);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mActorPos, 0xb8);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mVec3b, 0xc4);
BOTW_CHECK_OFFSET(ShowConstStringBoard, mFieldD0, 0xd0);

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

void ShowConstStringBoard::calc() {
#if BOTW_GUEST_LAYOUT
    const be<f32>* p6 = mParamFloat6.get();
    mVec3b[0] = p6[0];
    mVec3b[1] = p6[1];
    mVec3b[2] = p6[2];
    mFieldD0 = *mParamInt3;

    const auto* p4 = reinterpret_cast<const be<u32>*>(mParamFloat4.get());
    mVec3a[0] = p4[0];
    mVec3a[1] = p4[1];
    mVec3a[2] = p4[2];

    const be<f32>* p5 = mParamFloat5.get();
    mColor2[0] = p5[0];
    mColor2[1] = p5[1];
    mColor2[2] = p5[2];
    mColor2[3] = *mParamInt2;

    mFieldB4 = *mParamInt1;

    const be<f32>* p3 = mParamFloat3.get();
    mField4c = 0u;
    mOffset1[0] = p3[0];
    mOffset1[1] = p3[1];

    const f32 alpha = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102885b4u));
    const be<f32>* p0 = mParamFloat0.get();
    mColor0[0] = p0[0];
    mColor0[1] = p0[1];
    mColor0[2] = p0[2];
    mColor0[3] = alpha;

    mField58 = *mParamInt0;

    const be<f32>* p2 = mParamFloat2.get();
    mColor1[0] = p2[0];
    mColor1[1] = p2[1];
    mColor1[2] = p2[2];
    mColor1[3] = alpha;

    const be<f32>* p1 = mParamFloat1.get();
    mOffset0[0] = p1[0];
    mOffset0[1] = p1[1];

    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102885bcu));
        botw::abi::call<void>(kGetStaticParamStr, this, &mText, key.ptr());
    }
    botw::abi::call<void>(kCopyString, &mBoardText, &mText);

    const u8* actor = mActor.get();
    mActorPos[0] = *reinterpret_cast<const be<f32>*>(actor + 0x204);
    mActorPos[1] = *reinterpret_cast<const be<f32>*>(actor + 0x214);
    mActorPos[2] = *reinterpret_cast<const be<f32>*>(actor + 0x224);
#endif
}

void ShowConstStringBoard::loadParams() {
#if BOTW_GUEST_LAYOUT
    auto load_int = [this](gptr<const be<f32>>* out, u32 key_addr) {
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

BOTW_EXPORT(0x0315e89c, &ShowConstStringBoard::calc);
BOTW_EXPORT(0x0315ea0c, &ShowConstStringBoard::loadParams);
BOTW_EXPORT(0x0315ec54, &ShowConstStringBoard::destroy);

} // namespace ksys::act::ai
