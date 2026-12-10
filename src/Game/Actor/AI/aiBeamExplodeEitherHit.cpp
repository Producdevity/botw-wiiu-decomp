#include "Game/Actor/AI/aiBeamExplodeEitherHit.h"

namespace uking::ai {

bool BeamExplodeEitherHit::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0250c7d4u, this, heap);
}

void BeamExplodeEitherHit::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0250c7d8u, this, params);
    *mIsHit_a = false;
}

void BeamExplodeEitherHit::leave_() { botw::abi::call<void>(0x0250c8b4u, this); }

BOTW_EXPORT(0x0250cb68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0250c780u>);
BOTW_EXPORT(0x0250cbbc, &BeamExplodeEitherHit::init_);
BOTW_EXPORT(0x0250cbc0, &BeamExplodeEitherHit::enter_);
BOTW_EXPORT(0x0250cbfc, &BeamExplodeEitherHit::leave_);
BOTW_EXPORT(0x0250ce98, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0250ced4, &aiPostLeave);

BOTW_EXPORT(0x0250cafc, (&constructAiZero<BeamExplodeEitherHit, 0x0250c71cu, 0x100d33e0u, 0x4u>));

} // namespace uking::ai
