// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LifeChangeDemoCaller : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;
    bool isChangeable() const;

  protected:
    gptr<const be<f32>> mLifeRatio_s{};
    gptr<const be<bool>> mOnlyOnce_s{};
    gptr<const be<bool>> mIsIgnorePlayerLand_s{};
    sead::SafeString mDemoName_s{};
    sead::SafeString mDemoEntryPoint_s{};
    u8 mDemoCaller[0x174]{};
    be<s32> mPrevLife{};
    u8 mCalled{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mLifeRatio_s, 0x20);
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mOnlyOnce_s, 0x24);
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mIsIgnorePlayerLand_s, 0x28);
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mDemoName_s, 0x2c);
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mDemoEntryPoint_s, 0x34);
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mDemoCaller, 0x3c);
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mPrevLife, 0x1b0);
        BOTW_CHECK_OFFSET(LifeChangeDemoCaller, mCalled, 0x1b4);
    }
};
BOTW_CHECK_SIZE(LifeChangeDemoCaller, 0x1b8);

} // namespace uking::ai
