// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpToActor.h"

#include "Game/Actor/Action/actionCommon.h"
#include "botw/globals.h"

namespace uking::action {

WarpToActor* WarpToActor::construct(WarpToActor* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<WarpToActor*>(0x0308e578u, 0x70u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100b9e5cu);
    self->mDestinationX_d = nullptr;
    self->mDestinationY_d = nullptr;
    self->mDestinationZ_d = nullptr;
    self->mDirectionY_d = nullptr;
    self->mRotToVec3f_d = nullptr;
    for (s32 off = 0x24; off <= 0x2c; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
#if !BOTW_GUEST_LAYOUT
    self->mActorName_d.mStringTop = "";
    self->mGameDataVec3fRotDir_d.mStringTop = "";
#endif

    const auto* mtx_ident = botw::global_ptr_at<const be<u32>, 0x10549864u>();
    for (s32 i = 0; i < 12; ++i)
        detail::writeField<u32>(self, 0x34 + i * 4, static_cast<u32>(mtx_ident[i]));

    const auto* vec_init = botw::global_ptr_at<const be<u32>, 0x10549e00u>();
    for (s32 i = 0; i < 3; ++i)
        detail::writeField<u32>(self, 0x64 + i * 4, static_cast<u32>(vec_init[i]));

    return self;
}

void WarpToActor::loadParams_() {
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
    getDynamicParam(&mRotToVec3f_d, "RotToVec3f");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mGameDataVec3fRotDir_d, "GameDataVec3fRotDir");
}

bool WarpToActor::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aef0u, 0x1048aeecu, 0x100b9da8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b9d98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b9d88u>>(type);
}

BOTW_EXPORT(0x02454f20, &WarpToActor::construct);
BOTW_EXPORT(0x02455068, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024551dc, &WarpToActor::loadParams_);
BOTW_EXPORT(0x0245647c, &WarpToActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
