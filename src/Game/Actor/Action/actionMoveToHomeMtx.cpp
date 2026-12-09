// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveToHomeMtx.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool MoveToHomeMtx::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b24u, 0x10489b28u, 0x1007db40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007db30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007db20u>>(type);
}

bool MoveToHomeMtx::init_(sead::Heap* heap) { return true; }

void MoveToHomeMtx::enter_(ksys::act::ai::InlineParamPack* params) {}

void MoveToHomeMtx::leave_() {}

void MoveToHomeMtx::loadParams_() {
    getStaticParam(&mToHomeMtxLocal_s, "ToHomeMtxLocal");
    getStaticParam(&mSetEnd_s, "SetEnd");
    getStaticParam(&mDisableModelDraw_s, "DisableModelDraw");
}

BOTW_EXPORT(0x022ff5b8, &MoveToHomeMtx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022ff310, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ff364, &MoveToHomeMtx::init_);
BOTW_EXPORT(0x022ff36c, &MoveToHomeMtx::enter_);
BOTW_EXPORT(0x022ff440, &MoveToHomeMtx::leave_);
BOTW_EXPORT(0x022ff444, &MoveToHomeMtx::loadParams_);

BOTW_EXPORT(0x022ff284, &constructAction<MoveToHomeMtx, 0x1007db88u>);

} // namespace uking::action
