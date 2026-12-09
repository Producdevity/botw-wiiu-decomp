// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInitFromInCarryBoxSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool InitFromInCarryBoxSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6c4u, 0x1048c6c8u, 0x10113688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113668u>>(type);
}

bool InitFromInCarryBoxSelect::init_(sead::Heap* heap) { return true; }

void InitFromInCarryBoxSelect::leave_() {}

void InitFromInCarryBoxSelect::loadParams_() {
    getStaticParam(&mIsResetInCarryBoxFlag_s, "IsResetInCarryBoxFlag");
    getAITreeVariable(&mIsInitFromCarryBox_a, "IsInitFromCarryBox");
}

bool InitFromInCarryBoxSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool InitFromInCarryBoxSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x026d1ca0, &InitFromInCarryBoxSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d1ab4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d1b08, &InitFromInCarryBoxSelect::init_);
BOTW_EXPORT(0x026d1b6c, &InitFromInCarryBoxSelect::leave_);
BOTW_EXPORT(0x026d1b70, &InitFromInCarryBoxSelect::loadParams_);

BOTW_EXPORT(0x026d1d5c, &InitFromInCarryBoxSelect::isFinished);
BOTW_EXPORT(0x026d1d98, &InitFromInCarryBoxSelect::isFailed);

BOTW_EXPORT(0x026d1a44, (&constructAiZero<InitFromInCarryBoxSelect, kAiCtor, 0x101136ecu>));

} // namespace uking::ai
