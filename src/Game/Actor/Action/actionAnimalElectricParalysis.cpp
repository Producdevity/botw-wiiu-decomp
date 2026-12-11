// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalElectricParalysis.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct AnimalParalysisCompView {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[4]{};
};
BOTW_CHECK_OFFSET(AnimalParalysisCompView, mSub08, 0x08);

} // namespace

void AnimalElectricParalysis::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x022807ecu, this, params);
    if (static_cast<u8>(*mASName_s.cstr()) == detail::readGlobal<u8>(0x10263a00u))
        return;
    if (detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424) != nullptr) {
        auto* comp = detail::vcallAt<AnimalParalysisCompView*>(detail::ptrOf(mActor), 0xe8, 0x424);
        botw::abi::call<void>(0x032ff5a8u, comp->mSub08, &mASName_s);
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 1u, 0u, 0u,
                          detail::readGlobal<f32>(0x100173c0u));
}

void AnimalElectricParalysis::calc_() {
    botw::abi::call<void>(0x0228099cu, this);
    if (!(static_cast<f32>(mTimer34) < static_cast<f32>(*detail::ptrOf(mThreshold18)))) {
        botw::abi::call<void>(0x029508d8u, detail::ptrOf(mActor));
    }
    if (auto* enemy =
            dynamicCastActor<void, 0x10486330u, 0x10486334u, 0x100173b0u>(detail::ptrOf(mActor))) {
        if (detail::vcallAt<u32>(enemy, 0xe8, 0x4bc, 4u) == 0) {
            detail::setFinished(this);
        }
    }
}

bool AnimalElectricParalysis::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487470u, 0x10487474u, 0x10017380u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487468u, 0x1048746cu, 0x10017370u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10017360u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10017350u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017340u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017330u>>(type);
}

bool AnimalElectricParalysis::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022807e4u, this, heap);
}
void AnimalElectricParalysis::loadParams_() { botw::abi::tail_call<void>(0x02280d48u, this); }

BOTW_EXPORT(0x020c3688, &AnimalElectricParalysis::init_);
BOTW_EXPORT(0x020c368c, &AnimalElectricParalysis::enter_);
BOTW_EXPORT(0x020c3754, &AnimalElectricParalysis::calc_);
BOTW_EXPORT(0x020c3858, &AnimalElectricParalysis::loadParams_);
BOTW_EXPORT(0x020c3634, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02280790u>);
BOTW_EXPORT(0x020c3b24, &AnimalElectricParalysis::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c35d0,
            &constructActionWithPad<AnimalElectricParalysis, 0x100173d8u, 0x022806acu, 0x2cu>);

} // namespace uking::action
