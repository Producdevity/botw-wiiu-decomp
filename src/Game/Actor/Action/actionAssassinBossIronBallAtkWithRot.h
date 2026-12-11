// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AssassinBossIronBallAtkWithRot : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x38);
    u8 mSubActionHead[0x4]{};
    be<u8> mSubFlag{};
    BOTW_PAD(0x4d, 0x3);
    gptr<void> mSubActionVtbl{};
    BOTW_PAD(0x54, 0x40);
    be<s8> mRotDir{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossIronBallAtkWithRot, mSubActionHead, 0x48);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAtkWithRot, mSubFlag, 0x4c);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAtkWithRot, mSubActionVtbl, 0x50);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAtkWithRot, mRotDir, 0x94);
    }
};

} // namespace uking::action
