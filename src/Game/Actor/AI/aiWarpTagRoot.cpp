#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiWarpTagRoot.h"

namespace uking::ai {

void WarpTagRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    struct WorldPosView {
        BOTW_PAD(0x00, 0x518);
        be<f32> mX{};
        be<f32> mY{};
        be<f32> mZ{};
    };
    BOTW_CHECK_OFFSET(WorldPosView, mX, 0x518);

    mField4c = 0u;
    mField24 = 0.0f;
    mField4d = 0u;
    mField20 = 0.0f;
    auto* world = rawPtr(botw::global_at<gptr<const WorldPosView>, 0x1047be88u>());
    mSavedPos.y = static_cast<f32>(static_cast<f64>(static_cast<f32>(world->mY)));
    mSavedPos.z = static_cast<f32>(static_cast<f64>(static_cast<f32>(world->mZ)));
    mSavedPos.x = static_cast<f32>(static_cast<f64>(static_cast<f32>(world->mX)));
    virtualCall<void>(rawPtr(mActor), 0xe8u, 106u);
}

bool WarpTagRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e1f4u, 0x1048e1f8u, 0x1016ffdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016ffccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016ffbcu>>(type);
}

BOTW_EXPORT(0x0296a85c, &WarpTagRoot::enter_);
BOTW_EXPORT(0x0296b06c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0296b0a8, &aiPostLeave);
BOTW_EXPORT(0x0296b0b4, &WarpTagRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0296b170, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
