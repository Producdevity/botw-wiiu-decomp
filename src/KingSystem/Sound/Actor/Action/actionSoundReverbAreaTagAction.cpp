// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace ksys::snd {

class SoundReverbAreaTagAction : public act::ai::ActionBase {
  public:
    void loadParams_();

    BOTW_PAD(0x10, 0x38);
    gptr<const be<f32>> mParam0;
    gptr<const be<f32>> mParam1;
    gptr<const be<f32>> mParam2;
    gptr<const be<f32>> mParam3;
    gptr<const be<f32>> mParam4;
    gptr<const be<f32>> mParam5;
    BOTW_PAD(0x60, 0x8c);
    be<f32> mVal0;
    be<f32> mVal1;
    be<f32> mVal2;
    be<f32> mVal3;
    be<f32> mVal4;
    be<f32> mVal5;
};
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mParam0, 0x48);
BOTW_CHECK_OFFSET(SoundReverbAreaTagAction, mVal0, 0xec);

void SoundReverbAreaTagAction::loadParams_() {
#if BOTW_GUEST_LAYOUT
    auto load_f32 = [this](gptr<const be<f32>>* out, u32 key_addr) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
        botw::abi::call<void>(kGetMapUnitParamFloat, this, out, key.ptr());
    };
    load_f32(&mParam0, 0x102d3924u);
    load_f32(&mParam1, 0x102d3934u);
    load_f32(&mParam2, 0x102d395cu);
    load_f32(&mParam3, 0x102d3944u);
    load_f32(&mParam4, 0x102d3950u);
    load_f32(&mParam5, 0x102d3978u);

    if (mParam0)
        mVal0 = *mParam0;
    if (mParam1)
        mVal1 = *mParam1;
    if (mParam2)
        mVal2 = *mParam2;
    if (mParam3)
        mVal3 = *mParam3;
    if (mParam4)
        mVal4 = *mParam4;
    if (mParam5)
        mVal5 = *mParam5;
#endif
}

BOTW_EXPORT(0x0350d190, &SoundReverbAreaTagAction::loadParams_);

} // namespace ksys::snd
