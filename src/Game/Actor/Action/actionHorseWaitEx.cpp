// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseWaitEx.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseWaitCompView {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[4]{};
};
BOTW_CHECK_OFFSET(HorseWaitCompView, mSub08, 0x08);

} // namespace

void HorseWaitEx::leave_() {
    botw::abi::call<void>(0x032d44a4u, this);
    auto* comp = detail::vcallAt<HorseWaitCompView*>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (comp == nullptr)
        return;
    botw::abi::call<void>(0x0330008cu, comp->mSub08);
    auto* name = detail::globalPtr<sead::SafeString>(0x1054d678u);
    detail::vcallAt<void>(name, 0x04, 0x1c);
    botw::abi::call<void>(0x0229fa70u, comp, name->cstr(), 0u);
}

bool HorseWaitEx::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895c0u, 0x104895c4u, 0x1006fea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x1006fe90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fe80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fe70u>>(type);
}

bool HorseWaitEx::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d3658u, this, heap);
}

void HorseWaitEx::loadParams_() {
    botw::abi::call<void>(0x032d44e0u, this); // uking::action::HorseWaitAction::loadParams_
    getStaticParam(&mKeepFrame_s, "KeepFrame");
}

void HorseWaitEx::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x032d3660u, this);
    detail::writeField<f32>(this, 0x38, 0.0f);
    detail::writeField<u32>(this, 0x3c, static_cast<u32>(0u));
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x204);
    detail::writeField<f32>(this, 0x40, fval_1);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x214);
    detail::writeField<f32>(this, 0x44, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x224);
    detail::writeField<f32>(this, 0x48, fval_3);
}

BOTW_EXPORT(0x0229f074, &HorseWaitEx::enter_);
BOTW_EXPORT(0x0229f8bc, &HorseWaitEx::leave_);
BOTW_EXPORT(0x0229fafc, &HorseWaitEx::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0229f01c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d3604u>);
BOTW_EXPORT(0x0229f070, &HorseWaitEx::init_);
BOTW_EXPORT(0x0229f948, &HorseWaitEx::loadParams_);

} // namespace uking::action
