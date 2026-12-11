// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSweepCollision.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::act {

namespace detail = uking::action::detail;

namespace {
constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kActionCtor = 0x0379468cu;
#if BOTW_GUEST_LAYOUT
constexpr u32 kSweepCollisionVtable = 0x100ac7ecu;
#endif
constexpr u32 kRigidBodySetFlag = 0x03487360u;
constexpr u32 kRigidBodySetSweepRadius = 0x03491400u;

struct ActorPhysicsView {
    BOTW_PAD(0x000, 0x53c);
    gptr<void> mRigidBody;
};
BOTW_CHECK_OFFSET(ActorPhysicsView, mRigidBody, 0x53c);
} // namespace

SweepCollision* SweepCollision::construct(SweepCollision* self, const InitArg& arg) {
    if (!self) {
        self = botw::abi::call<SweepCollision*>(kOperatorNew, 0x10u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kActionCtor, self, &arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(kSweepCollisionVtable);
#endif
    return self;
}

void SweepCollision::destroy(ksys::act::ai::ActionBase* self, u32 flags) {
    ksys::act::ai::ActionBase::destroyActionDefault(self, flags);
}

void SweepCollision::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::readGlobal<u32>(0x10486e3cu) == 0u) {
        detail::writeGlobal<u32>(0x10486e3cu, 1u);
        detail::writeGlobal<u32>(0x10487328u, 0x100ac7b0u);
    }

    auto* actor = reinterpret_cast<ActorPhysicsView*>(detail::ptrOf(mActor));
    if (!actor)
        return;

    if (detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10487328u)) == 0u)
        return;

    void* rigid_body = detail::ptrOf(actor->mRigidBody);
    if (!rigid_body)
        return;

    botw::GuestLocal<be<u32>> flag_arg;
    *flag_arg = 19u;
    botw::abi::call<void>(kRigidBodySetFlag, rigid_body, &*flag_arg);

    if (detail::readGlobal<u32>(0x10486ce0u) == 0u) {
        detail::writeGlobal<u32>(0x10486ce0u, 1u);
        detail::writeGlobal<u32>(0x10486cdcu, 0x100ac7d0u);
    }

    if (detail::vcallAt<u32>(rigid_body, 0x0c, 0x14, detail::globalPtr(0x10486cdcu)) == 0u)
        return;

    botw::abi::call<void>(kRigidBodySetSweepRadius, rigid_body, 0.1f);
}

bool SweepCollision::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa7cu, 0x1048aa80u, 0x100ac790u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ac780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ac770u>>(type);
}

BOTW_EXPORT(0x0240d774, &SweepCollision::construct);
BOTW_EXPORT(0x0240d7d8, &SweepCollision::destroy);
BOTW_EXPORT(0x0240d834, &SweepCollision::enter_);
BOTW_EXPORT(0x0240da20, &SweepCollision::checkDerivedRuntimeTypeInfo);

} // namespace uking::act
