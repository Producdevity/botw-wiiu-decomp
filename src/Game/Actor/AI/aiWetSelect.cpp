// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWetSelect.h"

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

BOTW_EXPORT(0x02974df4, &WetSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02974be8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02974c3c, &WetSelect::init_);
BOTW_EXPORT(0x02974cf4, &WetSelect::leave_);
BOTW_EXPORT(0x02974cf8, &WetSelect::loadParams_);

} // namespace uking::ai
