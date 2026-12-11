// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Behavior/behaviorYunBoIconInfo.h"

namespace uking::behavior {

namespace {
#if BOTW_GUEST_LAYOUT
struct ActorPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(ActorPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorPosView, mPosZ, 0x224);

struct YunBoIconArg {
    be<u32> mType;
    be<u32> mPad;
    be<f32> mX;
    be<f32> mY;
    be<f32> mZ;
};
BOTW_CHECK_SIZE(YunBoIconArg, 0x14);
#endif
} // namespace

void YunBoIconInfo::calc() {
#if BOTW_GUEST_LAYOUT
    const auto* actor = reinterpret_cast<const ActorPosView*>(static_cast<const void*>(mActor));
    const auto* zero_vec = botw::guest_to_host<const be<f32>>(0x10549dd0u);
    botw::GuestLocal<YunBoIconArg> arg{};
    arg->mType = 0u;
    arg->mPad = 0u;
    arg->mX = zero_vec[0];
    arg->mY = zero_vec[1];
    arg->mZ = zero_vec[2];
    arg->mX = actor->mPosX;
    arg->mY = actor->mPosY;
    arg->mZ = actor->mPosZ;

    const u32 mode = static_cast<u32>(*mIconMode);
    if (mode == 0u)
        arg->mType = 1u;
    else if (mode == 1u)
        arg->mType = 0u;

    botw::abi::call<void>(0x03077da4u, arg.ptr());
    botw::abi::call<void>(0x03077db4u, static_cast<u32>(*mShowIcon));
#endif
}

BOTW_EXPORT(0x029e5130, &YunBoIconInfo::calc);

} // namespace uking::behavior
