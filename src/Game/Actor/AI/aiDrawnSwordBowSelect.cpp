// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDrawnSwordBowSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool DrawnSwordBowSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb08u, 0x1048bb0cu, 0x100e47a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e4798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e4788u>>(type);
}

bool DrawnSwordBowSelect::init_(sead::Heap* heap) { return true; }

void DrawnSwordBowSelect::leave_() {}

void DrawnSwordBowSelect::loadParams_() {
    getStaticParam(&mCloseWeaponIdx_s, "CloseWeaponIdx");
    getStaticParam(&mBowWeaponIdx_s, "BowWeaponIdx");
}

BOTW_EXPORT(0x025819a0, &DrawnSwordBowSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02581158, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025811ac, &DrawnSwordBowSelect::init_);
BOTW_EXPORT(0x02581628, &DrawnSwordBowSelect::leave_);
BOTW_EXPORT(0x0258162c, &DrawnSwordBowSelect::loadParams_);

BOTW_EXPORT(0x025810e8, (&constructAiZero<DrawnSwordBowSelect, kAiCtor, 0x100e4818u>));

} // namespace uking::ai
