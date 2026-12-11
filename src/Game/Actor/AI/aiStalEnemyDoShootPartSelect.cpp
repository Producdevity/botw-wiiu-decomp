// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyDoShootPartSelect.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool StalEnemyDoShootPartSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc18u, 0x1048dc1cu, 0x1015cdccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015cdbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015cdacu>>(type);
}

bool StalEnemyDoShootPartSelect::init_(sead::Heap* heap) { return true; }

void StalEnemyDoShootPartSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const u32 r = botw::abi::call<u32>(0x030c499cu, globalRandom());
    const s32 roll = static_cast<s32>(r & 0x7fffffffu) % 100 + 1;
    if (roll <= static_cast<s32>(*mShootRate_s) &&
        botw::abi::call<bool>(0x02b5e924u, rawPtr(mActor))) {
        aiChangeChildRaw(
            this,
            rodataStr<0x1015cde4u>("\343\203\221\343\203\274\343\203\204\346\212\225\343\201\222"),
            params);
    } else {
        aiChangeChildRaw(this, rodataStr<0x1015cddcu>("\351\200\232\345\270\270"), params);
    }
}

void StalEnemyDoShootPartSelect::leave_() {}

void StalEnemyDoShootPartSelect::loadParams_() { getStaticParam(&mShootRate_s, "ShootRate"); }

BOTW_EXPORT(0x028ed450, &StalEnemyDoShootPartSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028ed13c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ed190, &StalEnemyDoShootPartSelect::init_);
BOTW_EXPORT(0x028ed198, &StalEnemyDoShootPartSelect::enter_);
BOTW_EXPORT(0x028ed338, &StalEnemyDoShootPartSelect::leave_);
BOTW_EXPORT(0x028ed33c, &StalEnemyDoShootPartSelect::loadParams_);

BOTW_EXPORT(0x028ed0d0, (&constructAiZero<StalEnemyDoShootPartSelect, kAiCtor, 0x1015ce08u>));

} // namespace uking::ai
