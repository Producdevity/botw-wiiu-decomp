// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiHorseRiddenByEnemyAI.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

#include <array>
#include <bit>

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

struct HorseInlineParamPack {
    u8 mParams[0x20 * 0x34]{};
    be<s32> mCount{};
};
BOTW_CHECK_SIZE(HorseInlineParamPack, 0x684);

struct HorseActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(HorseActorRef, 0x0c);

void initInlineParamPack(HorseInlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x032dc008u);
    pack->mCount = 0;
}

void destroyInlineParamPack(HorseInlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x032dc0a4u, 0u, 0u);
}

void copyMessageSender(void* dst_ai, const ksys::Message& message) {
    const void* sender = detail::vcallAt<const void*>(&message, 0x0, 0x14);
    detail::copyWords(detail::fieldPtr(dst_ai, 0x28), sender, 4u);
}

bool safeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
#if BOTW_GUEST_LAYOUT
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const u32 lhs_raw = lhs.mStringTop.raw();
    rhs.callAssureTermination();
    const u32 rhs_raw = rhs.mStringTop.raw();
    if (lhs_raw == rhs_raw)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    const auto* a = botw::guest_to_host<const u8>(lhs.mStringTop.raw());
    const auto* b = botw::guest_to_host<const u8>(rhs_raw);
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        if (a[i] != b[i])
            return false;
        if (a[i] == nul)
            return true;
    }
    return false;
#else
    return lhs.isEqual(rhs);
#endif
}

bool dispatchVec3Message(void* ai_self, const ksys::Message& message, u32 key_addr,
                         u32 child_name_addr) {
    void* msg_data = detail::vcallAt<void*>(&message, 0x0, 0x2c);
    botw::abi::call<void>(0x030bb668u);

    botw::GuestLocal<HorseInlineParamPack> pack{};
    initInlineParamPack(pack.ptr());
    const botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    botw::abi::call<void>(0x030ec7dcu, pack.ptr(), detail::fieldPtr(msg_data, 0x3c), key.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, ai_self, detail::globalPtr(child_name_addr), pack.ptr());
    copyMessageSender(ai_self, message);
    destroyInlineParamPack(pack.ptr());
    botw::abi::call<void>(0x030bb69cu, msg_data);
    return true;
}

} // namespace

bool HorseRiddenByEnemyAI::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901d0u, 0x10492d88u, 0x102aa6c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x102aa6b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102aa6a0u>>(type);
}

bool HorseRiddenByEnemyAI::init_(sead::Heap* heap) { return true; }

void HorseRiddenByEnemyAI::calc_() {
    ksys::act::ai::ActionBase* cur_child = vcallGetCurrentChild();
    if (!cur_child)
        return;

    const botw::GuestLocal<sead::SafeString> child_name(cur_child->getName());
    void* sub41c = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x41c);
    const u32 c_6e0_bits = detail::readGlobal<u32>(0x102aa6e0u);
    const u32 c_6e4_bits = detail::readGlobal<u32>(0x102aa6e4u);
    const f32 c_6e0 = std::bit_cast<f32>(c_6e0_bits);
    const f32 c_6e4 = std::bit_cast<f32>(c_6e4_bits);
    const f32 c_6f0 = std::bit_cast<f32>(detail::readGlobal<u32>(0x102aa6f0u));

    if (sub41c != nullptr) {
        void* as_ctrl = detail::readPtr(detail::ptrOf(mActor), 0x394);
        f32 speed_val = 0.0f;
        if ((detail::readField<u32>(sub41c, 0x00) & 1u) != 0u) {
            const s32 slot_a =
                detail::readField<u8>(sub41c, 0x0d) == 0u
                    ? botw::abi::call<s32>(0x032f9420u, detail::fieldPtr(sub41c, 0x08))
                    : static_cast<s32>(static_cast<s8>(detail::readField<u8>(sub41c, 0x2a)));
            botw::GuestLocal<std::array<be<u32>, 2>> key_a;
            (*key_a)[0] = detail::readGlobal<u32>(0x102aa698u);
            (*key_a)[1] = detail::readGlobal<u32>(0x102aa69cu);
            const f32 val_a = botw::abi::call<f32>(0x03712cfcu, as_ctrl, 0u, slot_a, key_a.ptr());

            const s32 slot_b =
                detail::readField<u8>(sub41c, 0x0d) == 0u
                    ? botw::abi::call<s32>(0x032f9420u, detail::fieldPtr(sub41c, 0x08))
                    : static_cast<s32>(static_cast<s8>(detail::readField<u8>(sub41c, 0x2a)));
            botw::GuestLocal<std::array<be<u32>, 2>> key_b;
            (*key_b)[0] = detail::readGlobal<u32>(0x102aa690u);
            (*key_b)[1] = detail::readGlobal<u32>(0x102aa694u);
            const f32 val_b = botw::abi::call<f32>(0x03712cfcu, as_ctrl, 0u, slot_b, key_b.ptr());

            const f32 periods = static_cast<f32>(*detail::ptrOf(mAngryASPeriods_s));
            speed_val = (val_a * val_b) * periods;
            detail::writeField<f32>(this, 0x44, speed_val);
        } else {
            speed_val = detail::readField<f32>(this, 0x44);
        }

        if (speed_val > c_6e0) {
            botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x44), c_6e4);
            botw::abi::call<void>(0x03713060u, as_ctrl, 0x0eu, 0u, c_6f0);
        } else {
            botw::abi::call<void>(0x03713060u, as_ctrl, 0x0eu, 0u, c_6e0);
        }
    }

    void* sub3fc = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x3fc);
    if (detail::vcallAt<s32>(sub3fc, 0x1c, 0x24) > 0) {
        const botw::GuestLocal<sead::SafeString> key_70c(
            sead::SafeString::fromGuestAddr(0x102aa70cu));
        if (!safeStringEqual(*child_name.ptr(), *key_70c.ptr()))
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa70cu), nullptr);
        return;
    }

    {
        const botw::GuestLocal<sead::SafeString> key_70c(
            sead::SafeString::fromGuestAddr(0x102aa70cu));
        if (safeStringEqual(*child_name.ptr(), *key_70c.ptr())) {
            if (detail::vcallAt<s32>(cur_child, 0x0c, 0x2c) != 0 ||
                detail::vcallAt<s32>(cur_child, 0x0c, 0x24) != 0) {
                setFailed();
            }
            return;
        }
    }

    const botw::GuestLocal<sead::SafeString> key_6f4(sead::SafeString::fromGuestAddr(0x102aa6f4u));
    if (safeStringEqual(*child_name.ptr(), *key_6f4.ptr())) {
        using HorseTargetNode =
            sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x102aa6d0u>;
        botw::GuestLocal<HorseActorRef> ref{};
        ref->mFlag0 = 0;
        ref->mPtr4 = nullptr;
        ref->mFlag8 = 0;
        void* resolved = nullptr;
        const s32 link_id = detail::readField<s32>(this, 0x3c);
        if (link_id == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        } else {
            void* pool = detail::readPtr(this, 0x38);
            void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
            const u8 flag = detail::readField<u8>(this, 0x40);
            void* proc = botw::abi::call<void*>(0x0378d8dcu, pool, link_id, static_cast<u32>(flag));
            if (proc != nullptr) {
                if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, HorseTargetNode::get()) == 0u)
                    proc = nullptr;
                resolved = botw::abi::call<void*>(0x031f9dc0u, ref.ptr(), proc);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        if (resolved != nullptr) {
            const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, ref.ptr());
            botw::GuestLocal<sead::Vector3f> pos;
            detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(mtx, 0x0c));
            detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(mtx, 0x1c));
            detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(mtx, 0x2c));
            const botw::GuestLocal<sead::SafeString> key_72c(
                sead::SafeString::fromGuestAddr(0x102aa72cu));
            botw::GuestLocal<ksys::act::ai::GhsPmf> setter{};
            setter->delta = 0;
            setter->index = -1;
            setter->fn_or_vptr_off = 0x032dbfa0u;

            ksys::act::ai::ActionBase* cur = cur_child;
            while (cur) {
                if (cur->mFlags.isOn(ksys::act::ai::ActionBase::Flag_80)) {
                    const s32 count = cur->vcallGetNumChildren();
                    for (s32 i = 0; i < count; ++i) {
                        ksys::act::ai::ActionBase* ch = cur->vcallGetChild(i);
                        botw::GuestLocal<ksys::act::ai::GhsPmf> pmf_copy(*setter);
                        botw::abi::call<void>(0x032dc158u, ch, pos.ptr(), key_72c.ptr(),
                                              pmf_copy.ptr());
                    }
                    break;
                }
                botw::abi::call<void>(0x032dbfa0u, &cur->mParams, pos.ptr(), key_72c.ptr());
                if (cur->mFlags.isOff(ksys::act::ai::ActionBase::Flag_DynamicParamChild))
                    break;
                cur = cur->vcallGetCurrentChild();
            }
        }
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
    }

    auto sendMsgAndSwitch = [&](u32 msg_id, u32 child_addr) {
        botw::GuestLocal<be<u32>> msg(msg_id);
        botw::abi::call<void>(0x030e9a28u, this, detail::fieldPtr(this, 0x28), msg.ptr(), 0u);
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(child_addr), nullptr);
    };

    if (detail::vcallAt<s32>(cur_child, 0x0c, 0x2c) != 0) {
        const botw::GuestLocal<sead::SafeString> key_738(
            sead::SafeString::fromGuestAddr(0x102aa738u));
        if (safeStringEqual(*child_name.ptr(), *key_738.ptr())) {
            sendMsgAndSwitch(0x03800023u, 0x102aa6fcu);
            detail::writeField<u32>(this, 0x48, c_6e4_bits);
            return;
        }
        const botw::GuestLocal<sead::SafeString> key_750(
            sead::SafeString::fromGuestAddr(0x102aa750u));
        if (safeStringEqual(*child_name.ptr(), *key_750.ptr())) {
            sendMsgAndSwitch(0x03800025u, 0x102aa6fcu);
            detail::writeField<u32>(this, 0x48, c_6e4_bits);
            return;
        }
        botw::abi::call<void>(0x037b7e9cu, this, static_cast<u32>(static_cast<u16>(mChildIdx)), 0u);
        return;
    }

    if (detail::vcallAt<s32>(cur_child, 0x0c, 0x24) != 0) {
        const botw::GuestLocal<sead::SafeString> key_738(
            sead::SafeString::fromGuestAddr(0x102aa738u));
        if (safeStringEqual(*child_name.ptr(), *key_738.ptr())) {
            sendMsgAndSwitch(0x03800024u, 0x102aa704u);
            return;
        }
        const botw::GuestLocal<sead::SafeString> key_750(
            sead::SafeString::fromGuestAddr(0x102aa750u));
        if (safeStringEqual(*child_name.ptr(), *key_750.ptr())) {
            sendMsgAndSwitch(0x03800026u, 0x102aa704u);
            return;
        }
        const botw::GuestLocal<sead::SafeString> key_71c(
            sead::SafeString::fromGuestAddr(0x102aa71cu));
        if (safeStringEqual(*child_name.ptr(), *key_71c.ptr())) {
            sendMsgAndSwitch(0x03800021u, 0x102aa704u);
            return;
        }
        if (safeStringEqual(*child_name.ptr(), *key_6f4.ptr())) {
            botw::GuestLocal<be<u32>> msg(0x03800022u);
            botw::abi::call<void>(0x030e9a28u, this, detail::fieldPtr(this, 0x28), msg.ptr(), 0u);
            botw::abi::call<void>(0x0378da14u, detail::fieldPtr(this, 0x38));
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa704u), nullptr);
            return;
        }
        const botw::GuestLocal<sead::SafeString> key_704(
            sead::SafeString::fromGuestAddr(0x102aa704u));
        if (safeStringEqual(*child_name.ptr(), *key_704.ptr())) {
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa6fcu), nullptr);
            detail::writeField<u32>(this, 0x48, c_6e0_bits);
            return;
        }
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa704u), nullptr);
        return;
    }

    if (detail::vcallAt<s32>(cur_child, 0x0c, 0x34) == 0)
        return;

    const botw::GuestLocal<sead::SafeString> key_6fc(sead::SafeString::fromGuestAddr(0x102aa6fcu));
    if (!safeStringEqual(*child_name.ptr(), *key_6fc.ptr()))
        return;
    if (detail::readField<f32>(this, 0x48) < c_6e0)
        return;

    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x48), c_6f0);
    const f32 retry_frames = static_cast<f32>(*detail::ptrOf(mFramesRetryNormalActionAtFailed_s));
    if (!(detail::readField<f32>(this, 0x48) < retry_frames))
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa704u), nullptr);
}

void HorseRiddenByEnemyAI::loadParams_() {
    getStaticParam(&mAngryASPeriods_s, "AngryASPeriods");
    getStaticParam(&mFramesRetryNormalActionAtFailed_s, "FramesRetryNormalActionAtFailed");
}

bool HorseRiddenByEnemyAI::handleMessage_(const ksys::Message& message) {
    void* cur_child = detail::vcallAt<void*>(this, 0x0c, 0xd4);
    void* child_sub = detail::vcallAt<void*>(cur_child, 0x0c, 0x34);
    const u32 msg_id =
        detail::readField<u32>(detail::vcallAt<const void*>(&message, 0x0, 0x24), 0x0);

    switch (msg_id) {
    case 0x03800003u:
        return child_sub == nullptr ? true
                                    : dispatchVec3Message(this, message, 0x102aa7dcu, 0x102aa7e8u);
    case 0x03800005u:
        return child_sub == nullptr ? true
                                    : dispatchVec3Message(this, message, 0x102aa7c0u, 0x102aa800u);
    case 0x03800006u: {
        if (child_sub == nullptr)
            return true;
        void* msg_data = detail::vcallAt<void*>(&message, 0x0, 0x2c);
        botw::abi::call<void>(0x030bb668u);

        botw::GuestLocal<HorseActorRef> ref{};
        const void* link_ptr = detail::fieldPtr(msg_data, 0x3c);
        const s32 link_id = detail::readField<s32>(link_ptr, 0x4);
        if (link_id == -1) {
            botw::abi::call<void>(0x031f9dc0u, ref.ptr(), nullptr);
        } else {
            void* pool = detail::readPtr(link_ptr, 0x0);
            void* lock = botw::abi::call<void*>(0x0378d87cu, pool);
            const u8 flag = detail::readField<u8>(link_ptr, 0x8);
            void* proc = botw::abi::call<void*>(0x0378d8dcu, pool, link_id, static_cast<u32>(flag));
            if (proc != nullptr) {
                if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
                    detail::writeGlobal<u32>(0x10485cd8u, 1u);
                    detail::writeGlobal<u32>(0x10485cdcu, 0x102aa6d0u);
                }
                if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u)
                    proc = nullptr;
                botw::abi::call<void>(0x031f9dc0u, ref.ptr(), proc);
            }
            if (lock != nullptr)
                botw::abi::call<void>(0x030bb69cu, lock);
        }

        const void* mtx = botw::abi::call<const void*>(0x030e3a9cu, ref.ptr());
        botw::GuestLocal<sead::Vector3f> pos;
        detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(mtx, 0x0c));
        detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(mtx, 0x1c));
        detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(mtx, 0x2c));

        botw::GuestLocal<HorseInlineParamPack> pack{};
        initInlineParamPack(pack.ptr());
        const botw::GuestLocal<sead::SafeString> key_pos(
            sead::SafeString::fromGuestAddr(0x102aa7dcu));
        botw::abi::call<void>(0x030ec7dcu, pack.ptr(), pos.ptr(), key_pos.ptr(), 0xffffffffu);
        const botw::GuestLocal<sead::SafeString> key_link(
            sead::SafeString::fromGuestAddr(0x102aa7d0u));
        botw::abi::call<void>(0x030ec8d0u, pack.ptr(), link_ptr, key_link.ptr(), 0xffffffffu);
        const botw::GuestLocal<sead::SafeString> key_flt(
            sead::SafeString::fromGuestAddr(0x102aa818u));
        botw::abi::call<void>(0x030ec75cu, pack.ptr(), key_flt.ptr(), 0xffffffffu,
                              detail::readGlobal<f32>(0x102aa6e0u));
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa7a0u), pack.ptr());

        copyMessageSender(this, message);
        botw::abi::call<void>(0x0378dc60u, detail::fieldPtr(this, 0x38), link_ptr);
        destroyInlineParamPack(pack.ptr());
        botw::abi::call<void>(0x031f9d70u, ref.ptr(), 2u);
        botw::abi::call<void>(0x030bb69cu, msg_data);
        return true;
    }
    case 0x03800007u: {
        const botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102aa7a8u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) == 0u && child_sub != nullptr) {
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa7a8u), nullptr);
            detail::writeField<u32>(this, 0x48, detail::readGlobal<u32>(0x102aa6e4u));
        }
        return true;
    }
    case 0x03800008u: {
        if (child_sub == nullptr)
            return true;
        void* msg_data = detail::vcallAt<void*>(&message, 0x0, 0x2c);
        botw::abi::call<void>(0x030bb668u);

        botw::GuestLocal<HorseInlineParamPack> pack{};
        initInlineParamPack(pack.ptr());
        const botw::GuestLocal<sead::SafeString> key_link(
            sead::SafeString::fromGuestAddr(0x102aa7d0u));
        botw::abi::call<void>(0x030ec8d0u, pack.ptr(), detail::fieldPtr(msg_data, 0x3c),
                              key_link.ptr(), 0xffffffffu);
        const botw::GuestLocal<sead::SafeString> key_flt(
            sead::SafeString::fromGuestAddr(0x102aa818u));
        botw::abi::call<void>(0x030ec75cu, pack.ptr(), key_flt.ptr(), 0xffffffffu,
                              detail::readField<f32>(msg_data, 0x48));
        botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa7b0u), pack.ptr());
        copyMessageSender(this, message);
        destroyInlineParamPack(pack.ptr());
        botw::abi::call<void>(0x030bb69cu, msg_data);
        return true;
    }
    case 0x0380000au: {
        const botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102aa798u));
        if (botw::abi::call<u32>(0x037b82e8u, this, key.ptr()) == 0u && child_sub != nullptr) {
            botw::abi::call<void>(0x037b8284u, this, detail::globalPtr(0x102aa798u), nullptr);
        }
        return true;
    }
    default:
        return false;
    }
}

BOTW_EXPORT(0x032dc2ec, &HorseRiddenByEnemyAI::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032da704, &HorseRiddenByEnemyAI::init_);
BOTW_EXPORT(0x032da76c, &HorseRiddenByEnemyAI::calc_);
BOTW_EXPORT(0x032db824, &HorseRiddenByEnemyAI::loadParams_);
BOTW_EXPORT(0x032db898, &HorseRiddenByEnemyAI::handleMessage_);

} // namespace uking::ai
