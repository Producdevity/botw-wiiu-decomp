// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReuseActorDelete.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ReuseActorDelete::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a348u, 0x1048a34cu, 0x100960c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100960b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100960a8u>>(type);
}

bool ReuseActorDelete::init_(sead::Heap* heap) { return true; }

void ReuseActorDelete::leave_() {}

void ReuseActorDelete::loadParams_() {
    getStaticParam(&mIsCheckCreateParent_s, "IsCheckCreateParent");
    getStaticParam(&mIsCheckBulletAttacker_s, "IsCheckBulletAttacker");
    getStaticParam(&mIsCheckBulletHolder_s, "IsCheckBulletHolder");
    getMapUnitParam(&mIsReuseActor_m, "IsReuseActor");
}

void ReuseActorDelete::calc_() {}

BOTW_EXPORT(0x0238a478, &ReuseActorDelete::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0238a078, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238a0cc, &ReuseActorDelete::init_);
BOTW_EXPORT(0x0238a2cc, &ReuseActorDelete::leave_);
BOTW_EXPORT(0x0238a2d0, &ReuseActorDelete::loadParams_);

BOTW_EXPORT(0x02389fe8, &constructAction<ReuseActorDelete, 0x10096160u>);
BOTW_EXPORT(0x0238a2c8, &ReuseActorDelete::calc_);

} // namespace uking::action
