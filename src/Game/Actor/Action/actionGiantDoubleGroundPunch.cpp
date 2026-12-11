// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantDoubleGroundPunch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct GiantSub424View {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[0x04]{};
};
BOTW_CHECK_OFFSET(GiantSub424View, mSub08, 0x08);

} // namespace

void GiantDoubleGroundPunch::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0221c7a8u, this, params);
    mFlags.reset(Flag_Changeable);

    for (u32 i = 0; i < 4u; ++i) {
        mSlots[i].mActive = 0;
    }

    if (auto* sub = detail::vcallAt<GiantSub424View*>(detail::ptrOf(mActor), 0xe8, 0x424)) {
        botw::abi::call<void>(0x032fdfbcu, sub->mSub08, 0);
        botw::abi::call<void>(0x032ff5a8u, sub->mSub08, &mASName);
    } else {
        detail::vcallAt<void>(&mASName, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, mASName.cstr(), 0, 0, 0,
                              detail::readGlobal<f32>(0x100642d4u));
    }

    mFieldEc = 0u;
    mField118 = detail::readGlobal<f32>(0x100642d0u);
    mFlagF1 = 0;
    mFlagF0 = 1;
}

bool GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890fcu, 0x104890f8u, 0x100641f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488d84u, 0x10488d88u, 0x100641e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x100641d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100641c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100641b8u>>(type);
}

BOTW_EXPORT(0x0225aac8, &GiantDoubleGroundPunch::enter_);
BOTW_EXPORT(0x0225cbc0, &GiantDoubleGroundPunch::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
