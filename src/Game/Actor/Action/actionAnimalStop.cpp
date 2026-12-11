// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalStop.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct AnimalStopActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel{};
};
BOTW_CHECK_OFFSET(AnimalStopActorView, mModel, 0x394);

struct AnimalStopCompView {
    BOTW_PAD(0x00, 0x3e);
    be<u16> mFlags{};
};
BOTW_CHECK_OFFSET(AnimalStopCompView, mFlags, 0x3e);

} // namespace

void AnimalStop::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032d3660u, this, params);
    auto* actor = reinterpret_cast<AnimalStopActorView*>(detail::ptrOf(mActor));
    void* model = detail::ptrOf(actor->mModel);
    auto* comp = detail::vcallAt<AnimalStopCompView*>(actor, 0xe8, 0x424);
    if (model == nullptr || comp == nullptr) {
        detail::setFailed(this);
        return;
    }
    const u16 flags = static_cast<u16>(comp->mFlags);
    if ((flags & 2u) == 0)
        comp->mFlags = static_cast<u16>(flags | 2u);
}

void AnimalStop::loadParams_() {
    botw::abi::call<void>(0x032d44e0u, this); // uking::action::HorseWaitAction::loadParams_
    getStaticParam(&mIsFixAxisY_s, "IsFixAxisY");
}

bool AnimalStop::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874e0u, 0x104874e4u, 0x10018458u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x10018448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018428u>>(type);
}

bool AnimalStop::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d3658u, this, heap);
}

BOTW_EXPORT(0x020c8c44, &AnimalStop::init_);
BOTW_EXPORT(0x020c8c48, &AnimalStop::enter_);
BOTW_EXPORT(0x020c8f7c, &AnimalStop::loadParams_);

BOTW_EXPORT(0x020c8bf0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d3604u>);
BOTW_EXPORT(0x020c90a4, &AnimalStop::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c8b84, &constructActionWithPad<AnimalStop, 0x1001848cu, 0x032d3558u, 0x24u>);

} // namespace uking::action
