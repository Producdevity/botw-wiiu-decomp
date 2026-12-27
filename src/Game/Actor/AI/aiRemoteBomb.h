// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class RemoteBomb : public ksys::act::ai::Ai {
  public:
    static RemoteBomb* construct(RemoteBomb* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& message);
    void loadParams_();

  protected:
    struct LinkSlot {
        u8 mData[0x1c]{};
        be<u8> mFlag{};
        u8 mPad[3]{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(LinkSlot, 0x24);

    gptr<const be<f32>> mWindRatio_s{};
    sead::SafeString mXLinkKey_s{};
    gptr<be<bool>> mIsIgniteCarriedBomb_a{};
    u8 mPad30[0x1c]{};
    be<u8> mFlag4c{};
    u8 mPad4d[0x2b]{};
    be<u8> mFlag78{};
    u8 mPad79[0x23]{};
    be<u8> mFlag9c{};
    u8 mPad9d[0x7]{};
    LinkSlot mLinkA4{};
    u8 mPadC8[0x4]{};
    LinkSlot mLinkCc{};
    u8 mPadF0[0x10]{};
    gptr<void> mBombMgr{};
    be<u8> mFlag104{};
    u8 mPad105[3]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RemoteBomb, mWindRatio_s, 0x20);
        BOTW_CHECK_OFFSET(RemoteBomb, mXLinkKey_s, 0x24);
        BOTW_CHECK_OFFSET(RemoteBomb, mIsIgniteCarriedBomb_a, 0x2c);
        BOTW_CHECK_OFFSET(RemoteBomb, mFlag4c, 0x4c);
        BOTW_CHECK_OFFSET(RemoteBomb, mFlag78, 0x78);
        BOTW_CHECK_OFFSET(RemoteBomb, mFlag9c, 0x9c);
        BOTW_CHECK_OFFSET(RemoteBomb, mLinkA4, 0xa4);
        BOTW_CHECK_OFFSET(RemoteBomb, mLinkCc, 0xcc);
        BOTW_CHECK_OFFSET(RemoteBomb, mBombMgr, 0x100);
        BOTW_CHECK_OFFSET(RemoteBomb, mFlag104, 0x104);
    }
};
BOTW_CHECK_SIZE(RemoteBomb, 0x108);

} // namespace uking::ai
