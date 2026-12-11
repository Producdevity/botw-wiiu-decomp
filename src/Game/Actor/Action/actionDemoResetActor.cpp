// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoResetActor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct ResetActorView {
    BOTW_PAD(0x00, 0x04);
    sead::SafeString mName;
};
BOTW_CHECK_OFFSET(ResetActorView, mName, 0x04);

} // namespace

bool DemoResetActor::oneShot_() {
    void* mgr = detail::readGlobalPtr(0x1047c244u);
    const u32 iter = botw::abi::call<u32>(0x0378f1dcu, mgr);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);

    ResetActorView* actor = nullptr;
    for (;;) {
        botw::GuestLocal<be<u32>> flag;
        *flag = 0u;
        actor = botw::abi::call<ResetActorView*>(0x0378f55cu, mgr, iter, actor, flag.ptr());
        if (actor == nullptr)
            break;

        if (detail::readGlobal<u32>(0x10485cd8u) == 0) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x102812acu);
        }
        if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0)
            continue;

        detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
        detail::vcallAt<void>(&actor->mName, 0x04, 0x1c);
        const char* lhs = actor->mName.cstr();
        detail::vcallAt<void>(&mActorName_d, 0x04, 0x1c);
        const char* rhs = mActorName_d.cstr();

        bool equal = (lhs == rhs);
        if (!equal) {
            for (u32 i = 0; i < 0x80001u; ++i) {
                const u8 a = static_cast<u8>(lhs[i]);
                const u8 b = static_cast<u8>(rhs[i]);
                if (a != b)
                    break;
                if (a == nul) {
                    equal = true;
                    break;
                }
            }
        }
        if (equal)
            botw::abi::call<void>(0x0379f010u, actor, 2u, 10u);
    }

    botw::abi::call<void>(0x0378f778u, mgr);
    return true;
}

void DemoResetActor::loadParams_() { getDynamicParam(&mActorName_d, "ActorName"); }

bool DemoResetActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fcfcu, 0x104925d0u, 0x1028129cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1028128cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1028127cu>>(type);
}

BOTW_EXPORT(0x03112738, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0311278c, &DemoResetActor::oneShot_);
BOTW_EXPORT(0x031128f8, &DemoResetActor::loadParams_);
BOTW_EXPORT(0x03112cfc, &DemoResetActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
