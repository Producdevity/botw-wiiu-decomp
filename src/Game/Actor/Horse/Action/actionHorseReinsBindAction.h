// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class HorseReinsBindAction : public ksys::act::ai::Action {
  public:
    void calc_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0xa64]{};
    gptr<be<bool>> mIsLeftBind_d{};
    gptr<be<bool>> mIsRightBind_d{};
    gptr<ksys::act::BaseProcLink> mRider_d{};
    gptr<ksys::act::BaseProcLink> mHorse_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(HorseReinsBindAction, mIsLeftBind_d, 0xa74);
        BOTW_CHECK_OFFSET(HorseReinsBindAction, mIsRightBind_d, 0xa78);
        BOTW_CHECK_OFFSET(HorseReinsBindAction, mRider_d, 0xa7c);
        BOTW_CHECK_OFFSET(HorseReinsBindAction, mHorse_d, 0xa80);
    }
};
BOTW_CHECK_SIZE(HorseReinsBindAction, 0xa84);

} // namespace uking::action
