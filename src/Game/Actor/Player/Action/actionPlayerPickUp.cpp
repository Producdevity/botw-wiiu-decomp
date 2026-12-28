// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPickUp.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

constexpr u32 kOSBlockMove = 0x04004fd0u;

using PickUpActorTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x101d5288u>;
using PickUpWeaponTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486440u, 0x104864a4u, 0x101d52a8u>;

struct PickUpActorLinkData {
    gptr<void> mgr;
    be<s32> handleId;
    u8 handleFlag;
    u8 pad9[3];
};
BOTW_CHECK_SIZE(PickUpActorLinkData, 0x0c);

struct PickUpActorLinkLocal {
    u8 acquired{};
    u8 pad0[3]{};
    be<u32> actor{};
    u8 flag{};
    u8 pad1[3]{};
};
BOTW_CHECK_SIZE(PickUpActorLinkLocal, 0x0c);

struct PickUpMessageExtra {
    be<u32> word0{};
    be<u32> word1{};
};
BOTW_CHECK_SIZE(PickUpMessageExtra, 0x08);

void copyRuneName(void* player, u32 rune_idx) {
    auto* dst = detail::fieldPtr<sead::BufferedSafeString>(player, 0x91c);
    const auto* src = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, rune_idx);
    src->callAssureTermination();
    char* dst_buf = detail::readPtr<char>(dst, 0x0);
    const char* src_buf = detail::readPtr<const char>(src, 0x0);
    if (dst_buf == src_buf)
        return;

    src->callAssureTermination();
    const char* cursor = detail::readPtr<const char>(src, 0x0);
    const u8 terminator = detail::readGlobal<u8>(0x10263a00u);
    s32 length = 0;
    while (static_cast<u8>(*cursor) != terminator) {
        ++length;
        if (length > sead::SafeString::kMaxLength) {
            length = 0;
            break;
        }
        ++cursor;
    }

    const s32 capacity = detail::readField<s32>(dst, 0x08);
    if (length >= capacity)
        length = capacity - 1;
    botw::abi::call<void>(kOSBlockMove, dst_buf, src_buf, static_cast<u32>(length), 0u);
    detail::writeField<u8>(dst_buf, length, terminator);
}

void applyPickedWeapon(void* actor, void* player, u32 slot_fn, u32 msg_str_addr, u32 equip_flag) {
    const u32 slot = botw::abi::call<u32>(slot_fn, player);
    void* eq_mgr = detail::vcallAt<void*>(player, 0xe8, 0x314);
    void* weapon = botw::abi::call<void*>(0x033bccd8u, eq_mgr, slot);
    const auto* weapon_type = PickUpWeaponTypeNode::get();
    if (weapon != nullptr && detail::vcallAt<u32>(weapon, 0xe8, 0x0c, weapon_type) != 0u) {
        botw::GuestLocal<sead::SafeString> msg(sead::SafeString::fromGuestAddr(msg_str_addr));
        botw::GuestLocal<PickUpMessageExtra> extra{};
        botw::abi::call<void>(0x02d35b58u, actor, msg.ptr(), 30u, 0xffffffffu, extra.ptr());
    }
    botw::abi::call<void>(0x0200816cu, actor, equip_flag);
}

bool safeStringsEqual(const sead::SafeString* lhs, const sead::SafeString* rhs) {
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    detail::vcallAt<void>(lhs, 0x04, 0x1c);
    const char* a = detail::ptrOf(lhs->mStringTop);
    detail::vcallAt<void>(rhs, 0x04, 0x1c);
    const char* b = detail::ptrOf(rhs->mStringTop);
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

} // namespace

void PlayerPickUp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c64378u, this, params);

    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 1u);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x8dc, detail::readField<u32>(player, 0x8dc) | 0x20u);

    const f32 blend = detail::readGlobal<f32>(0x101d52d8u);
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101d52e0u), 1u,
                          blend);

    const u32 init_timer_bits = detail::readGlobal<u32>(0x101d52dcu);
    player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1ae4, init_timer_bits);
    detail::writeField<u32>(player, 0x1ae8, init_timer_bits);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 0u);

    botw::GuestLocal<PickUpActorLinkData> link{};
    botw::abi::call<void>(0x0378dca0u, link.ptr());
    if (botw::abi::call<u32>(0x03172c48u, detail::readGlobalPtr(0x1046ce48u), link.ptr()) == 0u ||
        botw::abi::call<u32>(0x033976b4u, link.ptr()) == 0u) {
        botw::abi::call<void>(0x0378da14u, link.ptr());
        return;
    }

    botw::GuestLocal<PickUpActorLinkLocal> ref{};
    ref->acquired = 0u;
    ref->actor = 0u;
    ref->flag = 0u;

    if (static_cast<s32>(link->handleId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    } else {
        void* mgr = detail::ptrOf(link->mgr);
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr, static_cast<s32>(link->handleId),
                                              static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            const auto* actor_type = PickUpActorTypeNode::get();
            if (detail::vcallAt<u32>(target, 0xe8, 0x0c, actor_type) == 0u)
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    void* item_sub = botw::abi::call<void*>(0x030e0578u, ref.ptr());
    if (botw::abi::call<u32>(0x02e1d56cu, item_sub, 0u) == 0u) {
        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, 1u);
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        botw::abi::call<void>(0x0378da14u, link.ptr());
        return;
    }

    const u32 item_kind = botw::abi::call<u32>(0x024b3850u, ref.ptr());
    player = detail::ptrOf(mActor);
    const s32 state_914 = detail::readField<s32>(player, 0x914);
    const u32 flags_83c = detail::readField<u32>(player, 0x83c);
    if (state_914 == 0 && ((flags_83c >> 3) & 1u) != 0u) {
        if (item_kind == 4u) {
            botw::abi::call<void>(0x02d4aa38u, player);
            botw::abi::call<void>(0x02d4b6bcu, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d52e8u), blend);
        } else if (item_kind != 0u) {
            botw::abi::call<void>(0x02d4a908u, player);
            botw::abi::call<void>(0x02d4b6bcu, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d52f8u), blend);
        } else {
            botw::abi::call<void>(0x02d4abbcu, player);
            botw::abi::call<void>(0x02d4b6bcu, detail::ptrOf(mActor),
                                  detail::globalPtr(0x101d5308u), blend);
        }
    } else {
        const auto* rune_name = botw::abi::call<const sead::SafeString*>(0x02d331b4u, player, 1u);
        if (safeStringsEqual(detail::fieldPtr<const sead::SafeString>(player, 0x91c), rune_name)) {
            player = detail::ptrOf(mActor);
            if (!(detail::readField<s32>(player, 0x914) == 0 && item_kind == 4u)) {
                botw::abi::call<void>(0x02d4abbcu, player);
                botw::abi::call<void>(0x02d4b6bcu, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d5308u), blend);
            }
        } else {
            player = detail::ptrOf(mActor);
            if ((detail::readField<u32>(player, 0x83c) & 8u) == 0u) {
                botw::abi::call<void>(0x02d9a348u, player);
            } else if (item_kind != 0u) {
                botw::abi::call<void>(0x02d4aa38u, player);
                botw::abi::call<void>(0x02d4b6bcu, detail::ptrOf(mActor),
                                      detail::globalPtr(0x101d52e8u), blend);
            }
        }
    }

    botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    botw::abi::call<void>(0x0378da14u, link.ptr());
}

void PlayerPickUp::calc_() {
    const u32 init_timer_bits = detail::readGlobal<u32>(0x101d52dcu);
    void* player = detail::ptrOf(mActor);
    detail::writeField<u32>(player, 0x1ae4, init_timer_bits);
    detail::writeField<u32>(player, 0x1ae8, init_timer_bits);

    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    if (botw::abi::call<u32>(0x02d95cc8u, detail::ptrOf(mActor)) != 0u)
        return;
    if (callVirtual<u32>(0x2cu) != 0u)
        return;
    if (callVirtual<u32>(0x24u) != 0u)
        return;

    botw::GuestLocal<PickUpActorLinkData> link{};
    botw::abi::call<void>(0x0378dca0u, link.ptr());
    botw::abi::call<void>(0x03172c48u, detail::readGlobalPtr(0x1046ce48u), link.ptr());
    if (botw::abi::call<u32>(0x033976b4u, link.ptr()) == 0u) {
        setFinished();
        botw::abi::call<void>(0x0378da14u, link.ptr());
        return;
    }

    botw::GuestLocal<PickUpActorLinkLocal> ref{};
    ref->acquired = 0u;
    ref->actor = 0u;
    ref->flag = 0u;

    if (static_cast<s32>(link->handleId) == -1) {
        botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
    } else {
        void* mgr = detail::ptrOf(link->mgr);
        void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
        void* target = botw::abi::call<void*>(0x0378d8dcu, mgr, static_cast<s32>(link->handleId),
                                              static_cast<u32>(link->handleFlag));
        if (target != nullptr) {
            const auto* actor_type = PickUpActorTypeNode::get();
            if (detail::vcallAt<u32>(target, 0xe8, 0x0c, actor_type) == 0u)
                target = nullptr;
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), target);
        }
        if (lock != nullptr)
            botw::abi::call<void>(0x030bb69cu, lock);
    }

    void* item_ptr = botw::abi::call<void*>(0x02d36df4u, ref.ptr());
    botw::abi::call<void>(0x02d6ca90u, detail::ptrOf(mActor), item_ptr, link.ptr(), 1u, 1u);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x2174, 1u);
    botw::abi::call<void>(0x031729e8u, detail::readGlobalPtr(0x1046ce48u),
                          detail::fieldPtr(detail::ptrOf(mActor), 0x2174));

    const bool flag_12a8 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8) != 0u;
    if (!flag_12a8) {
        const u32 item_kind = botw::abi::call<u32>(0x024b3850u, ref.ptr());
        if (item_kind == 3u) {
            copyRuneName(detail::ptrOf(mActor), 3u);
            botw::abi::call<void>(0x02d8ae1cu, detail::ptrOf(mActor));
            void* eq_mgr = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314);
            detail::writeField<u8>(eq_mgr, 0x2c, 0u);
        } else if (item_kind == 4u) {
            player = detail::ptrOf(mActor);
            const s32 state_914 = detail::readField<s32>(player, 0x914);
            if (state_914 == 1 || state_914 == 2) {
                applyPickedWeapon(player, player, 0x02da588cu, 0x101d5330u, 0u);
                detail::writeField<u32>(detail::ptrOf(mActor), 0x914, 0xffffffffu);
            } else if (state_914 == 0) {
                copyRuneName(player, 1u);
            }
            botw::abi::call<void>(0x02d98a3cu, detail::ptrOf(mActor));
        } else {
            if (item_kind == 1u || item_kind == 2u) {
                applyPickedWeapon(detail::ptrOf(mActor), detail::ptrOf(mActor), 0x02d95b74u,
                                  0x101d531cu, 1u);
            }
            copyRuneName(detail::ptrOf(mActor), 1u);
            void* eq_mgr = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x314);
            detail::writeField<u8>(eq_mgr, 0x0c, 0u);
            const u32 c_52d8_bits = detail::readGlobal<u32>(0x101d52d8u);
            const u32 c_5318_bits = detail::readGlobal<u32>(0x101d5318u);
            player = detail::ptrOf(mActor);
            detail::writeField<u32>(player, 0x1738, c_52d8_bits);
            detail::writeField<u32>(player, 0x1734, c_5318_bits);
            detail::writeField<u32>(player, 0x1730, c_5318_bits);
            botw::abi::call<void>(0x02da2460u, detail::ptrOf(mActor));
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    } else {
        const u32 item_kind = botw::abi::call<u32>(0x024b3850u, ref.ptr());
        if (item_kind == 4u) {
            player = detail::ptrOf(mActor);
            const s32 state_914 = detail::readField<s32>(player, 0x914);
            if (state_914 == 1 || state_914 == 2) {
                applyPickedWeapon(player, player, 0x02da588cu, 0x101d5330u, 0u);
            }
        } else if (item_kind == 1u || item_kind == 2u) {
            applyPickedWeapon(detail::ptrOf(mActor), detail::ptrOf(mActor), 0x02d95b74u,
                              0x101d531cu, 1u);
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    setFinished();
    botw::abi::call<void>(0x0378da14u, link.ptr());
}

bool PlayerPickUp::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffc8u, 0x10491068u, 0x101d52c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d52b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d5278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5258u>>(type);
}

BOTW_EXPORT(0x02cb9130, &PlayerPickUp::enter_);
BOTW_EXPORT(0x02cb94ac, &PlayerPickUp::calc_);
BOTW_EXPORT(0x02cba02c, &PlayerPickUp::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
