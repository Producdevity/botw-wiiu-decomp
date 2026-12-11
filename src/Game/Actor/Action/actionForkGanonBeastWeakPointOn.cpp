// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkGanonBeastWeakPointOn.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct GanonWeakPointObjView {
    BOTW_PAD(0x00, 0x04);
    be<u32> mState{};
};
BOTW_CHECK_OFFSET(GanonWeakPointObjView, mState, 0x04);

GanonWeakPointObjView* dynamicCastWeakPointObj(void* obj) {
    if (detail::readGlobal<u32>(0x10488b20u) == 0) {
        detail::writeGlobal<u32>(0x10488b24u, 0x10053ec0u);
        detail::writeGlobal<u32>(0x10488b20u, 1u);
    }
    if (!obj)
        return nullptr;
    if (detail::vcallAt<u32>(obj, 0x00, 0x0c, detail::globalPtr<void>(0x10488b24u)) == 0)
        return nullptr;
    return reinterpret_cast<GanonWeakPointObjView*>(obj);
}

} // namespace

bool ForkGanonBeastWeakPointOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488b50u, 0x10488b54u, 0x10053ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488b30u, 0x10488b34u, 0x10053ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10053eb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10053ea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10053e90u>>(type);
}

bool ForkGanonBeastWeakPointOn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022092c0u, this, heap);
}

void ForkGanonBeastWeakPointOn::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* obj_a = dynamicCastWeakPointObj(detail::ptrOf(*detail::ptrOf(mWeakPointObjA)));
        obj_a && static_cast<u32>(obj_a->mState) == 0) {
        if (auto* obj_b = dynamicCastWeakPointObj(detail::ptrOf(*detail::ptrOf(mWeakPointObjB)))) {
            botw::abi::call<void>(0x02b2b48cu, &obj_a->mState, detail::ptrOf(mActor),
                                  &obj_b->mState);
        }
    }
    botw::abi::call<void>(0x022092c4u, this, params);
    *detail::ptrOf(mIsWeakPointOn) = 1;
}

void ForkGanonBeastWeakPointOn::calc_() { botw::abi::tail_call<void>(0x022093e4u, this); }
void ForkGanonBeastWeakPointOn::leave_() { botw::abi::tail_call<void>(0x022094c4u, this); }
void ForkGanonBeastWeakPointOn::loadParams_() { botw::abi::tail_call<void>(0x022094c8u, this); }

BOTW_EXPORT(0x0220c27c, &ForkGanonBeastWeakPointOn::init_);
BOTW_EXPORT(0x0220c280, &ForkGanonBeastWeakPointOn::enter_);
BOTW_EXPORT(0x0220c390, &ForkGanonBeastWeakPointOn::calc_);
BOTW_EXPORT(0x0220c394, &ForkGanonBeastWeakPointOn::leave_);
BOTW_EXPORT(0x0220c398, &ForkGanonBeastWeakPointOn::loadParams_);
BOTW_EXPORT(0x0220c228, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0220926cu>);
BOTW_EXPORT(0x0220c484, &ForkGanonBeastWeakPointOn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0220c1c4,
            &constructActionWithPad<ForkGanonBeastWeakPointOn, 0x10053f08u, 0x022091d8u, 0x1cu>);

} // namespace uking::action
