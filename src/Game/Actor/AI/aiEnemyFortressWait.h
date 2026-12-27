// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiEnemyWaitViewItem.h"

namespace uking::ai {

class EnemyFortressWait : public EnemyWaitViewItem {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mFortressEatPer_m{};
    sead::SafeString mEatItemName_m{};
    gptr<const be<s32>> mEatPer_s{};
    sead::SafeString mEatItemName_s{};
    u8 mSub3c[0x258]{};
    u8 mLink294[0x24]{};
    u8 mFlags2b8{};
    u8 mPad2b9[7]{};
    be<u32> mSub2c0{};
    u8 mSub2c4{};
    u8 mPad2c5[3]{};
    u8 mFlag2c8{};
    u8 mFlag2c9{};
    u8 mPad2ca[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EnemyFortressWait, mFortressEatPer_m, 0x24);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mEatItemName_m, 0x28);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mEatPer_s, 0x30);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mEatItemName_s, 0x34);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mSub3c, 0x3c);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mLink294, 0x294);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mFlags2b8, 0x2b8);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mSub2c0, 0x2c0);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mSub2c4, 0x2c4);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mFlag2c8, 0x2c8);
        BOTW_CHECK_OFFSET(EnemyFortressWait, mFlag2c9, 0x2c9);
    }
};
BOTW_CHECK_SIZE(EnemyFortressWait, 0x2cc);

} // namespace uking::ai
