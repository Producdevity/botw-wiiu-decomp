// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeScene.h"

namespace uking::action {

bool ChangeScene::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487bc4u, 0x10487bc8u, 0x1002a3a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487bbcu, 0x10487bc0u, 0x1002a390u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002a380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002a370u>>(type);
}

bool ChangeScene::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021399c4u, this, heap);
}
void ChangeScene::leave_() { botw::abi::tail_call<void>(0x021399f0u, this); }

BOTW_EXPORT(0x02138698, &ChangeScene::init_);
BOTW_EXPORT(0x02138844, &ChangeScene::leave_);
BOTW_EXPORT(0x02138644, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02139970u>);
BOTW_EXPORT(0x02139788, &ChangeScene::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
