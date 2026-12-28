// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKokkoRoot.h"
#include "Game/Actor/AI/aiPreyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

KokkoRoot* KokkoRoot::construct(KokkoRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<KokkoRoot*>(detail::allocObject(0x1d8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027fac3cu, self, arg); // uking::ai::PreyRoot::PreyRoot
    detail::writeGuestPtr(self, 0x0c, 0x101179c8u);
    detail::writeField<u32>(self, 0x14c, 0u);
    detail::writeGuestPtr(self, 0x150, 0x10263a00u);
    detail::writeGuestPtr(self, 0x154, 0x10263910u);
    detail::writeField<u32>(self, 0x158, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x15c));

    const u32 f_val = detail::readGlobal<u32>(0x101178a4u);
    detail::writeField<u32>(self, 0x168, f_val);
    detail::writeField<u32>(self, 0x16c, f_val);
    detail::writeField<u32>(self, 0x170, f_val);

    detail::writeField<u32>(self, 0x174, 0u);
    detail::writeField<u32>(self, 0x178, 0u);
    detail::writeField<u32>(self, 0x17c, 0u);
    detail::writeField<u32>(self, 0x180, 0u);
    detail::writeGuestPtr(self, 0x184, 0x10117b48u);

    void* str188 = detail::addOffset(self, 0x188);
    detail::writeField<u32>(str188, 0x0, detail::guestAddrOf(detail::addOffset(str188, 0x0c)));
    detail::writeField<s32>(str188, 0x8, 64);
    detail::writeGuestPtr(str188, 0x4, 0x10263950u);
    botw::abi::call<void>(0x030b0fbcu, str188);
    detail::writeGuestPtr(str188, 0x4, 0x10117560u);
    detail::writeField<u8>(str188, 0x0c, detail::readGlobal<u8>(0x10263a00u));
    detail::writeGuestPtr(str188, 0x4, 0x10117590u);

    detail::writeField<u8>(self, 0x1d4, 0u);
    return self;
}

void KokkoRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mStartSpecialAttackCount_s, "StartSpecialAttackCount");
    getStaticParam(&mAvoidCountActorName_s, "AvoidCountActorName");
}

bool KokkoRoot::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x027fb15cu, this, heap); }

bool KokkoRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7d4u, 0x1048c7d8u, 0x10117620u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x101175d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101175c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117550u>>(type);
}

void KokkoRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kPreyRootEnter = 0x027fb254u;
    constexpr u32 kResetLink = 0x0378da14u;
    constexpr u32 kGetHomePos = 0x0294f720u;
    botw::abi::call<void>(kPreyRootEnter, this, params);
    mAttackedCount = 0;
    botw::abi::call<void>(kResetLink, &mAttackerLink);
    mAttackedTimerStep = -1.0f;
    mAttackedTimer = -1.0f;
    mField170 = 0.0f;
    mAvoidActorName.assignCopy(mAvoidCountActorName_s);
    botw::abi::call<void>(kGetHomePos, detail::ptrOf(mActor), 0, &mHomePos);
}

void KokkoRoot::calc_() {
    reinterpret_cast<PreyRoot*>(this)->PreyRoot::calc_();

    if (mField1d4 != 0u) {
        const void* sub444 = detail::readPtr(detail::ptrOf(mActor), 0x444);
        const u8 flags6 = detail::readField<u8>(sub444, 6);
        const char* str_a = (flags6 & 6u) != 0u ? detail::globalPtr<const char>(0x101178f4u)
                                                : detail::globalPtr<const char>(0x101178f8u);
        const u32 status = botw::abi::call<u32>(0x03677224u, detail::readGlobal<u32>(0x1047be88u));
        const char* str_b = status != 0u ? detail::globalPtr<const char>(0x101178f4u)
                                         : detail::globalPtr<const char>(0x101178f8u);
        botw::GuestLocal<sead::FixedSafeString<64>> debug_str(sead::SafeString::NoInitTag{});
        botw::abi::call<void*>(0x026e8a34u, debug_str.ptr(),
                               detail::globalPtr<const char>(0x10117910u), str_a, str_b);
    }

    void* actor = detail::ptrOf(mActor);
    void* hit_mgr = botw::abi::call<void*>(0x02b62bc8u, actor);
    const u32 zero_bits = detail::readGlobal<u32>(0x101178a8u);

    if (hit_mgr != nullptr && ((detail::readField<u16>(hit_mgr, 0x18e) & 0x0002u) != 0u ||
                               detail::vcallAt<s32>(hit_mgr, 0x1c, 0x24) > 0)) {
        const void* sub444 = detail::readPtr(actor, 0x444);
        if ((detail::readField<u8>(sub444, 6) & 6u) != 0u)
            return;

        botw::GuestLocal<uking::actor::ProcLink> attacker_link;
        botw::abi::call<void>(0x0378dca0u, attacker_link.ptr());

        const void* atk_link = detail::vcallAt<const void*>(hit_mgr, 0x1c, 0x124);
        bool resolved_attacker = true;
        if (botw::abi::call<u32>(0x033969b8u, atk_link) != 0u) {
            botw::abi::call<void>(0x0378dc60u, attacker_link.ptr(), atk_link);
        } else {
            const auto* link2 =
                detail::vcallAt<const uking::actor::ProcLink*>(hit_mgr, 0x1c, 0x12c);
            botw::GuestLocal<uking::actor::ActorAccess::Data> access;
            bool found_sub = false;

            if (static_cast<s32>(link2->mId) == -1) {
                botw::abi::call<void>(0x031f9dc0u, access.ptr(), nullptr);
                const void* empty_link = botw::abi::call<const void*>(0x02b62ba8u);
                botw::abi::call<void>(0x0378dc60u, attacker_link.ptr(), empty_link);
            } else {
                void* lock = botw::abi::call<void*>(0x0378d87cu, detail::ptrOf(link2->mHandle));
                void* proc = botw::abi::call<void*>(0x0378d8dcu, detail::ptrOf(link2->mHandle),
                                                    static_cast<u32>(link2->mId),
                                                    static_cast<u32>(link2->mFlag));
                u32 set_res = 0u;
                if (proc != nullptr) {
                    auto* actor_proc = uking::actor::dynamicCast<
                        void, uking::actor::RuntimeType{0x10485cd8u, 0x10485cdcu, 0x101175e8u}>(
                        proc);
                    set_res = botw::abi::call<u32>(0x031f9dc0u, access.ptr(), actor_proc);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);

                if (set_res == 0u) {
                    const void* empty_link = botw::abi::call<const void*>(0x02b62ba8u);
                    botw::abi::call<void>(0x0378dc60u, attacker_link.ptr(), empty_link);
                } else {
                    const void* sub_link = botw::abi::call<const void*>(0x02005fe4u, access.ptr());
                    if (botw::abi::call<u32>(0x033969b8u, sub_link) == 0u) {
                        const void* empty_link = botw::abi::call<const void*>(0x02b62ba8u);
                        botw::abi::call<void>(0x0378dc60u, attacker_link.ptr(), empty_link);
                    } else {
                        const void* sub_link2 =
                            botw::abi::call<const void*>(0x02005fe4u, access.ptr());
                        botw::abi::call<void>(0x0378dc60u, attacker_link.ptr(), sub_link2);
                        found_sub = true;
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, access.ptr(), 2u);

            if (!found_sub &&
                botw::abi::call<u32>(0x03677224u, detail::readGlobal<u32>(0x1047be88u)) != 0u) {
                resolved_attacker = false;
            }
        }

        if (!resolved_attacker) {
            botw::abi::call<void>(0x0378da14u, attacker_link.ptr());
            return;
        }

        const u32 next_count = static_cast<u32>(mAttackedCount) + 1u;
        mAttackedCount = next_count;
        if (static_cast<s32>(next_count) >=
            static_cast<s32>(*detail::ptrOf(mStartSpecialAttackCount_s))) {
            botw::abi::call<void>(0x0378dc60u, &mAttackerLink, attacker_link.ptr());
            const u32 timer_init_bits = detail::readGlobal<u32>(0x101178ecu);
            detail::writeField<u32>(this, 0x170, zero_bits);
            detail::writeField<u32>(this, 0x16c, timer_init_bits);
            detail::writeField<u32>(this, 0x168, timer_init_bits);
        }
        botw::abi::call<void>(0x0378da14u, attacker_link.ptr());
    }

    if (!(static_cast<f32>(mAttackedTimer) > detail::readGlobal<f32>(0x101178f0u)))
        return;

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    const u32 vres = callVirtual<u32>(0x114u);
    bool reset_timers = false;

    if (vres != 0u) {
        botw::abi::call<void>(0x0378da14u, &mAttackerLink);
        detail::writeField<u32>(this, 0x168, zero_bits);
        reset_timers = true;
    } else if (phys != nullptr && botw::abi::call<u32>(0x0344a570u, phys) != 0u) {
        bool can_trigger = false;
        if (botw::abi::call<u32>(0x0378da88u, &mAttackerLink) != 0u &&
            botw::abi::call<u32>(0x026e722cu, this) == 0u) {
            botw::GuestLocal<sead::SafeString> state_str(
                sead::SafeString::fromGuestAddr(0x101178fcu));
            if (botw::abi::call<u32>(0x02e1cc84u, state_str.ptr(), 0u) == 0u)
                can_trigger = true;
        }

        if (can_trigger) {
            if (botw::abi::call<u32>(0x033969b8u, &mAttackerLink) != 0u) {
                botw::abi::call<void>(0x026e73d4u, this, &mAttackerLink);
                botw::abi::call<void>(0x0378da14u, &mAttackerLink);
                detail::writeField<u32>(this, 0x168, zero_bits);
            } else {
                botw::abi::call<void>(0x026e7234u, this, &mAttackerLink);
                botw::abi::call<void>(0x026e7440u, this);
                botw::abi::call<void>(0x0378da14u, &mAttackerLink);
                detail::writeField<u32>(this, 0x168, zero_bits);
            }
        } else {
            botw::abi::call<void>(0x0378da14u, &mAttackerLink);
            detail::writeField<u32>(this, 0x168, zero_bits);
        }
        reset_timers = true;
    }

    if (reset_timers) {
        const u32 val_101178a4 = detail::readGlobal<u32>(0x101178a4u);
        detail::writeField<u32>(this, 0x16c, zero_bits);
        detail::writeField<u32>(this, 0x170, val_101178a4);
    }

    botw::abi::call<void>(0x037924b4u, &mAttackedTimer);
}

BOTW_EXPORT(0x026e6ea4, &KokkoRoot::construct);
BOTW_EXPORT(0x026e797c, &KokkoRoot::loadParams_);

BOTW_EXPORT(0x026e711c, &KokkoRoot::init_);
BOTW_EXPORT(0x026e74f8, &KokkoRoot::calc_);
BOTW_EXPORT(0x026e8ed8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026e8f64, &KokkoRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026e7120, &KokkoRoot::enter_);

} // namespace uking::ai
