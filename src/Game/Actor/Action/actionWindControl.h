// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class WindControl : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool hasUpdateForPreDeleteCb();
    void loadParams_();

  protected:
    u8 mStatePad[0x74]{};
    gptr<const be<f32>> mRadius_s{};
    gptr<const be<f32>> mMaxSpeed_s{};
    gptr<const be<f32>> mMaxRadSpeed_s{};
    gptr<const be<f32>> mRadAccel_s{};
    gptr<const be<f32>> mTemperature_s{};
    gptr<const be<bool>> mUseEnvTemperature_s{};
    gptr<const be<bool>> mIsModelControlOnly_s{};
    sead::SafeString mTargetNodeName_s{};
    be<f32> mCurrentRadSpeed{};
    u8 mWindSub[0x5c]{};
    be<u8> mIsLength{};
    BOTW_PAD(0x109, 0x07);
    be<f32> mField110{};
    be<f32> mField114{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WindControl, mRadius_s, 0x84);
        BOTW_CHECK_OFFSET(WindControl, mMaxSpeed_s, 0x88);
        BOTW_CHECK_OFFSET(WindControl, mMaxRadSpeed_s, 0x8c);
        BOTW_CHECK_OFFSET(WindControl, mRadAccel_s, 0x90);
        BOTW_CHECK_OFFSET(WindControl, mTemperature_s, 0x94);
        BOTW_CHECK_OFFSET(WindControl, mUseEnvTemperature_s, 0x98);
        BOTW_CHECK_OFFSET(WindControl, mIsModelControlOnly_s, 0x9c);
        BOTW_CHECK_OFFSET(WindControl, mTargetNodeName_s, 0xa0);
        BOTW_CHECK_OFFSET(WindControl, mWindSub, 0xac);
        BOTW_CHECK_OFFSET(WindControl, mIsLength, 0x108);
        BOTW_CHECK_OFFSET(WindControl, mField110, 0x110);
        BOTW_CHECK_OFFSET(WindControl, mField114, 0x114);
    }
};
BOTW_CHECK_SIZE(WindControl, 0x118);

} // namespace uking::action
