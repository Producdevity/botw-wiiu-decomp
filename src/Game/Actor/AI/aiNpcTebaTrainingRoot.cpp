#include "Game/Actor/AI/aiNpcTebaTrainingRoot.h"

namespace uking::ai {

bool NpcTebaTrainingRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x027b83f0u, this, heap);
}

void NpcTebaTrainingRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool NpcTebaTrainingRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cee0u, 0x1048cee4u, 0x10132874u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10132864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10132854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101327dcu>>(type);
}

void NpcTebaTrainingRoot::loadParams_() { botw::abi::call<void>(0x027bdaacu, this); }

BOTW_EXPORT(0x027cbc5c, &NpcTebaTrainingRoot::init_);
BOTW_EXPORT(0x027cbdec, &NpcTebaTrainingRoot::leave_);
BOTW_EXPORT(0x027cc03c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027cc078, &aiPostLeave);
BOTW_EXPORT(0x027cc08c, &NpcTebaTrainingRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027cbdf0, &NpcTebaTrainingRoot::loadParams_);

} // namespace uking::ai
