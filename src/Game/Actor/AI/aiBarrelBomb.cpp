#include "Game/Actor/AI/aiBarrelBomb.h"
#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_SimpleLiftable(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params);

void BarrelBomb::enter_(ksys::act::ai::InlineParamPack* params) {
    enter_SimpleLiftable(this, params);
    auto* field_f4 = rawPtr(actorView(rawPtr(mActor))->mFieldF4);
    if (!field_f4)
        return;
    if (*mIsDisableGravity_s == 0u)
        return;
    if (mGravityDisabled != 0u)
        return;
    botw::abi::call<void>(0x03489294u, field_f4, 1u);
    mGravityDisabled = 1u;
}

bool BarrelBomb::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b588u, 0x1048b58cu, 0x100d3078u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b260u, 0x1048b25cu, 0x100d3068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d3058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d3048u>>(type);
}

BOTW_EXPORT(0x0250c268, &BarrelBomb::enter_);
BOTW_EXPORT(0x0250c504, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250c540, &aiPostLeave);
BOTW_EXPORT(0x0250c550, &BarrelBomb::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
