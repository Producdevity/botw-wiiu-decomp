// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WindCutter : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<s32>> mLevelAtkMult_s{};
    gptr<const be<s32>> mLevelBaseScaleAdd_s{};
    gptr<const be<f32>> mLevelRangeMult_s{};
    gptr<const be<f32>> mLevelScaleMult_s{};
    gptr<const be<bool>> mIsLevelOneScaleOne_s{};
    gptr<const be<s32>> mAttackLevel_m{};
    gptr<const be<s32>> mAttackDirType_m{};
    gptr<be<bool>> mAttackAttrEventKill_a{};
    be<u8> mFlag70{};
    BOTW_PAD(0x71, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WindCutter, mLevelAtkMult_s, 0x50);
        BOTW_CHECK_OFFSET(WindCutter, mLevelBaseScaleAdd_s, 0x54);
        BOTW_CHECK_OFFSET(WindCutter, mLevelRangeMult_s, 0x58);
        BOTW_CHECK_OFFSET(WindCutter, mLevelScaleMult_s, 0x5c);
        BOTW_CHECK_OFFSET(WindCutter, mIsLevelOneScaleOne_s, 0x60);
        BOTW_CHECK_OFFSET(WindCutter, mAttackLevel_m, 0x64);
        BOTW_CHECK_OFFSET(WindCutter, mAttackDirType_m, 0x68);
        BOTW_CHECK_OFFSET(WindCutter, mAttackAttrEventKill_a, 0x6c);
        BOTW_CHECK_OFFSET(WindCutter, mFlag70, 0x70);
    }
};
BOTW_CHECK_SIZE(WindCutter, 0x74);

} // namespace uking::action
