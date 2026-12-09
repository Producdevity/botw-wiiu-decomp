// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GanonThrowMultiTornado : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x4c]{};
    gptr<const sead::Vector3f> mAppearOffset1_s{};
    sead::SafeString mThrowPartsName1_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GanonThrowMultiTornado, mAppearOffset1_s, 0x5c);
        BOTW_CHECK_OFFSET(GanonThrowMultiTornado, mThrowPartsName1_d, 0x60);
    }
};
BOTW_CHECK_SIZE(GanonThrowMultiTornado, 0x68);

} // namespace uking::action
