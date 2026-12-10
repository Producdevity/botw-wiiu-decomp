#include "Game/Actor/AI/aiEquipConditionSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void EquipConditionSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const char* child =
        botw::abi::call<bool>(0x0294fcecu, rawPtr(mActor), static_cast<s32>(*mWeaponIdx_s))
            ? rodataStr<0x100f4d14u>("炎上")
            : rodataStr<0x100f4d1cu>("通常");
    aiChangeChildRaw(this, child, params);
}

void EquipConditionSelect::calc_() {
    auto* child = vcallGetCurrentChild();
    auto isCurrentChild = [this](const char* name) {
        botw::GuestLocal<sead::SafeString> key(name);
        return botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u;
    };
    if (vcallSelf<u32, 0x2cu>(child) != 0u || vcallSelf<u32, 0x24u>(child) != 0u) {
        if (isCurrentChild(rodataStr<0x100f4d24u>("炎上"))) {
            aiChangeChildRaw(this, rodataStr<0x100f4d2cu>("通常"));
        } else {
            botw::abi::call<void>(kActionSetFinished, this);
        }
        return;
    }
    if (vcallSelf<u32, 0x34u>(child) == 0u)
        return;
    if (botw::abi::call<u32>(0x0294fcecu, rawPtr(mActor), static_cast<s32>(*mWeaponIdx_s)) != 0u) {
        if (isCurrentChild(rodataStr<0x100f4d2cu>("通常"))) {
            aiChangeChildRaw(this, rodataStr<0x100f4d24u>("炎上"));
        }
    } else {
        if (isCurrentChild(rodataStr<0x100f4d24u>("炎上"))) {
            aiChangeChildRaw(this, rodataStr<0x100f4d2cu>("通常"));
        }
    }
}

bool EquipConditionSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048beecu, 0x1048bef0u, 0x100f4d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f4cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f4ce4u>>(type);
}

BOTW_EXPORT(0x02604520, (&constructAiZero<EquipConditionSelect, kAiCtor, 0x100f4d48u>));
BOTW_EXPORT(0x0260458c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026045e8, &EquipConditionSelect::enter_);
BOTW_EXPORT(0x0260465c, &EquipConditionSelect::calc_);
BOTW_EXPORT(0x026048a0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026048dc, &aiPostLeave);
BOTW_EXPORT(0x026048e8, &EquipConditionSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
