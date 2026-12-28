// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemySearchShieldItemFindPlayer.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool checkAiState(ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> state_name(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, state_name.ptr()) != 0u;
}

} // namespace

void EnemySearchShieldItemFindPlayer::loadParams_() {
    botw::abi::call<void>(0x026f977cu, this); // uking::ai::LandHumEnemyFindPlayer::loadParams_
    getStaticParam(&mShieldIdx_s, "ShieldIdx");
    getStaticParam(&mSearchShieldDist_s, "SearchShieldDist");
    getStaticParam(&mNoShieldSearchDist_s, "NoShieldSearchDist");
    getStaticParam(&mSearchObjectDist_s, "SearchObjectDist");
    getStaticParam(&mItemChaseableSpd_s, "ItemChaseableSpd");
    getStaticParam(&mItemChasealeRot_s, "ItemChasealeRot");
    getStaticParam(&mCanGrabHeavy_s, "CanGrabHeavy");
}

bool EnemySearchShieldItemFindPlayer::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02591bd4u, this, heap);
}

void EnemySearchShieldItemFindPlayer::calc_() {
    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const u32 child_finished = child->callVirtual<u32>(0x2cu);
    const f32 zero_f = detail::readGlobal<f32>(0x100f1ebcu);

    if (child_finished != 0u || child->callVirtual<u32>(0x24u) != 0u) {
        if (checkAiState(this, 0x100f1f18u)) {
            if (child->callVirtual<u32>(0x2cu) == 0u &&
                botw::abi::call<u32>(0x025f0abcu, this) != 0u) {
                return;
            }
        } else {
            if (!checkAiState(this, 0x100f1f0cu)) {
                botw::abi::call<void>(0x026f869cu, this);
                return;
            }
            if (child->callVirtual<u32>(0x2cu) != 0u) {
                botw::abi::call<void>(0x025f12b0u, this);
                return;
            }
            if (!(detail::readField<f32>(this, 0x94) > zero_f)) {
                setFailed();
                return;
            }
        }

        if (botw::abi::call<u32>(0x025f0d24u, this) != 0u &&
            botw::abi::call<u32>(0x025f0eccu, this) != 0u) {
            botw::abi::call<void>(0x025f0db8u, this);
        } else {
            botw::abi::call<void>(0x025f12b0u, this);
        }
        return;
    }

    if (child->callVirtual<u32>(0x34u) != 0u) {
        if (checkAiState(this, 0x100f1f18u)) {
            if (!(detail::readField<f32>(this, 0x94) > zero_f)) {
                setFailed();
                return;
            }
        } else if (checkAiState(this, 0x100f1f0cu)) {
            if (!(detail::readField<f32>(this, 0x94) > zero_f)) {
                setFailed();
                return;
            }

            bool skip_search = false;
            if (!checkAiState(this, 0x100f1f18u) && botw::abi::call<u32>(0x025f0abcu, this) != 0u) {
                skip_search = true;
            }

            if (!skip_search) {
                if (botw::abi::call<u32>(0x025f0d24u, this) == 0u) {
                    botw::abi::call<void>(0x025f12b0u, this);
                    return;
                }
                if (botw::abi::call<u32>(0x0378da88u, &mLink138) != 0u) {
                    if (botw::abi::call<u32>(0x025f0eccu, this) == 0u) {
                        botw::abi::call<void>(0x025f12b0u, this);
                        return;
                    }
                    void* proc = botw::abi::call<void*>(0x0378de50u, &mLink138, 0u, 0u);
                    auto* target_actor =
                        action::dynamicCastActor<ksys::act::BaseProc, 0x10486440u, 0x104864a4u,
                                                 0x100f1e8cu>(static_cast<ksys::act::Actor*>(proc));
                    botw::GuestLocal<sead::SafeString> key_target(
                        sead::SafeString::fromGuestAddr(0x100f1f2cu));
                    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
                    setter->delta = 0;
                    setter->index = -1;
                    setter->fn_or_vptr_off = 0x030ec370u;
                    child->setDynamicParamImpl<0x025f1c0cu>(target_actor, key_target.ptr(),
                                                            setter.ptr());
                    botw::abi::call<void>(0x026f869cu, this);
                    return;
                }
            }
        } else if (mFlag150 != 0u) {
            if (botw::abi::call<u32>(0x025f0abcu, this) != 0u)
                return;
            if (botw::abi::call<u32>(0x025f0d24u, this) != 0u &&
                botw::abi::call<u32>(0x025f0eccu, this) != 0u) {
                botw::abi::call<void>(0x025f0db8u, this);
                return;
            }
        }
    }

    botw::abi::call<void>(0x026f869cu, this);
}

void EnemySearchShieldItemFindPlayer::leave_() { botw::abi::call<void>(0x026f9748u, this); }

BOTW_EXPORT(0x025f1770, &EnemySearchShieldItemFindPlayer::loadParams_);

BOTW_EXPORT(0x025f047c, &EnemySearchShieldItemFindPlayer::init_);
BOTW_EXPORT(0x025f131c, &EnemySearchShieldItemFindPlayer::calc_);
BOTW_EXPORT(0x025f176c, &EnemySearchShieldItemFindPlayer::leave_);
BOTW_EXPORT(0x025f1d58, &aiHandlePendingChildChange);

} // namespace uking::ai
