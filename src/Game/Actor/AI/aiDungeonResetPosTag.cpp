#include "Game/Actor/AI/aiDungeonResetPosTag.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void DungeonResetPosTag::calc_() {
    auto* actor = rawPtr(mActor);
    if (!botw::abi::call<bool>(0x0339a0e0u, actor))
        return;
    if (botw::abi::call<bool>(0x0339a0d0u, actor)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x100e5634u>("待機")))
            botw::abi::call<void>(0x02585cecu, this);
    } else {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x100e5634u>("待機"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 1u)
            botw::abi::call<void>(0x02585cd8u, this);
    }
}

bool DungeonResetPosTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb50u, 0x1048bb54u, 0x100e5600u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e55f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e55e0u>>(type);
}

BOTW_EXPORT(0x02585b90, (&constructAiZero<DungeonResetPosTag, kAiCtor, 0x100e5644u>));
BOTW_EXPORT(0x02585bf4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02585cfc, &DungeonResetPosTag::calc_);
BOTW_EXPORT(0x02585e58, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02585e94, &aiPostLeave);
BOTW_EXPORT(0x02585ea0, &DungeonResetPosTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
