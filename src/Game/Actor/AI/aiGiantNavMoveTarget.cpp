#include "Game/Actor/AI/aiGiantNavMoveTarget.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

constexpr u32 kChildName1018Addr = 0x10101018u;
constexpr u32 kChildName1020Addr = 0x10101020u;
constexpr u32 kChildName1028Addr = 0x10101028u;
constexpr u32 kChildName103cAddr = 0x1010103cu;
constexpr u32 kTargetPosKeyAddr = 0x10101030u;

u32 isGiantNavChild(const GiantNavMoveTarget* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(kAiIsCurrentChild, self, key.ptr());
}

u32 readOrInitGiantNavNanBits() {
    if (detail::readGlobal<u32>(0x10485d38u) == 0u) {
        detail::writeGlobal<u32>(0x10485d38u, 1u);
        detail::writeGlobal<u32>(0x10486b1cu, 0x7fc00000u);
    }
    return detail::readGlobal<u32>(0x10486b1cu);
}

void resetGiantNavAgent(void* self_ctrl_owner) {
    void* ctrl = detail::readPtr(self_ctrl_owner, 0x40);
    void* agent = detail::readPtr(ctrl, 0x0);
    if (agent != nullptr) {
        const u32 zero_bits = detail::readGlobal<u32>(0x10100fb4u);
        void* lock = detail::fieldPtr(agent, 0x198);
        botw::abi::call<void>(0x030bb668u, lock);
        detail::writeField<u32>(agent, 0x1d4, detail::readField<u32>(agent, 0x1d4) | 0x00010000u);
        detail::writeField<u32>(agent, 0x1d4, detail::readField<u32>(agent, 0x1d4) & 0xffdfefffu);
        detail::writeField<u8>(agent, 0x248, 0u);
        const u32 nan1 = readOrInitGiantNavNanBits();
        detail::writeField<u32>(agent, 0x15c, nan1);
        detail::writeField<u32>(agent, 0x160, nan1);
        detail::writeField<u32>(agent, 0x164, nan1);
        const u32 nan2 = readOrInitGiantNavNanBits();
        detail::writeField<u32>(agent, 0x1f4, zero_bits);
        detail::writeField<u32>(agent, 0x16c, nan2);
        detail::writeField<u32>(agent, 0x1f0, zero_bits);
        detail::writeField<u32>(agent, 0x170, nan2);
        detail::writeField<u32>(agent, 0x280, zero_bits);
        detail::writeField<u8>(agent, 0x197, 0u);
        detail::writeField<u32>(agent, 0x168, nan2);
        detail::writeField<u32>(agent, 0x1f8, zero_bits);
        botw::abi::call<void>(0x030bb69cu, lock);
    }
    detail::writeField<u32>(detail::readPtr(self_ctrl_owner, 0x40), 0x04, 0xffffffffu);
}

struct GiantActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(GiantActorVtableView, mVtable, 0xe8);

struct GiantNavObjView {
    BOTW_PAD(0x0, 0x198);
    u8 mLock198[0xb0];
    u8 mState248;
};
BOTW_CHECK_OFFSET(GiantNavObjView, mLock198, 0x198);
BOTW_CHECK_OFFSET(GiantNavObjView, mState248, 0x248);

struct GiantNavAgentView {
    BOTW_PAD(0x0, 0x25c);
    be<f32> mBaseSpeed;
    be<f32> mSpeedScale;
};
BOTW_CHECK_OFFSET(GiantNavAgentView, mBaseSpeed, 0x25c);
BOTW_CHECK_OFFSET(GiantNavAgentView, mSpeedScale, 0x260);

struct GiantNavCtrlView {
    gptr<GiantNavAgentView> mAgent;
};

} // namespace

void GiantNavMoveTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* nav = botw::abi::call<void*>(0x0295aac0u, static_cast<ksys::act::Actor*>(mActor));
    mNavCtrl = nav;
    if (nav == nullptr) {
        botw::abi::call<void>(0x02654828u, this);
        botw::abi::call<void>(0x030ea2e0u, this);
        return;
    }

#if BOTW_GUEST_LAYOUT
    auto* actor = reinterpret_cast<GiantActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
    const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x16cu);
    if (auto* obj = botw::abi::call<GiantNavObjView*>(fn, actor); obj != nullptr) {
        botw::abi::call<void>(0x030bb668u, obj->mLock198);
        const u8 state = obj->mState248;
        const bool shouldReset = (state == 5u || state == 4u);
        botw::abi::call<void>(0x030bb69cu, obj->mLock198);
        if (shouldReset)
            botw::abi::call<void>(0x03467dd8u, obj);
    }
#endif

    auto* ctrl = static_cast<GiantNavCtrlView*>(static_cast<void*>(mNavCtrl));
    if (GiantNavAgentView* agent = ctrl->mAgent; agent != nullptr) {
        const f32 speed =
            static_cast<f32>(agent->mBaseSpeed) * static_cast<f32>(agent->mSpeedScale);
        botw::abi::call<void>(0x03467784u, agent, speed);
    }
    vcallSelf<void, 0x114u>(this);
}

void GiantNavMoveTarget::calc_() {
    if (detail::ptrOf(mNavCtrl) == nullptr) {
        aiSetFailed(this);
        return;
    }

    ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
    const bool child_done = aiIsChildFinished(child) || aiIsChildFailed(child);
    if (child_done) {
        if (botw::abi::call<u32>(0x0265513cu, this) != 0u &&
            botw::abi::call<u32>(0x02654be8u, this) != 0u) {
            botw::abi::call<void>(0x026551f4u, this);
            aiSetFinished(this);
            return;
        }
        if (isGiantNavChild(this, kChildName1018Addr) != 0u) {
            if (aiIsChildFinished(child)) {
                aiSetFinished(this);
                return;
            }
            if (botw::abi::call<u32>(0x02654974u, this) != 0u) {
                botw::abi::call<void>(0x02654fbcu, this);
                botw::abi::call<void>(0x02654828u, this);
                return;
            }
            botw::GuestLocal<std::array<u8, 0x0c>> escape_pos;
            if (botw::abi::call<u32>(0x02654a5cu, this, escape_pos.ptr()) != 0u) {
                botw::abi::call<void>(0x02654ae4u, this, escape_pos.ptr());
                return;
            }
            aiSetFailed(this);
            return;
        }
        if (isGiantNavChild(this, kChildName1020Addr) != 0u) {
            if (aiIsChildFinished(child)) {
                if (botw::abi::call<u32>(0x02654be8u, this) != 0u) {
                    botw::abi::call<void>(0x02654c40u, this);
                    return;
                }
                botw::abi::call<void>(0x02654fbcu, this);
                botw::abi::call<void>(0x02654828u, this);
                return;
            }
            if (botw::abi::call<u32>(0x02654974u, this) != 0u) {
                botw::abi::call<void>(0x02654fbcu, this);
                botw::abi::call<void>(0x02654828u, this);
                return;
            }
            botw::GuestLocal<std::array<u8, 0x0c>> escape_pos;
            if (botw::abi::call<u32>(0x02654a5cu, this, escape_pos.ptr()) != 0u) {
                botw::abi::call<void>(0x02654ae4u, this, escape_pos.ptr());
                return;
            }
            aiSetFailed(this);
            return;
        }
        if (isGiantNavChild(this, kChildName1028Addr) != 0u) {
            if (aiIsChildFinished(child)) {
                if (botw::abi::call<u32>(0x02654e14u, this) != 0u) {
                    botw::abi::call<void>(0x02654e2cu, this, detail::ptrOf(mTargetPos_d));
                    return;
                }
                if (botw::abi::call<u32>(0x02655324u, this) == 0u &&
                    botw::abi::call<u32>(0x0265533cu, this) != 0u) {
                    botw::abi::call<void>(0x02654828u, this);
                    return;
                }
            }
            aiSetFailed(this);
            return;
        }
        if (isGiantNavChild(this, kChildName103cAddr) != 0u) {
            if (botw::abi::call<u32>(0x02654be8u, this) != 0u) {
                botw::abi::call<void>(0x02654c40u, this);
                return;
            }
            if (botw::abi::call<u32>(0x02654e14u, this) != 0u) {
                botw::abi::call<void>(0x02654e2cu, this, detail::ptrOf(mTargetPos_d));
                return;
            }
            botw::abi::call<void>(0x026551f4u, this);
            aiSetFailed(this);
            return;
        }
    } else if (aiIsChildChangeable(child)) {
        if (isGiantNavChild(this, kChildName1018Addr) != 0u) {
            if (botw::abi::call<u32>(0x02654974u, this) == 0u) {
                botw::GuestLocal<std::array<u8, 0x0c>> escape_pos;
                if (botw::abi::call<u32>(0x02654a5cu, this, escape_pos.ptr()) != 0u) {
                    botw::abi::call<void>(0x02654ae4u, this, escape_pos.ptr());
                    return;
                }
                botw::abi::call<void>(0x02654828u, this);
                return;
            }
            if (botw::abi::call<u32>(0x0265513cu, this) != 0u) {
                if (botw::abi::call<u32>(0x02654c28u, this) == 0u)
                    resetGiantNavAgent(this);
                aiSetFinished(this);
                return;
            }
            if (botw::abi::call<u32>(0x02654be8u, this) != 0u) {
                if (botw::abi::call<u32>(0x02654c28u, this) == 0u)
                    resetGiantNavAgent(this);
            } else {
                if (botw::abi::call<u32>(0x02654e14u, this) != 0u) {
                    botw::abi::call<void>(0x02654e2cu, this, detail::ptrOf(mTargetPos_d));
                    return;
                }
                if (botw::abi::call<u32>(0x02655324u, this) != 0u) {
                    botw::abi::call<void>(0x02654828u, this);
                    return;
                }
                if (botw::abi::call<u32>(0x02654c28u, this) == 0u) {
                    botw::abi::call<void>(0x02654fbcu, this);
                    return;
                }
            }
        } else if (isGiantNavChild(this, kChildName1020Addr) != 0u) {
            if (botw::abi::call<u32>(0x02654974u, this) != 0u &&
                botw::abi::call<u32>(0x02654be8u, this) != 0u &&
                botw::abi::call<u32>(0x02655350u, this) != 0u) {
                botw::abi::call<void>(0x02654c40u, this);
                return;
            }
        } else if (isGiantNavChild(this, kChildName103cAddr) != 0u) {
            if (botw::abi::call<u32>(0x02655508u, this) != 0u)
                return;
        }
    }

    if (isGiantNavChild(this, kChildName1020Addr) != 0u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x44));
        if (!(detail::readField<f32>(this, 0x44) > detail::readGlobal<f32>(0x10101014u)))
            botw::abi::call<void>(0x02654fbcu, this);
    }

    if (isGiantNavChild(this, kChildName1028Addr) != 1u) {
        ksys::act::ai::ActionBase* target_child = vcallGetCurrentChild();
        void* target_pos = detail::ptrOf(mTargetPos_d);
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(kTargetPosKeyAddr));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x02656280u;
        target_child->setDynamicParamImpl<0x026565d0u>(target_pos, key.ptr(), setter.ptr());
    }
}

bool GiantNavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c204u, 0x1048c200u, 0x10100f8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10100f7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10100f6cu>>(type);
}

void GiantNavMoveTarget::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mTargetVMax_s, "TargetVMax");
    getStaticParam(&mTargetVMin_s, "TargetVMin");
    getStaticParam(&mFrontAngle_s, "FrontAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x026546dc, (&constructAiZero<GiantNavMoveTarget, kAiCtor, 0x101010b4u>));
BOTW_EXPORT(0x026547ac, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02654838, &GiantNavMoveTarget::enter_);
BOTW_EXPORT(0x026555b4, &GiantNavMoveTarget::calc_);
BOTW_EXPORT(0x02655eb0, &GiantNavMoveTarget::loadParams_);
BOTW_EXPORT(0x0265671c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02656758, &aiPostLeave);
BOTW_EXPORT(0x02656764, &GiantNavMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
