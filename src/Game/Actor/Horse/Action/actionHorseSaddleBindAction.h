// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseSaddleBindAction : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x1224]{};
    gptr<be<bool>> mIsLeftBind_d{};
    gptr<be<bool>> mIsRightBind_d{};
    gptr<be<bool>> mIsZelda_d{};
    gptr<ksys::act::BaseProcLink> mRider_d{};
    gptr<ksys::act::BaseProcLink> mHorse_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseSaddleBindAction, mIsLeftBind_d, 0x1234);
        BOTW_CHECK_OFFSET(HorseSaddleBindAction, mIsRightBind_d, 0x1238);
        BOTW_CHECK_OFFSET(HorseSaddleBindAction, mIsZelda_d, 0x123c);
        BOTW_CHECK_OFFSET(HorseSaddleBindAction, mRider_d, 0x1240);
        BOTW_CHECK_OFFSET(HorseSaddleBindAction, mHorse_d, 0x1244);
    }
};
BOTW_CHECK_SIZE(HorseSaddleBindAction, 0x1248);

} // namespace uking::action
