// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiWolfLinkFollowPlayerRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initVec3Words(void* base, s32 offset, u32 x, u32 y, u32 z) {
    detail::writeField<u32>(base, offset, x);
    detail::writeField<u32>(base, offset + 4, y);
    detail::writeField<u32>(base, offset + 8, z);
}

} // namespace

WolfLinkFollowPlayerRoot* WolfLinkFollowPlayerRoot::construct(WolfLinkFollowPlayerRoot* self,
                                                              const InitArg* arg) {
    if (!self) {
        self = static_cast<WolfLinkFollowPlayerRoot*>(detail::allocObject(0x108u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026b3658u, self, arg); // uking::ai::HorseFollow::HorseFollow
    detail::writeGuestPtr(self, 0x0c, 0x101757b8u);

    for (s32 off = 0x7c; off < 0x90; off += 4)
        detail::writeField<u32>(self, off, 0u);

    const u32 v0 = detail::readGlobal<u32>(0x101756d8u);
    const u32 v1 = detail::readGlobal<u32>(0x101756dcu);
    const u32 v2 = detail::readGlobal<u32>(0x101756e0u);
    initVec3Words(self, 0x90, v0, v0, v0);
    initVec3Words(self, 0x9c, v0, v0, v1);
    initVec3Words(self, 0xa8, v0, v0, v2);
    initVec3Words(self, 0xb4, v0, v0, v0);
    initVec3Words(self, 0xc0, v0, v0, v0);

    detail::writeField<u32>(self, 0xfc, 0u);
    detail::writeField<u32>(self, 0x100, v0);
    detail::writeField<u8>(self, 0x104, 0u);
    return self;
}

void WolfLinkFollowPlayerRoot::loadParams_() {
    botw::abi::call<void>(0x026b40f0u, this); // uking::ai::HorseFollow::loadParams_
    getStaticParam(&mLateralDistance_s, "LateralDistance");
    getStaticParam(&mAnteriorDistanceStop_s, "AnteriorDistanceStop");
    getStaticParam(&mAnteriorDistanceRun_s, "AnteriorDistanceRun");
    getStaticParam(&mAnteriorDistanceSprint_s, "AnteriorDistanceSprint");
}

bool WolfLinkFollowPlayerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e344u, 0x1048e340u, 0x10175678u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b2b4u, 0x1048b2b8u, 0x10175668u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10175658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10175648u>>(type);
}

BOTW_EXPORT(0x02990cdc, &WolfLinkFollowPlayerRoot::construct);
BOTW_EXPORT(0x02991a38, &WolfLinkFollowPlayerRoot::loadParams_);

BOTW_EXPORT(0x02990eb8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026b3778u>);
BOTW_EXPORT(0x02992988, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029929e8, &WolfLinkFollowPlayerRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
