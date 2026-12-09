// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChemicalStayObjectRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ChemicalStayObjectRoot::loadParams_() { getStaticParam(&mIsCheckDelete_s, "IsCheckDelete"); }

bool ChemicalStayObjectRoot::init_(sead::Heap* heap) { return true; }

void ChemicalStayObjectRoot::leave_() {}

bool ChemicalStayObjectRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7b8u, 0x1048b7bcu, 0x100d9a98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d9a88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d9a78u>>(type);
}

BOTW_EXPORT(0x0253dafc, &ChemicalStayObjectRoot::loadParams_);

BOTW_EXPORT(0x0253d930, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0253d984, &ChemicalStayObjectRoot::init_);
BOTW_EXPORT(0x0253daf8, &ChemicalStayObjectRoot::leave_);
BOTW_EXPORT(0x0253dc5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0253dca4, &ChemicalStayObjectRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
