// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/AI/aiHorseRiddenByEnemyAI.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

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
BOTW_EXPORT(0x032db824, &HorseRiddenByEnemyAI::loadParams_);
BOTW_EXPORT(0x032db898, &HorseRiddenByEnemyAI::handleMessage_);

} // namespace uking::ai
