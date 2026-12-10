// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerDiveMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerDiveMove::loadParams_() {
    getStaticParam(&mAnmDrivenDist_s, "AnmDrivenDist");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool PlayerDiveMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fee0u, 0x10490f84u, 0x101cd854u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cd844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cd834u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cd824u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cd814u>>(type);
}

bool PlayerDiveMove::isChangeable() const { return false; }

void PlayerDiveMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 0x400u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_2 | 0x2000u)));
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e4);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e4, static_cast<u32>((val_3 | 0x2000000u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101cd868u), 1u,
                          -1.0f);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_4 == 0) {
        detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
        return;
    }
    u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0xe8);
    detail::writeField<u32>(detail::globalPtr(res_4), 0xe8,
                            static_cast<u32>(((val_5 | 8u) | 0x20000u)));
    detail::writeField<u32>(this, 0x20, static_cast<u32>(0u));
}

void PlayerDiveMove::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0xe8);
    detail::writeField<u32>(detail::globalPtr(res_1), 0xe8,
                            static_cast<u32>(((val_2 & 0xfffffff7u) & 0xfffdffffu)));
}

BOTW_EXPORT(0x02c85d44, &PlayerDiveMove::enter_);
BOTW_EXPORT(0x02c86408, &PlayerDiveMove::leave_);
BOTW_EXPORT(0x02c86444, &PlayerDiveMove::loadParams_);

BOTW_EXPORT(0x02c86aa0, &PlayerDiveMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c86be0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c86c34, &PlayerDiveMove::isChangeable);

} // namespace uking::action
