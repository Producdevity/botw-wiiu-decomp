// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiColGroundHitSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool ColGroundHitSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b8c0u, 0x1048b8c4u, 0x100dcea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100dce98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100dce88u>>(type);
}

bool ColGroundHitSelect::init_(sead::Heap* heap) { return true; }

void ColGroundHitSelect::leave_() {}

void ColGroundHitSelect::loadParams_() { getStaticParam(&mIsCheckEachFrame_s, "IsCheckEachFrame"); }

bool ColGroundHitSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool ColGroundHitSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0254f758, &ColGroundHitSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0254f490, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0254f4e4, &ColGroundHitSelect::init_);
BOTW_EXPORT(0x0254f658, &ColGroundHitSelect::leave_);
BOTW_EXPORT(0x0254f65c, &ColGroundHitSelect::loadParams_);

BOTW_EXPORT(0x0254f424, (&constructAiZero<ColGroundHitSelect, kAiCtor, 0x100dcef4u>));
BOTW_EXPORT(0x0254f814, &ColGroundHitSelect::isFinished);
BOTW_EXPORT(0x0254f878, &ColGroundHitSelect::isFailed);

} // namespace uking::ai
