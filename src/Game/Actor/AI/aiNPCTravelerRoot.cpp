// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCTravelerRoot.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/messageHelpers.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

void initParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cbd8u, pack, 0x20u, 0x34u, 0x027d1418u);
    detail::writeField<u32>(pack, 0x680, 0u);
}

void finalizeParamPack(ksys::act::ai::InlineParamPack* pack) {
    botw::abi::call<void>(0x0420cd64u, pack, 0x20u, 0x34u, 0x027d14b4u, 0u, 0u);
}

} // namespace

void NPCTravelerRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getStaticParam(&mIsRiderChangableAction_s, "IsRiderChangableAction");
}

void NPCTravelerRoot::leave_() { botw::abi::call<void>(0x027bd778u, this); }

bool NPCTravelerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cef8u, 0x1048cefcu, 0x101330b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x10133078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10133068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10133058u>>(type);
}

bool NPCTravelerRoot::hasPreDeleteCb() { return true; }

bool NPCTravelerRoot::init_(sead::Heap* heap) {
    constexpr u32 kNPCRootInit = 0x027b83f0u;
    constexpr uking::actor::RuntimeType kNpcType{0x104868f4u, 0x104868f8u, 0x101330a8u};
    if (botw::abi::call<u32>(kNPCRootInit, this, heap) == 0u)
        return false;
    mNpc = uking::actor::dynamicCast<void, kNpcType>(detail::ptrOf(mActor));
    return true;
}

bool NPCTravelerRoot::handleMessage_(const ksys::Message* message) {
    constexpr u32 kNPCRootHandleMessage = 0x027bdb60u;
    constexpr u32 kWaitMessage = 0x08000077u;
    constexpr s32 kGetWaitTime = 0x2c;
    if (botw::abi::call<u32>(kNPCRootHandleMessage, this, message) != 0u)
        return true;
    if (message == nullptr || uking::actor::getMessageType(message) != kWaitMessage)
        return false;
    const auto* time = detail::vcallAt<const be<f32>*>(message, 0x00, kGetWaitTime);
    if (time == nullptr)
        return false;
    const f32 wait_time = *time;
    mWaitTimer = wait_time;
    mWaitTimerStep = -1.0f;
    mWaitTime = wait_time;
    return true;
}

void NPCTravelerRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    void* actor = detail::ptrOf(mActor);
    void* root_ai = detail::readPtr(actor, 0x390);
    if (const s32 status = detail::readField<s32>(root_ai, 0xac); status == 8 || status == 9) {
        botw::abi::call<void>(0x027b8848u, this);
        botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
        initParamPack(pack.ptr());
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101330e0u));
        pack->addBool(true, *key, -1);
        aiChangeChildRaw(this, detail::globalPtr<const char>(0x101330d0u), pack.ptr());
        mPad1a4[0] = 1u;
        finalizeParamPack(pack.ptr());
        return;
    }

    if (void* obj_414 = detail::vcallAt<void*>(actor, 0xe8, 0x414);
        obj_414 != nullptr && (detail::readField<u16>(obj_414, 0x18) & 1u) != 0u) {
        botw::abi::call<void>(0x027b8848u, this);
        if (!detail::readBool(*rawPtr(mIsRiderChangableAction_s))) {
            aiChangeChildRaw(this, detail::globalPtr<const char>(0x101330d8u), nullptr);
            return;
        }
        detail::vcallAt<void>(this, 0x0c, 0x114);
        return;
    }

    if (mPad1a4[0] == 0u) {
        if (void* sub_404 = detail::readPtr(actor, 0x404); sub_404 != nullptr) {
            const char* str_78 = detail::readPtr<const char>(sub_404, 0x78);
            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            if (static_cast<u8>(*str_78) != nul) {
                if (void* npc = rawPtr(mNpc); npc != nullptr) {
                    if (void* travel_53c = detail::readPtr(npc, 0x53c);
                        travel_53c != nullptr &&
                        botw::abi::call<u32>(0x033a5e98u, travel_53c) != 0u) {
                        const char* src =
                            botw::abi::call<const char*>(0x033aad54u, travel_53c, actor);
                        botw::GuestLocal<sead::SafeString> src_str(src);
                        auto* dst_buf = detail::fieldPtr<sead::BufferedSafeString>(npc, 0x688);
                        dst_buf->assignCopy(*src_str);
                    }
                }
            }
        }
    } else {
        void* npc = rawPtr(mNpc);
        if (npc == nullptr || detail::readField<s32>(npc, 0xb7c) != 4 ||
            detail::readField<s32>(npc, 0x8e8) < 3) {
            botw::abi::call<void>(0x027b8848u, this);
            botw::GuestLocal<sead::Vector3f> pos;
            botw::abi::call<void>(0x0379864cu, actor, pos.ptr());
            botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
            initParamPack(pack.ptr());
            botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101330ecu));
            pack->addVec3(*pos, *key, -1);
            aiChangeChildRaw(this, detail::globalPtr<const char>(0x101330f8u), pack.ptr());
            finalizeParamPack(pack.ptr());
            return;
        }
    }

    botw::abi::call<void>(0x027b8bccu, this, params);
}

void NPCTravelerRoot::calc_() {
    botw::GuestLocal<sead::SafeString> wait_key(sead::SafeString::fromGuestAddr(0x10133148u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, wait_key.ptr()) != 0u) {
        void* actor = detail::ptrOf(mActor);
        if (void* sub_404 = detail::readPtr(actor, 0x404); sub_404 != nullptr) {
            const char* str_78 = detail::readPtr<const char>(sub_404, 0x78);
            const u8 nul = detail::readGlobal<u8>(0x10263a00u);
            if (static_cast<u8>(*str_78) != nul) {
                botw::abi::call<void>(0x037924b4u, &mWaitTimer);
                const f32 timer = static_cast<f32>(mWaitTimer);
                const f32 limit = detail::readGlobal<f32>(0x10133108u);
                const bool not_greater = !(timer > limit);
                const void* sub_444 = detail::readPtr(actor, 0x444);
                const u8 flag_b = detail::readField<u8>(sub_444, 6);
                const bool bit3_clear = ((flag_b >> 3) & 1u) == 0u;
                const u32 tail_flag = botw::abi::call<u32>(0x02b40030u, 0u);
                const char* str_60 = detail::readPtr<const char>(sub_404, 0x60);
                if ((static_cast<u8>(*str_60) != nul && bit3_clear && tail_flag != 0u) ||
                    (not_greater && tail_flag == 0u)) {
                    botw::abi::call<void>(0x030b0cb8u, detail::fieldPtr(sub_404, 0x78),
                                          detail::globalPtr(0x10549fecu));
                    if (void* npc = rawPtr(mNpc); npc != nullptr)
                        detail::writeField<u32>(npc, 0xaf8, 0u);
                }
            }
        }
    }

    if (void* obj_414 = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x414);
        obj_414 != nullptr && (detail::readField<u16>(obj_414, 0x18) & 1u) != 0u) {
        return;
    }

    const auto isChildDone = [this]() -> bool {
        auto* child = vcallGetCurrentChild();
        return aiIsChildFinished(child) || aiIsChildFailed(child);
    };

    botw::GuestLocal<sead::SafeString> key_3110(sead::SafeString::fromGuestAddr(0x10133110u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_3110.ptr()) != 0u && isChildDone() &&
        mPad1a4[0] != 0u) {
        botw::GuestLocal<sead::Vector3f> pos;
        botw::abi::call<void>(0x0379864cu, detail::ptrOf(mActor), pos.ptr());
        botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
        initParamPack(pack.ptr());
        botw::GuestLocal<sead::SafeString> key_312c(sead::SafeString::fromGuestAddr(0x1013312cu));
        pack->addVec3(*pos, *key_312c, -1);
        aiChangeChildRaw(this, detail::globalPtr<const char>(0x10133138u), pack.ptr());
        finalizeParamPack(pack.ptr());
        return;
    }

    botw::GuestLocal<sead::SafeString> key_3138(sead::SafeString::fromGuestAddr(0x10133138u));
    if (botw::abi::call<u32>(kAiIsCurrentChild, this, key_3138.ptr()) != 0u && isChildDone()) {
        botw::GuestLocal<ksys::act::ai::InlineParamPack> pack;
        initParamPack(pack.ptr());
        botw::GuestLocal<sead::SafeString> key_3120(sead::SafeString::fromGuestAddr(0x10133120u));
        pack->addBool(false, *key_3120, -1);
        aiChangeChildRaw(this, detail::globalPtr<const char>(0x10133118u), pack.ptr());
        if (void* npc = rawPtr(mNpc); npc != nullptr) {
            void* link_aec = detail::fieldPtr(npc, 0xaec);
            if (botw::abi::call<u32>(0x0378da88u, link_aec) != 0u) {
                botw::GuestLocal<LocalStorage<0x0c>> link_buf{};
                detail::writeField<u32>(link_buf.ptr(), 0x04, 0u);
                detail::writeField<u8>(link_buf.ptr(), 0x00, 0u);
                detail::writeField<u8>(link_buf.ptr(), 0x08, 0u);
                if (const s32 id = detail::readField<s32>(link_aec, 0x04); id == -1) {
                    botw::abi::call<void>(0x031f9dc0u, link_buf.ptr(), nullptr);
                } else {
                    void* mgr = detail::readPtr(link_aec, 0x00);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
                    const u8 flag = detail::readField<u8>(link_aec, 0x08);
                    if (void* proc =
                            botw::abi::call<void*>(0x0378d8dcu, mgr, id, static_cast<u32>(flag));
                        proc != nullptr) {
                        constexpr uking::actor::RuntimeType kActorType{0x10485cd8u, 0x10485cdcu,
                                                                       0x10133088u};
                        void* target = uking::actor::dynamicCast<void, kActorType>(proc);
                        botw::abi::call<void>(0x031f9dc0u, link_buf.ptr(), target);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }
                void* mutex = detail::fieldPtr(this, 0x1ac);
                botw::abi::call<void>(0x030bb668u, mutex);
                botw::abi::call<void>(0x0378dce8u, detail::fieldPtr(this, 0x1e8),
                                      detail::ptrOf(mActor), 0u);
                detail::writeField<u32>(this, 0x1f4, detail::readGlobal<u32>(0x1013310cu));
                botw::GuestLocal<be<u32>> msg_id(0x03800008u);
                void* receiver = botw::abi::call<void*>(0x030e0414u, link_buf.ptr());
                botw::abi::call<void>(0x030e9a28u, this, receiver, msg_id.ptr(), mutex);
                botw::abi::call<void>(0x030bb69cu, mutex);
                botw::abi::call<void>(0x031f9d70u, link_buf.ptr(), 2u);
                finalizeParamPack(pack.ptr());
                return;
            }
        }
        finalizeParamPack(pack.ptr());
    }

    botw::abi::call<void>(0x027ba8d0u, this);
}

BOTW_EXPORT(0x027d0ffc, &NPCTravelerRoot::loadParams_);

BOTW_EXPORT(0x027d0ff8, &NPCTravelerRoot::leave_);
BOTW_EXPORT(0x027d155c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027d15a4, &NPCTravelerRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x027d16a0, &NPCTravelerRoot::hasPreDeleteCb);
BOTW_EXPORT(0x027d0738, &NPCTravelerRoot::init_);
BOTW_EXPORT(0x027d07f0, &NPCTravelerRoot::enter_);
BOTW_EXPORT(0x027d0b44, &NPCTravelerRoot::calc_);
BOTW_EXPORT(0x027d1050, &NPCTravelerRoot::handleMessage_);

} // namespace uking::ai
