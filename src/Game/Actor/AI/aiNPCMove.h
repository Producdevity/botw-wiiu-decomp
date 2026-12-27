// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class NPCMove : public ksys::act::ai::Ai {
  public:
    static NPCMove* construct(NPCMove* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();
    bool handleMessage_(const ksys::Message& msg);

  protected:
    gptr<const be<f32>> mTerritoryRange_s{};
    sead::SafeString mDestination_s{};
    sead::SafeString mMoveEndASName_s{};
    u8 mPad34[2]{};
    u8 mFlag36{};
    u8 mPad37[4]{};
    be<u8> mIsSpecialNpc{};
    be<f32> mFloat3C{};
    BOTW_PAD(0x40, 0x0c);
    be<f32> mFloat4C{};
    BOTW_PAD(0x50, 0x144);
    gptr<void> mNpc{};
    BOTW_PAD(0x198, 0x58);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NPCMove, mTerritoryRange_s, 0x20);
        BOTW_CHECK_OFFSET(NPCMove, mDestination_s, 0x24);
        BOTW_CHECK_OFFSET(NPCMove, mMoveEndASName_s, 0x2c);
        BOTW_CHECK_OFFSET(NPCMove, mFlag36, 0x36);
        BOTW_CHECK_OFFSET(NPCMove, mIsSpecialNpc, 0x3b);
        BOTW_CHECK_OFFSET(NPCMove, mFloat3C, 0x3c);
        BOTW_CHECK_OFFSET(NPCMove, mFloat4C, 0x4c);
        BOTW_CHECK_OFFSET(NPCMove, mNpc, 0x194);
    }
};
BOTW_CHECK_SIZE(NPCMove, 0x1f0);

} // namespace uking::ai
