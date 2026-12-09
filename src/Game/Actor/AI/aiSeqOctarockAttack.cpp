#include "Game/Actor/AI/aiSeqOctarockAttack.h"

namespace uking::ai {

bool SeqOctarockAttack::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028964b4u, this, heap);
}

bool SeqOctarockAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d960u, 0x1048d964u, 0x10150118u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d958u, 0x1048d95cu, 0x10150108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101500f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101500e8u>>(type);
}

void SeqOctarockAttack::loadParams_() { botw::abi::call<void>(0x028966b0u, this); }

BOTW_EXPORT(0x02892f0c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02896460u>);
BOTW_EXPORT(0x02892f60, &SeqOctarockAttack::init_);
BOTW_EXPORT(0x02893198, &aiPostLeave);
BOTW_EXPORT(0x02893278, &SeqOctarockAttack::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02892ea8, (&constructAiZero<SeqOctarockAttack, 0x028963d4u, 0x10150148u, 0x0u>));
BOTW_EXPORT(0x028930dc, &SeqOctarockAttack::loadParams_);

} // namespace uking::ai
