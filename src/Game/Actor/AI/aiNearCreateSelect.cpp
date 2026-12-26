#include "Game/Actor/AI/aiNearCreateSelect.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/actorHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool NearCreateSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cdc0u, 0x1048cdc4u, 0x1012c44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012c43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012c42cu>>(type);
}

bool NearCreateSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool NearCreateSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

bool NearCreateSelect::isNearCreate() const {
    constexpr u32 kWorldMgr = 0x1047be88u;
    if (!detail::readBool(*mIsNearCreate_m))
        return false;
    const auto* world_mgr = detail::readGlobalPtr(kWorldMgr);
    if (detail::readField<u32>(world_mgr, 0x530) != 1u ||
        detail::readField<u32>(world_mgr, 0x638) != 1u ||
        detail::readField<u32>(world_mgr, 0x63c) != 1u) {
        return true;
    }
    return botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0x0814022au) == 0u &&
           botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0xa4c7ba34u) == 0u;
}

void NearCreateSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isNearCreate()) {
        botw::abi::call<void>(kAiChangeChildByName, this,
                              detail::globalPtr<const char>(0x1012c46cu), params);
    } else {
        botw::abi::call<void>(kAiChangeChildByName, this,
                              detail::globalPtr<const char>(0x1012c45cu), params);
    }
}

BOTW_EXPORT(0x0278712c, (&constructAiZero<NearCreateSelect, kAiCtor, 0x1012c494u>));
BOTW_EXPORT(0x02787198, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02787390, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027873cc, &aiPostLeave);
BOTW_EXPORT(0x027873d8, &NearCreateSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02787494, &NearCreateSelect::isFinished);
BOTW_EXPORT(0x027874d0, &NearCreateSelect::isFailed);
BOTW_EXPORT(0x027871f4, &NearCreateSelect::enter_);

} // namespace uking::ai
