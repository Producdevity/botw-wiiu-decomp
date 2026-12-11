// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalFreeze.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct AnimalFreezeCompView {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[4]{};
};
BOTW_CHECK_OFFSET(AnimalFreezeCompView, mSub08, 0x08);

} // namespace

void AnimalFreeze::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02283b4cu, this, params);
    if (static_cast<u8>(*mASName_s.cstr()) == detail::readGlobal<u8>(0x10263a00u))
        return;
    if (detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424) != nullptr) {
        auto* comp = detail::vcallAt<AnimalFreezeCompView*>(detail::ptrOf(mActor), 0xe8, 0x424);
        botw::abi::call<void>(0x032ff5a8u, comp->mSub08, &mASName_s);
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x04, 0x1c);
    botw::abi::call<void>(0x037946f0u, this, mASName_s.cstr(), 1u, 0u, 0u,
                          detail::readGlobal<f32>(0x100176d8u));
}

void AnimalFreeze::calc_() {
    botw::abi::call<void>(0x02283d1cu, this);
    if (!(static_cast<f32>(mTimer34) < static_cast<f32>(*detail::ptrOf(mThreshold18)))) {
        botw::abi::call<void>(0x029508d8u, detail::ptrOf(mActor));
    }
    if (auto* enemy =
            dynamicCastActor<void, 0x10486330u, 0x10486334u, 0x100176c8u>(detail::ptrOf(mActor))) {
        if (detail::vcallAt<u32>(enemy, 0xe8, 0x4bc, 3u) == 0) {
            detail::setFinished(this);
        }
    }
}

bool AnimalFreeze::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487490u, 0x10487494u, 0x10017698u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487488u, 0x1048748cu, 0x10017688u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10017678u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10017668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10017658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10017648u>>(type);
}

bool AnimalFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02283b44u, this, heap);
}
void AnimalFreeze::loadParams_() { botw::abi::tail_call<void>(0x022840fcu, this); }

BOTW_EXPORT(0x020c4138, &AnimalFreeze::init_);
BOTW_EXPORT(0x020c413c, &AnimalFreeze::enter_);
BOTW_EXPORT(0x020c4204, &AnimalFreeze::calc_);
BOTW_EXPORT(0x020c4308, &AnimalFreeze::loadParams_);
BOTW_EXPORT(0x020c40e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02283af0u>);
BOTW_EXPORT(0x020c45d4, &AnimalFreeze::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020c4080, &constructActionWithPad<AnimalFreeze, 0x100176f0u, 0x02283a0cu, 0x2cu>);

} // namespace uking::action
