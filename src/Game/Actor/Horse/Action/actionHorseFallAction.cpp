// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseFallAction.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool HorseFallAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdc8u, 0x10492cd8u, 0x102a7bf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a7be8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7bd8u>>(type);
}

void HorseFallAction::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x424, params);
    if (res_1 == 0) {
        detail::setFailed(this);
        return;
    }
    botw::abi::call<void>(0x032fe034u, (res_1 + 8u), detail::globalPtr(0x1054d658u), 0u);
    auto* gval_2 = detail::readGlobalPtr(0x104868d0u);
    if (gval_2 != nullptr) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xfc, 0xc,
                                         detail::globalPtr(0x104868ccu));
        if (res_3 != 0) {
            if (res_1 == 0) {
                return;
            }
            botw::abi::call<void>(0x0331e314u, (res_1 + 0x100u));
            detail::writeField<u32>(detail::globalPtr(res_1), 0x100, static_cast<u32>(0x200u));
            return;
        } else {
            if (0u == 0) {
                return;
            }
            botw::abi::call<void>(0x0331e314u, 0x100u);
            detail::writeGlobal<u32>(0x00000100u, static_cast<u32>(0x200u));
            return;
        }
    } else {
        detail::writeGlobal<u32>(0x104868d0u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868ccu, static_cast<u32>(0x102a7c08u));
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xfc, 0xc,
                                         detail::globalPtr(0x104868ccu));
        if (res_4 != 0) {
            if (res_1 == 0) {
                return;
            }
            botw::abi::call<void>(0x0331e314u, (res_1 + 0x100u));
            detail::writeField<u32>(detail::globalPtr(res_1), 0x100, static_cast<u32>(0x200u));
            return;
        } else {
            if (0u == 0) {
                return;
            }
            botw::abi::call<void>(0x0331e314u, 0x100u);
            detail::writeGlobal<u32>(0x00000100u, static_cast<u32>(0x200u));
            return;
        }
    }
}

void HorseFallAction::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x0344a570u, res_1);
    if (res_2 == 0) {
        return;
    }
    detail::setFinished(this);
}

void HorseFallAction::leave_() {
    constexpr u32 kStopSequence = 0x0370d910u;
    constexpr u32 kResetRagdoll = 0x0331e264u;
    constexpr s32 kGetHorse = 0x41c;
    constexpr s32 kRagdoll = 0x100;
    constexpr u32 kRagdollFlag_Falling = 0x200;
    auto* actor = actor::actorView(mActor);
    botw::abi::call<void>(kStopSequence, detail::ptrOf(actor->mASList), 0, 0, 1);
    auto* horse =
        detail::vcallAt<void*>(detail::ptrOf(mActor), actor::ActorView::kVtableOffset, kGetHorse);
    if (horse == nullptr)
        return;
    auto* ragdoll = detail::fieldPtr(horse, kRagdoll);
    botw::abi::call<void>(kResetRagdoll, ragdoll);
    detail::writeField<u32>(ragdoll, 0, detail::readField<u32>(ragdoll, 0) & ~kRagdollFlag_Falling);
}

BOTW_EXPORT(0x032c811c, &HorseFallAction::enter_);
BOTW_EXPORT(0x032c8204, &HorseFallAction::calc_);
BOTW_EXPORT(0x032c805c, &constructAction<HorseFallAction, 0x102a7c20u>);
BOTW_EXPORT(0x032c80c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032c83b4, &HorseFallAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032c8250, &HorseFallAction::leave_);

} // namespace uking::action
