// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAscendingCurrent.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct AscendingActorView {
    BOTW_PAD(0x00, 0x274);
    be<f32> mScaleX;
    be<f32> mScaleY;
    BOTW_PAD(0x27c, 0x11c);
    gptr<void> mModelSub;
};
BOTW_CHECK_OFFSET(AscendingActorView, mScaleX, 0x274);
BOTW_CHECK_OFFSET(AscendingActorView, mScaleY, 0x278);
BOTW_CHECK_OFFSET(AscendingActorView, mModelSub, 0x398);

} // namespace

void AscendingCurrent::loadParams_() { getStaticParam(&mWindSpeed_s, "WindSpeed"); }

bool AscendingCurrent::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486d68u, 0x10486d6cu, 0x1001d40cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001d3fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001d3ecu>>(type);
}

bool AscendingCurrent::hasUpdateForPreDeleteCb() { return true; }

void AscendingCurrent::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(0x04);
    detail::vcallAt<void>(this, 0x0c, 0x104);
    if (detail::ptrOf(mWindArea) == nullptr)
        return;

    auto* actor = reinterpret_cast<AscendingActorView*>(detail::ptrOf(mActor));
    if (detail::ptrOf(actor->mModelSub) != nullptr) {
        botw::abi::call<void>(0x038288fcu, detail::ptrOf(actor->mModelSub), 25u,
                              static_cast<f32>(actor->mScaleX), 0u);
        actor = reinterpret_cast<AscendingActorView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x038288fcu, detail::ptrOf(actor->mModelSub), 26u,
                              static_cast<f32>(actor->mScaleY), 0u);
        actor = reinterpret_cast<AscendingActorView*>(detail::ptrOf(mActor));
        botw::abi::call<void>(0x038288fcu, detail::ptrOf(actor->mModelSub), 27u,
                              static_cast<f32>(*detail::ptrOf(mWindSpeed_s)) * 30.0f, 0u);
    }

    const u64 handle =
        botw::abi::call<u64>(0x031abb78u, detail::ptrOf(mActor), detail::globalPtr(0x1001d4acu));
    mEffectHandleHi = static_cast<u32>(handle >> 32);
    mEffectHandleLo = static_cast<u32>(handle);

    botw::abi::call<void>(0x020ea974u, this);
    botw::abi::call<void>(0x020ead68u, this);
}

void AscendingCurrent::calc_() {
    botw::abi::call<void>(0x020ea974u, this);
    botw::abi::call<void>(0x020eafccu, this);
}

BOTW_EXPORT(0x020eaee4, &AscendingCurrent::enter_);
BOTW_EXPORT(0x020eb100, &AscendingCurrent::calc_);
BOTW_EXPORT(0x020eb244, &AscendingCurrent::loadParams_);
BOTW_EXPORT(0x020eb3e0, &AscendingCurrent::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020eb798, &AscendingCurrent::hasUpdateForPreDeleteCb);

} // namespace uking::action
