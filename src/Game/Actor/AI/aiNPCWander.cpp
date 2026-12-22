// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCWander.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

NPCWander* NPCWander::construct(NPCWander* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<NPCWander*>(action::detail::allocObject(0xb4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027c4a70u, self, arg);
    action::detail::setVtable(self, 0xc, 0x10133784u);

    auto init_str = [&](s32 off) {
        action::detail::writeGuestPtr(self, off, 0x10263a00u);
        action::detail::writeGuestPtr(self, off + 4, 0x10263910u);
    };
    action::detail::writeField<u32>(self, 0x4c, 0u);
    action::detail::writeField<u32>(self, 0x50, 0u);
    action::detail::writeField<u32>(self, 0x54, 0u);
    init_str(0x58);
    init_str(0x60);
    init_str(0x68);
    init_str(0x70);
    action::detail::writeField<u32>(self, 0x78, 0u);
    action::detail::writeField<u32>(self, 0x7c, 0u);
    action::detail::writeField<u8>(self, 0x80, 0u);
    action::detail::writeField<u8>(self, 0x81, 0u);
    action::detail::writeField<u8>(self, 0x82, 0u);
    action::detail::writeField<u8>(self, 0x83, 0u);
    action::detail::writeField<u32>(self, 0x84, 0u);
    init_str(0x88);
    init_str(0x90);
    action::detail::writeField<u32>(self, 0x98, action::detail::readGlobal<u32>(0x10133368u));
    return self;
}

bool NPCWander::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf04u, 0x1048cf00u, 0x10133358u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ceb4u, 0x1048ceb0u, 0x10133318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133308u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101332f8u>>(type);
}

void NPCWander::leave_() { botw::abi::tail_call<void>(0x027c4c70u, this); }

void NPCWander::loadParams_() {
    botw::abi::call<void>(0x027c4c94u, this); // base::loadParams_
    getStaticParam(&mRainWaitTime_s, "RainWaitTime");
    getStaticParam(&mGoalDistance_s, "GoalDistance");
    getStaticParam(&mRailUpdateDistRate_s, "RailUpdateDistRate");
    getStaticParam(&mRainDestination_s, "RainDestination");
    getStaticParam(&mNormalASKeyName_s, "NormalASKeyName");
    getStaticParam(&mRainASKeyName_s, "RainASKeyName");
    getStaticParam(&mRailUniqueName_s, "RailUniqueName");
    getDynamicParam(&mIsPathRest_d, "IsPathRest");
}

BOTW_EXPORT(0x027d16a8, &NPCWander::construct);
BOTW_EXPORT(0x027d6464, &NPCWander::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x027d1844, &ksys::act::ai::ActionBase::destroyBaseDefault<0x027c4bd0u>);
BOTW_EXPORT(0x027d5c3c, &NPCWander::leave_);
BOTW_EXPORT(0x027d5c40, &NPCWander::loadParams_);

} // namespace uking::ai
