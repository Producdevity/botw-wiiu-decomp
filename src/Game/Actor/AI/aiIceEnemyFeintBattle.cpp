#include "Game/Actor/AI/aiIceEnemyFeintBattle.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void IceEnemyFeintBattle::calc_() {
    auto* child = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    bool is_feint_done = false;
    if (aiIsChildFinished(child) || aiIsChildFailed(child)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10112b78u>(""))) {
            is_feint_done = true;
        }
    }

    auto* cur = virtualCall<ksys::act::ai::ActionBase*>(this, 0x0cu, 25u);
    if (is_feint_done) {
        if (!aiIsChildFailed(cur)) {
            botw::abi::call<void>(0x02596b9cu, this);
            virtualCall<void>(this, 0x0cu, 36u);
            return;
        }
        aiSetFailed(this);
        return;
    }

    bool can_feint = false;
    if (aiIsChildChangeable(cur)) {
        if (aiIsCurrentChildRaw(this, rodataStr<0x10112b88u>(""))) {
            can_feint = true;
        }
    }
    if (can_feint && botw::abi::call<s32>(0x026cbd58u, this) != 0 &&
        botw::abi::call<s32>(0x025977d0u, this) != 0) {
        botw::abi::call<void>(0x026cbeb4u, this);
        return;
    }
    botw::abi::call<void>(0x025a8830u, this);
}

bool IceEnemyFeintBattle::isChangeable() const { return forwardChildBool<0x34u>(this); }

void IceEnemyFeintBattle::loadParams_() { botw::abi::call<void>(0x025a8b90u, this); }

BOTW_EXPORT(0x026cbd04, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025a872cu>);
BOTW_EXPORT(0x026cbf64, &IceEnemyFeintBattle::calc_);
BOTW_EXPORT(0x026cc304, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026cc340, &aiPostLeave);
BOTW_EXPORT(0x026cc34c, &IceEnemyFeintBattle::isChangeable);

BOTW_EXPORT(0x026cbca0, (&constructAiZero<IceEnemyFeintBattle, 0x025a86c0u, 0x10112ba0u, 0x0u>));
BOTW_EXPORT(0x026cc164, &IceEnemyFeintBattle::loadParams_);

} // namespace uking::ai
