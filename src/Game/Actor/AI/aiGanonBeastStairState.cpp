#include "Game/Actor/AI/aiGanonBeastStairState.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void GanonBeastStairState::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 state = botw::abi::call<u32>(0x02b29ba0u, rawPtr(mActor));
    mStairState = state;
    switch (state) {
    case 1:
        aiChangeChildRaw(this, rodataStr<0x100fcec0u>("段階２"), params);
        break;
    case 2:
        aiChangeChildRaw(this, rodataStr<0x100fceccu>("段階３"), params);
        break;
    case 3:
        aiChangeChildRaw(this, rodataStr<0x100fced8u>("段階４"), params);
        break;
    default:
        aiChangeChildRaw(this, rodataStr<0x100fceb4u>("段階１"), params);
        break;
    }
}

bool GanonBeastStairState::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c124u, 0x1048c128u, 0x100fce98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fce88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fce78u>>(type);
}

BOTW_EXPORT(0x02639a60, (&constructAiZero<GanonBeastStairState, kAiCtor, 0x100fcf1cu>));
BOTW_EXPORT(0x02639acc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02639b28, &GanonBeastStairState::enter_);
BOTW_EXPORT(0x02639dc4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02639e00, &aiPostLeave);
BOTW_EXPORT(0x02639e0c, &GanonBeastStairState::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
