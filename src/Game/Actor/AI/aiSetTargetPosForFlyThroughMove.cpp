// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSetTargetPosForFlyThroughMove.h"

#include <array>
#include <cstring>

#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

void SetTargetPosForFlyThroughMove::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    if (child->callVirtual<u32>(0x2cu) == 0u && child->callVirtual<u32>(0x24u) == 0u) {
        if (child->callVirtual<u32>(0x34u) != 0u) {
            botw::GuestLocal<sead::SafeString> pass_key(
                sead::SafeString::fromGuestAddr(0x10152098u));
            if (botw::abi::call<u32>(0x037b82e8u, this, pass_key.ptr()) != 0u) {
                void* actor = detail::ptrOf(mActor);
                botw::GuestLocal<std::array<be<u32>, 3>> actor_pos;
                std::memcpy(&(*actor_pos)[0], detail::fieldPtr(actor, 0x204), 4);
                std::memcpy(&(*actor_pos)[1], detail::fieldPtr(actor, 0x214), 4);
                std::memcpy(&(*actor_pos)[2], detail::fieldPtr(actor, 0x224), 4);
                const f32 dist =
                    botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), detail::ptrOf(mTargetPos_d));
                const f32 fix_dist =
                    detail::readField<f32>(detail::ptrOf(mTargetPosFixDist_s), 0x0);
                if (!(dist > fix_dist)) {
                    botw::abi::call<void>(0x0289b650u, this, &mThroughPos);
                    botw::abi::call<void>(0x0289b8a4u, this);
                }
            }
        }
    } else {
        botw::GuestLocal<sead::SafeString> pass_key(sead::SafeString::fromGuestAddr(0x10152098u));
        if (botw::abi::call<u32>(0x037b82e8u, this, pass_key.ptr()) != 0u) {
            if (child->callVirtual<u32>(0x2cu) != 0u) {
                botw::abi::call<void>(0x0289b650u, this, &mThroughPos);
                botw::abi::call<void>(0x0289b8a4u, this);
            } else {
                setFailed();
            }
        } else {
            if (child->callVirtual<u32>(0x2cu) != 0u)
                setFinished();
            else
                setFailed();
        }
    }

    botw::GuestLocal<sead::SafeString> through_key(sead::SafeString::fromGuestAddr(0x101520acu));
    const bool use_through = botw::abi::call<u32>(0x037b82e8u, this, through_key.ptr()) != 0u;
    ksys::act::ai::ActionBase* target_child = vcallGetCurrentChild();
    void* pos_ptr = use_through ? static_cast<void*>(&mThroughPos)
                                : static_cast<void*>(detail::ptrOf(mTargetPos_d));

    botw::GuestLocal<sead::SafeString> param_key(sead::SafeString::fromGuestAddr(0x101520a0u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter_pmf;
    setter_pmf->delta = 0;
    setter_pmf->index = -1;
    setter_pmf->fn_or_vptr_off = 0x0289bf7cu;
    target_child->setDynamicParamImpl<0x0289c2b4u>(pos_ptr, param_key.ptr(), setter_pmf.ptr());
}

void SetTargetPosForFlyThroughMove::loadParams_() {
    getStaticParam(&mTargetPosFixDist_s, "TargetPosFixDist");
    getStaticParam(&mThroughDist_s, "ThroughDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool SetTargetPosForFlyThroughMove::init_(sead::Heap* heap) { return true; }

void SetTargetPosForFlyThroughMove::leave_() {}

bool SetTargetPosForFlyThroughMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da14u, 0x1048da10u, 0x1015204cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015203cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015202cu>>(type);
}

bool SetTargetPosForFlyThroughMove::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool SetTargetPosForFlyThroughMove::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0289b94c, &SetTargetPosForFlyThroughMove::calc_);
BOTW_EXPORT(0x0289bd40, &SetTargetPosForFlyThroughMove::loadParams_);

BOTW_EXPORT(0x0289b548, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289b59c, &SetTargetPosForFlyThroughMove::init_);
BOTW_EXPORT(0x0289bd3c, &SetTargetPosForFlyThroughMove::leave_);
BOTW_EXPORT(0x0289c448, &SetTargetPosForFlyThroughMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0289c504, &SetTargetPosForFlyThroughMove::isFinished);
BOTW_EXPORT(0x0289c540, &SetTargetPosForFlyThroughMove::isFailed);

} // namespace uking::ai
