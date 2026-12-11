#include "Game/Actor/AI/aiEnemySittingTogether.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct GuestInlineParamPack {
    u8 entries[32 * 52]{};
    be<u32> count{};
};
BOTW_CHECK_SIZE(GuestInlineParamPack, 0x684);

} // namespace

void EnemySittingTogether::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<GuestInlineParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x025f4b30u);
    pack->count = 0u;
    botw::GuestLocal<sead::SafeString> key(rodataStr<0x100f2640u>("TargetPos"));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), rawPtr(mTargetPos24), key.ptr(), -1);
    const char* child = (randomU32(globalRandom(), 100u) < 50u) ? rodataStr<0x100f2630u>("座る")
                                                                : rodataStr<0x100f2638u>("騒ぐ");
    aiChangeChildRaw(this, child, reinterpret_cast<ksys::act::ai::InlineParamPack*>(pack.ptr()));
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x025f4bccu, 0u, 0u);
}

void EnemySittingTogether::loadParams_() {
    getDynamicParam(&mTargetPos24, "TargetPos");
    getAITreeVariable(&mIsNextActionReserved_a, "IsNextActionReserved");
}

bool EnemySittingTogether::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048be4cu, 0x1048be50u, 0x100f2620u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f2610u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f2600u>>(type);
}

BOTW_EXPORT(0x025f452c, (&constructAiZero<EnemySittingTogether, kAiCtor, 0x100f268cu>));
BOTW_EXPORT(0x025f45a4, &EnemySittingTogether::enter_);
BOTW_EXPORT(0x025f4914, &EnemySittingTogether::loadParams_);
BOTW_EXPORT(0x025f4f64, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025f4fa0, &aiPostLeave);
BOTW_EXPORT(0x025f4fac, &EnemySittingTogether::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025f5068, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
