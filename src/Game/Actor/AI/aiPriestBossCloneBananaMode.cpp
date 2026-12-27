#include "Game/Actor/AI/aiPriestBossCloneBananaMode.h"

#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

bool PriestBossCloneBananaMode::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0280d1a8u, this, heap);
}

void PriestBossCloneBananaMode::leave_() { botw::abi::call<void>(0x0280dfd8u, this); }

void PriestBossCloneBananaMode::loadParams_() { botw::abi::call<void>(0x0280e084u, this); }

void PriestBossCloneBananaMode::calc_() {
    botw::GuestLocal<sead::SafeString> banana_name(sead::SafeString::fromGuestAddr(0x1013cbdcu));
    if (botw::abi::call<u32>(0x037b82e8u, this, banana_name.ptr()) == 0u) {
        ActionBase* child = vcallGetCurrentChild();
        if (detail::vcallAt<u32>(child, 0xc, 0x2c) != 0u ||
            detail::vcallAt<u32>(child, 0xc, 0x24) != 0u) {
            setFinished();
        }
        return;
    }

    if (detail::vcallAt<u32>(this, 0xc, 0x34) != 0u) {
        void* owner = botw::abi::call<void*>(0x027fe888u, this);
        if ((detail::readField<u32>(owner, 0x64) & 0x100u) == 0u) {
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x1013cbd4u), 0u);
            return;
        }
    }

    void* owner = botw::abi::call<void*>(0x027fe888u, this);
    if ((detail::readField<u32>(owner, 0x64) & 0x80u) == 0u)
        return;

    botw::GuestLocal<sead::Vector3f> target_pos{};
    detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readGlobal<u32>(0x10549dd8u));

    void* owner_link_check = botw::abi::call<void*>(0x027fe888u, this);
    if (botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(owner_link_check, 0x18)) != 0u) {
        botw::GuestLocal<std::array<u8, 0x0cu>> actor_link{};
        void* owner_link = botw::abi::call<void*>(0x027fe888u, this);
        if (detail::readField<s32>(owner_link, 0x1c) == -1) {
            botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), 0u);
            const void* sub_a = botw::abi::call<const void*>(0x030e3a9cu, actor_link.ptr());
            detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(sub_a, 0x0c));
            detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(sub_a, 0x1c));
            detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(sub_a, 0x2c));
        } else {
            void* proc_ref =
                botw::abi::call<void*>(0x0378d87cu, detail::readField<u32>(owner_link, 0x18));
            void* found_actor = botw::abi::call<void*>(
                0x0378d8dcu, detail::readField<u32>(owner_link, 0x18),
                detail::readField<u32>(owner_link, 0x1c), detail::readField<u8>(owner_link, 0x20));
            if (found_actor != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x1013cb7cu);
                }
                if (detail::vcallAt<u32>(found_actor, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) ==
                    0u) {
                    found_actor = nullptr;
                }
                botw::abi::call<void>(0x031f9dc0u, actor_link.ptr(), found_actor);
            }
            if (proc_ref != nullptr)
                botw::abi::call<void>(0x030bb69cu, proc_ref);
            const void* sub_a = botw::abi::call<const void*>(0x030e3a9cu, actor_link.ptr());
            detail::writeField<u32>(target_pos.ptr(), 0x0, detail::readField<u32>(sub_a, 0x0c));
            detail::writeField<u32>(target_pos.ptr(), 0x4, detail::readField<u32>(sub_a, 0x1c));
            detail::writeField<u32>(target_pos.ptr(), 0x8, detail::readField<u32>(sub_a, 0x2c));
        }
        botw::abi::call<void>(0x031f9d70u, actor_link.ptr(), 2u);
    }

    ActionBase* pos_child = vcallGetCurrentChild();
    botw::GuestLocal<sead::SafeString> pos_key(sead::SafeString::fromGuestAddr(0x1013cbf8u));
    botw::GuestLocal<ksys::act::ai::GhsPmf> pos_pmf(ksys::act::ai::GhsPmf{0, -1, 0x02812c94u});
    pos_child->setDynamicParamImpl<0x02812e4cu>(target_pos.ptr(), pos_key.ptr(), pos_pmf.ptr());

    ActionBase* actor_child = vcallGetCurrentChild();
    void* owner_actor = botw::abi::call<void*>(0x027fe888u, this);
    botw::GuestLocal<sead::SafeString> actor_key(sead::SafeString::fromGuestAddr(0x1013cbecu));
    botw::GuestLocal<ksys::act::ai::GhsPmf> actor_pmf(ksys::act::ai::GhsPmf{0, -1, 0x030ec3d8u});
    actor_child->setDynamicParamImpl<0x02812f98u>(detail::fieldPtr(owner_actor, 0x18),
                                                  actor_key.ptr(), actor_pmf.ptr());
}

BOTW_EXPORT(0x02812510, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0280d134u>);
BOTW_EXPORT(0x02812564, &PriestBossCloneBananaMode::init_);
BOTW_EXPORT(0x028127a4, &PriestBossCloneBananaMode::calc_);
BOTW_EXPORT(0x02812c4c, &PriestBossCloneBananaMode::leave_);
BOTW_EXPORT(0x028130e4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02813120, &aiPostLeave);

BOTW_EXPORT(0x02812c50, &PriestBossCloneBananaMode::loadParams_);

} // namespace uking::ai
