// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossCreateChildDevice.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

void* castSiteBossActor(void* actor) {
    if (detail::readGlobal<u32>(0x10487aa4u) == 0u) {
        detail::writeGlobal<u32>(0x10487aa0u, 0x100a0c6cu);
        detail::writeGlobal<u32>(0x10487aa4u, 1u);
    }
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr(0x10487aa0u)) == 0u) {
        return nullptr;
    }
    return actor;
}

} // namespace

void SiteBossCreateChildDevice::calc_() {
    void* boss = castSiteBossActor(detail::ptrOf(mActor));
    if (boss == nullptr)
        return;

    const f32 fade_val = detail::readGlobal<f32>(0x100a0cb4u);
    const f32 min_time = detail::readGlobal<f32>(0x100a0d38u);

    if (detail::readField<u8>(this, 0x20) == 0u) {
        bool any_cleared = false;
        for (u32 i = 0; i < 20u; ++i) {
            const u32 bit = 1u << i;
            const u32 pending = detail::readField<u32>(this, 0x24);
            if ((pending & bit) != 0u) {
                const u32 active = detail::readField<u32>(boss, 0xf8c);
                if ((active & bit) == 0u) {
                    const s32 entry_off = 0x1030 + static_cast<s32>(i * 12u);
                    if (botw::abi::call<u32>(0x0378db34u, detail::fieldPtr(boss, entry_off)) == 0u)
                        continue;
                }
                detail::writeField<u32>(boss, 0xf8c, detail::readField<u32>(boss, 0xf8c) & ~bit);
                detail::writeField<u32>(this, 0x24, detail::readField<u32>(this, 0x24) & ~bit);
                any_cleared = true;
            }
        }

        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x28));
        void* actor = detail::ptrOf(mActor);
        const void* sub4fc = detail::readPtr(actor, 0x4fc);
        const bool force_finish =
            !(detail::readField<f32>(this, 0x28) > min_time) ||
            detail::readField<u32>(actor, 0xfc) != 0u ||
            (sub4fc != nullptr && ((detail::readField<u32>(sub4fc, 0x0) >> 17) & 1u) != 0u);
        void* target_link = nullptr;
        if (force_finish) {
            detail::writeField<u8>(this, 0x20, 1u);
            detail::writeField<u32>(this, 0x24, 0u);
            target_link = botw::abi::call<void*>(0x0294e3b8u, actor);
        } else {
            if (detail::readField<u32>(this, 0x24) != 0u || any_cleared)
                return;
            detail::writeField<u8>(this, 0x20, 1u);
            target_link = botw::abi::call<void*>(0x0294e3b8u, actor);
        }

        if (target_link != nullptr && botw::abi::call<u32>(0x0378db34u, target_link) != 0u) {
            const u32 mask = detail::vcallAt<u32>(this, 0x0c, 0x104);
            for (u32 i = 0; i < 20u; ++i) {
                if ((mask & (1u << i)) != 0u) {
                    botw::abi::call<void>(0x02a1fb44u, detail::fieldPtr(boss, 0xf04), i);
                    botw::abi::call<void>(0x02a1e11cu, detail::fieldPtr(boss, 0xf04), target_link,
                                          i);
                }
            }
        }

        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a0d44u), 0u, 0u, 0u,
                              fade_val);
        if (void* boss_after = castSiteBossActor(detail::ptrOf(mActor)); boss_after != nullptr) {
            detail::writeField<u32>(boss_after, 0xf00,
                                    detail::readField<u32>(boss_after, 0xf00) & ~0x00020000u);
        }
        return;
    }

    if (botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x47u, 0u, 0u, 0u) != 0u) {
        detail::writeField<u8>(this, 0x21, 1u);
        if (void* target_link = botw::abi::call<void*>(0x0294e3b8u, detail::ptrOf(mActor));
            target_link != nullptr && botw::abi::call<u32>(0x0378db34u, target_link) != 0u) {
            botw::abi::call<void>(0x02a1e140u, detail::fieldPtr(boss, 0xf04), target_link, 20u);
        }
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u &&
        detail::readField<u8>(this, 0x22) == 0u) {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a0d3cu), 0u, 0u, 0u,
                              fade_val);
        detail::writeField<f32>(this, 0x30, fade_val);
        const u32 init_timer = detail::readGlobal<u32>(0x100a0d34u);
        detail::writeField<u8>(this, 0x22, 1u);
        detail::writeField<u32>(this, 0x2c, init_timer);
        detail::writeField<u32>(this, 0x28, init_timer);
    }

    if (detail::readField<u8>(this, 0x22) != 0u) {
        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x28));
        if (!(detail::readField<f32>(this, 0x28) > min_time))
            detail::setFinished(this);
    }
}

void SiteBossCreateChildDevice::loadParams_() {
    getDynamicParam(&mIsCreateA_d, "IsCreateA");
    getDynamicParam(&mIsCreateB_d, "IsCreateB");
    getDynamicParam(&mIsCreateC_d, "IsCreateC");
    getDynamicParam(&mIsCreateD_d, "IsCreateD");
}

bool SiteBossCreateChildDevice::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6dcu, 0x1048a6e0u, 0x100a0c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0becu>>(type);
}

BOTW_EXPORT(0x023c02b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c0a40, &SiteBossCreateChildDevice::calc_);
BOTW_EXPORT(0x023c0f3c, &SiteBossCreateChildDevice::loadParams_);
BOTW_EXPORT(0x023c1864, &SiteBossCreateChildDevice::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
