// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSeqTrgPartsNotice.h"

namespace uking::ai {

void SeqTrgPartsNotice::loadParams_() {
    botw::abi::call<void>(0x028986c0u, this); // base::loadParams_
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(&mIsFinishByNoNoticeActionEnd_s, "IsFinishByNoNoticeActionEnd");
}

bool SeqTrgPartsNotice::init_(sead::Heap* heap) { return true; }

void SeqTrgPartsNotice::leave_() {}

bool SeqTrgPartsNotice::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d9c0u, 0x1048d9c4u, 0x101512c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x101512b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101512a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10151290u>>(type);
}

BOTW_EXPORT(0x02897efc, &SeqTrgPartsNotice::loadParams_);

BOTW_EXPORT(0x02897b38, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02897b8c, &SeqTrgPartsNotice::init_);
BOTW_EXPORT(0x02897ef8, &SeqTrgPartsNotice::leave_);
BOTW_EXPORT(0x02898314, &SeqTrgPartsNotice::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
