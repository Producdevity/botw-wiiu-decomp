// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseWaitAndLookAtNPC.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct LookAtPosBuf {
    u8 data[16]{};
};
BOTW_CHECK_SIZE(LookAtPosBuf, 0x10);

} // namespace

bool HorseWaitAndLookAtNPC::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895b8u, 0x104895bcu, 0x1006fd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x1006fd28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fd18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fd08u>>(type);
}

bool HorseWaitAndLookAtNPC::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032d3658u, this, heap);
}
void HorseWaitAndLookAtNPC::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x032d3660u, this, params);
    if (auto* flags = detail::vcallAt<be<u32>*>(detail::ptrOf(mActor), 0xe8, 0x41c))
        *flags = static_cast<u32>(*flags) | 0x00200000u;
}
void HorseWaitAndLookAtNPC::calc_() {
    botw::abi::call<void>(0x032d39d8u, this);

    void* target_actor = detail::ptrOf(mActor);
    if (detail::readGlobal<u32>(0x1048688cu) == 0u) {
        detail::writeGlobal<u32>(0x1048688cu, 1u);
        detail::writeGlobal<u32>(0x104868f0u, 0x1006fd58u);
    }
    if (target_actor != nullptr &&
        detail::vcallAt<u32>(target_actor, 0xe8, 0x0c, detail::globalPtr(0x104868f0u)) == 0u) {
        target_actor = nullptr;
    }

    void* v41c = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x41c);
    void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (target_actor == nullptr || botw::abi::call<u32>(0x032e67e4u, target_actor) == 0u ||
        v41c == nullptr) {
        return;
    }

    botw::GuestLocal<LookAtPosBuf> pos_out{};
    if (botw::abi::call<u32>(0x0331e3fcu, detail::fieldPtr(v41c, 0x100), pos_out.ptr()) == 0u)
        return;

    auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_ctrl, 0u, 0u);
    detail::vcallAt<void>(cur_as, 0x04, 0x1c);
    detail::vcallAt<void>(cur_as, 0x04, 0x1c);
    const auto* empty_ss = detail::globalPtr<const sead::SafeString>(0x1054d5e8u);
    detail::vcallAt<void>(empty_ss, 0x04, 0x1c);

    const char* s1 = detail::ptrOf(cur_as->mStringTop);
    const char* s2 = detail::ptrOf(empty_ss->mStringTop);
    bool equal = (s1 == s2);
    if (!equal) {
        const u8 empty_ch = detail::readGlobal<u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            if (static_cast<u8>(s1[i]) != static_cast<u8>(s2[i]))
                return;
            if (static_cast<u8>(s1[i]) == empty_ch) {
                equal = true;
                break;
            }
        }
        if (!equal)
            return;
    }

    if (botw::abi::call<u32>(0x0330ca28u, as_ctrl) == 0u) {
        const u32 arg = botw::abi::call<u32>(0x032e5f14u, target_actor);
        botw::abi::call<void>(0x03713120u, as_ctrl, 0x42u, 3u, arg, 0u);
        botw::abi::call<void>(0x03713120u, as_ctrl, 0x42u, 0x0cu, 0u, 0u);
        botw::abi::call<void>(0x032e1774u, v41c, pos_out.ptr(), 0u, 0u);
    }
}
void HorseWaitAndLookAtNPC::leave_() {
    botw::abi::call<void>(0x032d44a4u, this);
    if (auto* flags = detail::vcallAt<be<u32>*>(detail::ptrOf(mActor), 0xe8, 0x41c))
        *flags = static_cast<u32>(*flags) & ~0x00200000u;
}
void HorseWaitAndLookAtNPC::loadParams_() { botw::abi::tail_call<void>(0x032d44e0u, this); }

BOTW_EXPORT(0x0229eb08, &HorseWaitAndLookAtNPC::init_);
BOTW_EXPORT(0x0229eb0c, &HorseWaitAndLookAtNPC::enter_);
BOTW_EXPORT(0x0229eb68, &HorseWaitAndLookAtNPC::calc_);
BOTW_EXPORT(0x0229ed54, &HorseWaitAndLookAtNPC::leave_);
BOTW_EXPORT(0x0229edb0, &HorseWaitAndLookAtNPC::loadParams_);
BOTW_EXPORT(0x0229eab4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032d3604u>);
BOTW_EXPORT(0x0229ee88, &HorseWaitAndLookAtNPC::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0229ea50,
            &constructActionWithPad<HorseWaitAndLookAtNPC, 0x1006fd70u, 0x032d3558u, 0x24u>);

} // namespace uking::action
