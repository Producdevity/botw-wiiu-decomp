#include "Game/Actor/AI/aiNPCReturnAnchor.h"

#include <array>
#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct ReturnAnchorParamPack {
    u8 entries[32 * 52];
    be<s32> count;
};

u8 readGuestByte(u32 guest_addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<const volatile u8>(guest_addr);
#else
    (void)guest_addr;
    return 0u;
#endif
}

} // namespace

void NPCReturnAnchor::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* const actor = rawPtr(mActor);
    void* const npc_sub = detail::readPtr(actor, 0x404);
    if (npc_sub == nullptr) {
        aiSetFailed(this);
        return;
    }

    botw::GuestLocal<sead::Vector3f> basis{};
    detail::writeField<u32>(basis.ptr(), 0x0, detail::readGlobal<u32>(0x10549df4u));
    detail::writeField<u32>(basis.ptr(), 0x4, detail::readGlobal<u32>(0x10549df8u));
    detail::writeField<u32>(basis.ptr(), 0x8, detail::readGlobal<u32>(0x10549dfcu));

    botw::GuestLocal<sead::Vector3f> target_dir{};
    detail::writeField<u32>(target_dir.ptr(), 0x0, detail::readField<u32>(actor, 0x200));
    detail::writeField<u32>(target_dir.ptr(), 0x4, detail::readField<u32>(actor, 0x210));
    detail::writeField<u32>(target_dir.ptr(), 0x8, detail::readField<u32>(actor, 0x220));

    const u32 cond = botw::abi::call<u32>(0x02b40030u, 1u);

    const u8 empty_ch = botw::global_at<u8, 0x10263a00u>();
    const u32 name_70_ea = detail::readField<u32>(npc_sub, 0x70);
    const char* chosen_name = (readGuestByte(name_70_ea) == empty_ch)
                                  ? detail::readPtr<const char>(npc_sub, 0x50)
                                  : detail::globalPtr<const char>(name_70_ea);
    botw::GuestLocal<sead::SafeString> anchor_name(chosen_name);

    if (detail::readGlobal<u32>(0x104868f4u) == 0u) {
        detail::writeGlobal<u32>(0x104868f4u, 1u);
        detail::writeGlobal<u32>(0x104868f8u, 0x10130514u);
    }

    botw::GuestLocal<sead::Vector3f> anchor_rot{};
    botw::GuestLocal<sead::Vector3f> anchor_pos{};
    void* const cur_actor = rawPtr(mActor);
    if (cur_actor != nullptr &&
        detail::vcallAt<u32>(cur_actor, 0xe8, 0x0c, detail::globalPtr(0x104868f8u)) != 0u) {
        if (botw::abi::call<u32>(0x033a09bcu, anchor_pos.ptr(), anchor_rot.ptr(), cur_actor,
                                 anchor_name.ptr(), cond) != 0u) {
            botw::GuestLocal<std::array<be<f32>, 12>> rot_mtx{};
            botw::abi::call<void>(0x020225b4u, rot_mtx.ptr(), anchor_rot.ptr());
            botw::abi::call<void>(0x03c6fe08u, rot_mtx.ptr(), basis.ptr(), basis.ptr());
        }
    }

    botw::GuestLocal<sead::SafeString> wait_str(botw::global_ptr_at<const char, 0x10130558u>());
    void* const sub_str = detail::fieldPtr(npc_sub, 0x128);
    detail::vcallAt<void>(sub_str, 0x04, 0x1c);
    detail::vcallAt<void>(sub_str, 0x04, 0x1c);
    const u32 sub_str_ea_before = detail::readField<u32>(sub_str, 0x0);
    detail::vcallAt<void>(wait_str.ptr(), 0x04, 0x1c);
    const u32 wait_str_ea_after = detail::readField<u32>(wait_str.ptr(), 0x0);
    if (sub_str_ea_before != wait_str_ea_after) {
        const u32 lhs_ea = detail::readField<u32>(sub_str, 0x0);
        const u32 rhs_ea = detail::readField<u32>(wait_str.ptr(), 0x0);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 lhs_ch = readGuestByte(lhs_ea + i);
            const u8 rhs_ch = readGuestByte(rhs_ea + i);
            if (lhs_ch != rhs_ch || lhs_ch == empty_ch)
                break;
        }
    }

    void* const pos_actor = rawPtr(mActor);
    botw::GuestLocal<sead::Vector3f> actor_pos{};
    detail::writeField<u32>(actor_pos.ptr(), 0x0, detail::readField<u32>(pos_actor, 0x204));
    detail::writeField<u32>(actor_pos.ptr(), 0x4, detail::readField<u32>(pos_actor, 0x214));
    detail::writeField<u32>(actor_pos.ptr(), 0x8, detail::readField<u32>(pos_actor, 0x224));

    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, actor_pos.ptr(), anchor_pos.ptr());
    if (dist < detail::readGlobal<f32>(0x10130550u)) {
        const f32 xy = (static_cast<f32>(target_dir->x) * static_cast<f32>(basis->x)) +
                       (static_cast<f32>(target_dir->y) * static_cast<f32>(basis->y));
        const f32 dot = std::fmaf(static_cast<f32>(target_dir->z), static_cast<f32>(basis->z), xy);
        botw::GuestLocal<sead::Vector3f> cross{};
        botw::abi::call<void>(0x03c6fc8cu, target_dir.ptr(), basis.ptr(), cross.ptr());
        const f32 cross_len = botw::abi::call<f32>(0x03c6fcf0u, cross.ptr());
        const f32 angle = botw::abi::call<f32>(0x04210e90u, cross_len, dot);
        if (angle > detail::readGlobal<f32>(0x10130554u)) {
            botw::GuestLocal<ReturnAnchorParamPack> pack;
            botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027b5814u);
            pack->count = 0;

            void* const pack_actor = rawPtr(mActor);
            botw::GuestLocal<sead::Vector3f> target_pos{};
            detail::writeField<u32>(target_pos.ptr(), 0x0,
                                    detail::readField<u32>(pack_actor, 0x204));
            detail::writeField<u32>(target_pos.ptr(), 0x4,
                                    detail::readField<u32>(pack_actor, 0x214));
            detail::writeField<u32>(target_pos.ptr(), 0x8,
                                    detail::readField<u32>(pack_actor, 0x224));

            botw::GuestLocal<sead::SafeString> key_pos(
                botw::global_ptr_at<const char, 0x10130568u>());
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), target_pos.ptr(), key_pos.ptr(), -1);

            botw::GuestLocal<sead::SafeString> key_rot(
                botw::global_ptr_at<const char, 0x10130574u>());
            botw::abi::call<void>(0x030ec7dcu, pack.ptr(), anchor_rot.ptr(), key_rot.ptr(), -1);

            botw::abi::call<void>(kAiChangeChildByName, this,
                                  botw::global_ptr_at<const char, 0x1013058cu>(), pack.ptr());
            botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027b58b0u, 0u, 0u);
        } else {
            botw::abi::call<void>(0x027b4fe4u, this);
        }
        return;
    }

    botw::GuestLocal<ReturnAnchorParamPack> pack;
    botw::abi::call<void>(0x0420cbd8u, pack.ptr(), 32u, 52u, 0x027b5814u);
    pack->count = 0;

    void* const as_list = detail::readPtr(rawPtr(mActor), 0x394);
    auto* as_name = botw::abi::call<sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
    detail::vcallAt<void>(as_name, 0x04, 0x1c);

    botw::GuestLocal<sead::SafeString> key_as(botw::global_ptr_at<const char, 0x10130580u>());
    botw::abi::call<void>(0x030ec604u, pack.ptr(), rawPtr(as_name->mStringTop), key_as.ptr(), 0u,
                          -1);
    botw::abi::call<void>(kAiChangeChildByName, this,
                          botw::global_ptr_at<const char, 0x10130560u>(), pack.ptr());
    aiSetFinished(this);
    botw::abi::call<void>(0x0420cd64u, pack.ptr(), 32u, 52u, 0x027b58b0u, 0u, 0u);
}

bool NPCReturnAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce90u, 0x1048ce94u, 0x101304e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101304d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101304c4u>>(type);
}

BOTW_EXPORT(0x027b4df4, (&constructAiZero<NPCReturnAnchor, kAiCtor, 0x101305c4u>));
BOTW_EXPORT(0x027b4e58, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b5218, &NPCReturnAnchor::enter_);
BOTW_EXPORT(0x027b596c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027b59a8, &aiPostLeave);
BOTW_EXPORT(0x027b59b4, &NPCReturnAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
