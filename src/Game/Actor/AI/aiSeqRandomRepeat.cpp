// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqRandomRepeat.h"

namespace uking::ai {

bool SeqRandomRepeat::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d980u, 0x1048d984u, 0x101507bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101507acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015079cu>>(type);
}

bool SeqRandomRepeat::init_(sead::Heap* heap) { return true; }

void SeqRandomRepeat::leave_() {}

void SeqRandomRepeat::loadParams_() {
    getStaticParam(&mMinActionNum_s, "MinActionNum");
    getStaticParam(&mMaxActionNum_s, "MaxActionNum");
    getStaticParam(&mIsEndChangeable_s, "IsEndChangeable");
}

BOTW_EXPORT(0x0289561c, &SeqRandomRepeat::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028956d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289535c, &SeqRandomRepeat::init_);
BOTW_EXPORT(0x028954fc, &SeqRandomRepeat::leave_);
BOTW_EXPORT(0x02895500, &SeqRandomRepeat::loadParams_);

} // namespace uking::ai
