// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWetSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool WetSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e294u, 0x1048e298u, 0x101720ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101720bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101720acu>>(type);
}

bool WetSelect::init_(sead::Heap* heap) { return true; }

void WetSelect::leave_() {}

void WetSelect::loadParams_() { getStaticParam(&mWetRateThreashold_s, "WetRateThreashold"); }

bool WetSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool WetSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x02974df4, &WetSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02974be8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02974c3c, &WetSelect::init_);
BOTW_EXPORT(0x02974cf4, &WetSelect::leave_);
BOTW_EXPORT(0x02974cf8, &WetSelect::loadParams_);

BOTW_EXPORT(0x02974eb0, &WetSelect::isFinished);

BOTW_EXPORT(0x02974b7c, (&constructAiZero<WetSelect, kAiCtor, 0x1017210cu>));
BOTW_EXPORT(0x02974eec, &WetSelect::isFailed);

} // namespace uking::ai
