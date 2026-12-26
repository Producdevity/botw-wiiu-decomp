// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "math/seadVector.h"

namespace uking::action {

class PlayerParashawlGlideBase : public ksys::act::ai::Action {
  public:
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();

  protected:
    u8 mStatePad[0x4]{};
    gptr<const be<f32>> mGlideSpeedMax_s{};
    gptr<const be<f32>> mLv2GlideSpeedMax_s{};
    gptr<const be<f32>> mGlideBodyFrontX_s{};
    gptr<const be<f32>> mGlideBodyBackX_s{};
    gptr<const be<f32>> mGlideBodySideZ_s{};
    gptr<const be<f32>> mGlideRotMax_s{};
    gptr<const be<f32>> mGlideRotMin_s{};
    gptr<const be<f32>> mGlideRotRate_s{};
    gptr<const be<f32>> mWindScale_s{};
    gptr<const be<f32>> mOverSpeedDec_s{};
    gptr<const be<f32>> mGlideRotSpeed_s{};
    gptr<const be<f32>> mGlideNoSideAngle_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideSpeedMax_s, 0x14);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mLv2GlideSpeedMax_s, 0x18);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideBodyFrontX_s, 0x1c);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideBodyBackX_s, 0x20);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideBodySideZ_s, 0x24);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideRotMax_s, 0x28);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideRotMin_s, 0x2c);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideRotRate_s, 0x30);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mWindScale_s, 0x34);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mOverSpeedDec_s, 0x38);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideRotSpeed_s, 0x3c);
        BOTW_CHECK_OFFSET(PlayerParashawlGlideBase, mGlideNoSideAngle_s, 0x40);
    }
};
BOTW_CHECK_SIZE(PlayerParashawlGlideBase, 0x44);

} // namespace uking::action
