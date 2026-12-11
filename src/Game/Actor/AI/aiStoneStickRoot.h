// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StoneStickRoot : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();
    bool hasUpdateForPreDeleteCb();

  protected:
    gptr<const sead::Vector3f> mFixPoint_s{};
    u8 mSavedFlag24{};
    u8 mPad25[7]{};
    gptr<void> mField2C{};
    u8 mPad30[0x0c]{};
    gptr<void> mHolder3C{};
    be<s32> mCountdown40{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StoneStickRoot, mFixPoint_s, 0x20);
        BOTW_CHECK_OFFSET(StoneStickRoot, mSavedFlag24, 0x24);
        BOTW_CHECK_OFFSET(StoneStickRoot, mField2C, 0x2c);
        BOTW_CHECK_OFFSET(StoneStickRoot, mHolder3C, 0x3c);
        BOTW_CHECK_OFFSET(StoneStickRoot, mCountdown40, 0x40);
    }
};
BOTW_CHECK_SIZE(StoneStickRoot, 0x44);

} // namespace uking::ai
