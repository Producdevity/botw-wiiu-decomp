// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordGuard.h"

#include <algorithm>
#include <array>
#include <cstring>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SiteBossSwordGuard::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0226ac48u, this, params);

    using SiteBossType = sead::RuntimeTypeInfo::TypeNode<0x10487aa4u, 0x10487aa0u, 0x100a5474u>;
    const auto* site_boss_type = SiteBossType::get();
    void* actor = detail::ptrOf(mActor);
    void* boss = (actor != nullptr && detail::vcallAt<bool>(actor, 0xe8, 0xc, site_boss_type))
                     ? actor
                     : nullptr;
    if (boss != nullptr && ((detail::readField<u32>(boss, 0xf00) >> 5) & 1u) != 0u) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100a54d4u));
        void* chem = botw::abi::call<void*>(0x03799dd4u, detail::ptrOf(mActor), key.ptr());
        if (chem != nullptr) {
            botw::abi::call<void>(0x03197fb8u, chem, 0u);
            botw::abi::call<void>(0x031983c8u, chem, 1u);
            botw::abi::call<void>(0x03199310u, chem, 1u);
        }
    }

    botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                          botw::global_ptr_at<const char, 0x100a54e4u>(), 2u, 0u);

    void* ai_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
    if (ai_ctrl != nullptr) {
        if (void* global_mgr = detail::readGlobalPtr(0x10463f38u)) {
            botw::GuestLocal<std::array<u8, 0x0cu>> link_ref{};
            detail::writeField<u8>(link_ref.ptr(), 0x0, 0u);
            detail::writeField<u32>(link_ref.ptr(), 0x4, 0u);
            detail::writeField<u8>(link_ref.ptr(), 0x8, 0u);

            const s32 id = detail::readField<s32>(global_mgr, 0x38);
            if (id == -1) {
                botw::abi::call<void>(0x031f9dc0u, link_ref.ptr(), 0u);
            } else {
                void* mgr = detail::readPtr(global_mgr, 0x34);
                void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
                const u8 flag = detail::readField<u8>(global_mgr, 0x3c);
                void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, id, static_cast<u32>(flag));
                if (proc != nullptr) {
                    using ActorType =
                        sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x100a5434u>;
                    const auto* actor_type = ActorType::get();
                    void* target =
                        detail::vcallAt<bool>(proc, 0xe8, 0xc, actor_type) ? proc : nullptr;
                    botw::abi::call<void>(0x031f9dc0u, link_ref.ptr(), target);
                }
                if (lock != nullptr)
                    botw::abi::call<void>(0x030bb69cu, lock);
            }

            if (detail::readField<u32>(link_ref.ptr(), 0x4) != 0u) {
                botw::GuestLocal<std::array<u8, 0x0cu>> sub_ref{};
                detail::writeField<u8>(sub_ref.ptr(), 0x0, 0u);
                detail::writeField<u32>(sub_ref.ptr(), 0x4, 0u);
                detail::writeField<u8>(sub_ref.ptr(), 0x8, 0u);
                s32 sub_val = 1;

                botw::abi::call<void>(0x0200a328u, link_ref.ptr(), sub_ref.ptr(), 0u);
                if (detail::readField<u32>(sub_ref.ptr(), 0x4) != 0u) {
                    const char* name = botw::abi::call<const char*>(0x030e04c8u, sub_ref.ptr());
                    botw::abi::call<void>(0x0370ee34u, ai_ctrl, 0x2cu, name, 0u);
                    if (botw::abi::call<u32>(0x0200a9f4u, link_ref.ptr(), 0u) == 0u)
                        sub_val = botw::abi::call<s32>(0x02d40464u, link_ref.ptr());
                }

                const s32 count = botw::abi::call<s32>(0x02d40360u, link_ref.ptr());
                botw::GuestLocal<sead::FixedSafeString<16>> fmt_str(sead::SafeString::NoInitTag{});
                const s32 arg_val = count <= 0 ? 1 : std::min(count, sub_val);
                botw::abi::call<void>(0x023dfd5cu, fmt_str.ptr(),
                                      botw::global_ptr_at<const char, 0x100a54c0u>(), arg_val);
                botw::abi::call<void>(0x0370ee34u, ai_ctrl, 0x2fu, fmt_str.ptr(), 0u);
                botw::abi::call<void>(0x031f9d70u, sub_ref.ptr(), 2u);
            }

            botw::abi::call<void>(0x031f9d70u, link_ref.ptr(), 2u);
        }

        botw::abi::call<void>(0x037946f0u, this, botw::global_ptr_at<const char, 0x100a54c4u>(), 0u,
                              3u, 0u, static_cast<f32>(botw::global_at<be<f32>, 0x100a54bcu>()));
    }

    if (void* body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor))) {
        botw::abi::call<void>(0x0226ac48u, this, params);
        void* cur_actor = detail::ptrOf(mActor);
        botw::GuestLocal<sead::Vector3f> pos{};
        const be<u32> pos_words[3] = {
            detail::readField<u32>(cur_actor, 0x204),
            detail::readField<u32>(cur_actor, 0x214),
            detail::readField<u32>(cur_actor, 0x224),
        };
        std::memcpy(pos.ptr(), pos_words, sizeof(pos_words));
        botw::GuestLocal<std::array<u8, 0x30u>> mtx_buf{};
        botw::abi::call<void>(0x037d045cu, mtx_buf.ptr(), detail::fieldPtr(this, 0x60),
                              botw::global_ptr_at<u8, 0x10549de8u>(), pos.ptr(), 0u);
        botw::abi::call<void>(0x0344b1dcu, body, mtx_buf.ptr());
    }
}

bool SiteBossSwordGuard::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7e8u, 0x1048a7ecu, 0x100a53bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489250u, 0x1048924cu, 0x100a53acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100a539cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a538cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a537cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a536cu>>(type);
}

void SiteBossSwordGuard::loadParams_() { botw::abi::tail_call<void>(0x0226b3ccu, this); }

void SiteBossSwordGuard::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::GuestCString key_2_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_2(key_2_cs.cstr());
            u32 res_3 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_2.ptr());
            if (res_3 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_3, 1u);
            botw::abi::call<void>(0x031983c8u, res_3, 0u);
            botw::abi::call<void>(0x03199310u, res_3, 0u);
            return;
        } else {
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            botw::GuestCString key_4_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_4(key_4_cs.cstr());
            u32 res_5 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_4.ptr());
            if (res_5 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_5, 1u);
            botw::abi::call<void>(0x031983c8u, res_5, 0u);
            botw::abi::call<void>(0x03199310u, res_5, 0u);
            return;
        }
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a5474u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::GuestCString key_6_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_6(key_6_cs.cstr());
            u32 res_7 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_6.ptr());
            if (res_7 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_7, 1u);
            botw::abi::call<void>(0x031983c8u, res_7, 0u);
            botw::abi::call<void>(0x03199310u, res_7, 0u);
            return;
        } else {
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            botw::GuestCString key_8_cs("ShieldChemical");
            botw::GuestLocal<sead::SafeString> key_8(key_8_cs.cstr());
            u32 res_9 = botw::abi::call<u32>(0x03799dd4u, detail::ptrOf(mActor), key_8.ptr());
            if (res_9 == 0) {
                return;
            }
            botw::abi::call<void>(0x03197fb8u, res_9, 1u);
            botw::abi::call<void>(0x031983c8u, res_9, 0u);
            botw::abi::call<void>(0x03199310u, res_9, 0u);
            return;
        }
    }
}

BOTW_EXPORT(0x023df498, &SiteBossSwordGuard::enter_);
BOTW_EXPORT(0x023df89c, &SiteBossSwordGuard::leave_);
BOTW_EXPORT(0x023df960, &SiteBossSwordGuard::loadParams_);
BOTW_EXPORT(0x023dff8c, &SiteBossSwordGuard::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023df3d0,
            &constructActionWithPad<SiteBossSwordGuard, 0x100a5518u, 0x0226abccu, 0x5cu>);

} // namespace uking::action
