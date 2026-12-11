// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDeleteInGround.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct DeleteInGroundSub1View {
    BOTW_PAD(0x00, 0x18);
    be<u8> mActive{};
};
BOTW_CHECK_OFFSET(DeleteInGroundSub1View, mActive, 0x18);

struct DeleteInGroundSub2View {
    BOTW_PAD(0x00, 0x54);
    be<u8> mActive{};
};
BOTW_CHECK_OFFSET(DeleteInGroundSub2View, mActive, 0x54);

struct DeleteInGroundActorView {
    BOTW_PAD(0x00, 0x388);
    gptr<DeleteInGroundSub2View> mSub2{};
};
BOTW_CHECK_OFFSET(DeleteInGroundActorView, mSub2, 0x388);

} // namespace

void DeleteInGround::leave_() {
    auto* sub1 = detail::vcallAt<DeleteInGroundSub1View*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (sub1 != nullptr)
        sub1->mActive = 0;
    auto* actor = reinterpret_cast<DeleteInGroundActorView*>(detail::ptrOf(mActor));
    if (auto* sub2 = detail::ptrOf(actor->mSub2); sub2 != nullptr)
        sub2->mActive = 0;
    botw::abi::call<void>(0x02c1a75cu, detail::ptrOf(mActor));
    botw::abi::call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
}

void DeleteInGround::loadParams_() { getStaticParam(&mASName_s, "ASName"); }

bool DeleteInGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487dd8u, 0x10487ddcu, 0x1002f300u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002f2f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002f2e0u>>(type);
}

BOTW_EXPORT(0x02151f3c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02152258, &DeleteInGround::leave_);
BOTW_EXPORT(0x021522cc, &DeleteInGround::loadParams_);
BOTW_EXPORT(0x02152400, &DeleteInGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
