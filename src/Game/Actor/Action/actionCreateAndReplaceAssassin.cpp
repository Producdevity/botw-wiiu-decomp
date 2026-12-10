// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCreateAndReplaceAssassin.h"

namespace uking::action {

void CreateAndReplaceAssassin::loadParams_() { getDynamicParam(&mOffset_d, "Offset"); }

bool CreateAndReplaceAssassin::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487d38u, 0x10487d3cu, 0x1002d928u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002d918u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002d908u>>(type);
}

bool CreateAndReplaceAssassin::init_(sead::Heap* heap) {
    (void)heap;
    botw::abi::call<void>(0x0214ae5cu, this);
    return true;
}

BOTW_EXPORT(0x0214b174, &CreateAndReplaceAssassin::init_);
BOTW_EXPORT(0x0214ae08, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0214b348, &CreateAndReplaceAssassin::loadParams_);
BOTW_EXPORT(0x0214b78c, &CreateAndReplaceAssassin::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
