// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionReuseActorDelete.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ReuseActorView {
    BOTW_PAD(0x00, 0x4b4);
    u8 mCreateParentLink[0x24];
    BOTW_PAD(0x4d8, 0x300);
    u8 mBulletAttackerLink[0x24];
    u8 mBulletHolderLink[0x24];
};
BOTW_CHECK_OFFSET(ReuseActorView, mCreateParentLink, 0x4b4);
BOTW_CHECK_OFFSET(ReuseActorView, mBulletAttackerLink, 0x7d8);
BOTW_CHECK_OFFSET(ReuseActorView, mBulletHolderLink, 0x7fc);

} // namespace

void ReuseActorDelete::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* actor = reinterpret_cast<ReuseActorView*>(detail::ptrOf(mActor));
    if (static_cast<u8>(*detail::ptrOf(mIsReuseActor_m)) == 0) {
        botw::abi::call<void>(0x0238a114u, this);
        return;
    }

    if (static_cast<u8>(*detail::ptrOf(mIsCheckCreateParent_s)) != 0 &&
        botw::abi::call<u32>(0x0378da88u, actor->mCreateParentLink) != 0) {
        botw::abi::call<void>(0x0238a14cu, this);
        return;
    }

    if (detail::readGlobal<u32>(0x104864c8u) == 0) {
        detail::writeGlobal<u32>(0x104864c8u, 1u);
        detail::writeGlobal<u32>(0x104864ccu, 0x100960f8u);
    }

    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x104864ccu)) != 0) {
        if (static_cast<u8>(*detail::ptrOf(mIsCheckBulletHolder_s)) != 0 &&
            botw::abi::call<u32>(0x0378da88u, actor->mBulletHolderLink) != 0) {
            botw::abi::call<void>(0x0238a14cu, this);
            return;
        }
        if (static_cast<u8>(*detail::ptrOf(mIsCheckBulletAttacker_s)) != 0 &&
            botw::abi::call<u32>(0x0378da88u, actor->mBulletAttackerLink) != 0) {
            botw::abi::call<void>(0x0238a14cu, this);
            return;
        }
    }

    botw::abi::call<void>(0x0238a114u, this);
}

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
BOTW_EXPORT(0x0238a1a4, &ReuseActorDelete::enter_);
BOTW_EXPORT(0x0238a2cc, &ReuseActorDelete::leave_);
BOTW_EXPORT(0x0238a2d0, &ReuseActorDelete::loadParams_);

BOTW_EXPORT(0x02389fe8, &constructAction<ReuseActorDelete, 0x10096160u>);
BOTW_EXPORT(0x0238a2c8, &ReuseActorDelete::calc_);

} // namespace uking::action
