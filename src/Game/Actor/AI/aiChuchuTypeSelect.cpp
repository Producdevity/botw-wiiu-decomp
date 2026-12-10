#include "Game/Actor/AI/aiChuchuTypeSelect.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void ChuchuTypeSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 type = botw::abi::call<u32>(0x02b17090u, rawPtr(mActor));
    switch (type) {
    case 1:
        aiChangeChildRaw(this, rodataStr<0x100db3d8u>("ファイア"), params);
        break;
    case 2:
        aiChangeChildRaw(this, rodataStr<0x100db3e8u>("エレキ"), params);
        break;
    case 3:
        aiChangeChildRaw(this, rodataStr<0x100db3f4u>("アイス"), params);
        break;
    default:
        aiChangeChildRaw(this, rodataStr<0x100db3c8u>("ノーマル"), params);
        break;
    }
}

bool ChuchuTypeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b848u, 0x1048b84cu, 0x100db3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100db39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100db38cu>>(type);
}

bool ChuchuTypeSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool ChuchuTypeSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02545c88, (&constructAiZero<ChuchuTypeSelect, kAiCtor, 0x100db408u>));
BOTW_EXPORT(0x02545cec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02545d48, &ChuchuTypeSelect::enter_);
BOTW_EXPORT(0x02545e48, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02545e84, &aiPostLeave);
BOTW_EXPORT(0x02545e90, &ChuchuTypeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02545f4c, &ChuchuTypeSelect::isFinished);

BOTW_EXPORT(0x02545f88, &ChuchuTypeSelect::isFailed);

} // namespace uking::ai
