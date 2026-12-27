// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCBuyHorse.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct BuyHorseActorRef {
    be<u8> mFlag0{};
    BOTW_PAD(0x01, 0x03);
    gptr<void> mPtr4{};
    be<u8> mFlag8{};
    BOTW_PAD(0x09, 0x03);
};
BOTW_CHECK_SIZE(BuyHorseActorRef, 0x0c);

struct BuyHorseActorView {
    BOTW_PAD(0x00, 0xaec);
    u8 mSubAec[4]{};
    BOTW_PAD(0xaf0, 0x44);
    be<u32> mFlagsB34{};
};
BOTW_CHECK_OFFSET(BuyHorseActorView, mSubAec, 0xaec);
BOTW_CHECK_OFFSET(BuyHorseActorView, mFlagsB34, 0xb34);

u32 resolveBuyHorseActorRef(BuyHorseActorRef* actor_ref, void* handle_data) {
    actor_ref->mPtr4 = nullptr;
    actor_ref->mFlag8 = 0;
    actor_ref->mFlag0 = 0;

    const s32 handle_id = detail::readField<s32>(handle_data, 0x04);
    if (handle_id == -1) {
        botw::abi::call<void>(0x031f9dc0u, actor_ref, nullptr);
        botw::abi::call<void>(0x031f9d70u, actor_ref, 2u);
        return 0u;
    }

    void* mgr = detail::readPtr(handle_data, 0x00);
    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
    void* proc = botw::abi::call<void*>(0x0378d8dcu, mgr, handle_id,
                                        detail::readField<u8>(handle_data, 0x08));
    u32 ok = 0u;
    if (proc != nullptr) {
        if (detail::readGlobal<u32>(0x10485cd8u) == 0u) {
            detail::writeGlobal<u32>(0x10485cd8u, 1u);
            detail::writeGlobal<u32>(0x10485cdcu, 0x10081d54u);
        }
        if (detail::vcallAt<u32>(proc, 0xe8, 0x0c, detail::globalPtr(0x10485cdcu)) == 0u) {
            proc = nullptr;
        }
        ok = botw::abi::call<u32>(0x031f9dc0u, actor_ref, proc);
    }
    if (lock != nullptr) {
        botw::abi::call<void>(0x030bb69cu, lock);
    }
    if (ok == 0u) {
        botw::abi::call<void>(0x031f9d70u, actor_ref, 2u);
    }
    return ok;
}

} // namespace

bool NPCBuyHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c90u, 0x10489c94u, 0x10081d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10081d24u>>(type);
}

void NPCBuyHorse::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlag10 = 1u;
    void* horse_mgr = detail::readGlobalPtr(0x1046d780u);
    void* flag_ctx = detail::readGlobalPtr(0x1046d5b0u);
    bool succeeded = false;

    if (horse_mgr != nullptr && flag_ctx != nullptr) {
        botw::GuestLocal<BuyHorseActorRef> actor_ref;
        void* handle_data = detail::fieldPtr(horse_mgr, 0x1c);
        if (resolveBuyHorseActorRef(actor_ref.ptr(), handle_data) != 0u) {
            if (botw::abi::call<u32>(0x033153acu, horse_mgr, handle_data) != 0u) {
                botw::GuestLocal<be<s32>> flag_val(-1);
                botw::GuestLocal<sead::SafeString> flag_key(
                    sead::SafeString::fromGuestAddr(0x10081d94u));
                void* flag_mgr = detail::readPtr(detail::readPtr(flag_ctx, 0x700), 0x0);
                if (botw::abi::call<u32>(0x0320fadcu, flag_mgr, flag_val.ptr(), flag_key.ptr(),
                                         detail::readField<u8>(flag_ctx, 0x704), 1u) != 0u) {
                    botw::abi::call<void>(0x0330f48cu, horse_mgr, static_cast<u32>(*flag_val), 0u,
                                          0u, 0xffffffffu);
                }
                botw::abi::call<void>(0x032ef924u, actor_ref.ptr(), 1u);
            }

            botw::GuestLocal<be<u32>> name_a(botw::abi::call<u32>(0x032efa60u, actor_ref.ptr()));
            const u32 str_a = botw::abi::call<u32>(0x03314d50u, name_a.ptr());
            botw::abi::call<void>(0x032ef284u, actor_ref.ptr(), str_a,
                                  detail::readField<u32>(detail::readGlobalPtr(0x10463f6cu), 0x10));

            botw::GuestLocal<be<u32>> name_b(botw::abi::call<u32>(0x032efa60u, actor_ref.ptr()));
            const u32 str_b = botw::abi::call<u32>(0x03314dbcu, name_b.ptr());
            botw::abi::call<void>(0x032ef4c0u, actor_ref.ptr(), str_b,
                                  detail::readField<u32>(detail::readGlobalPtr(0x10463f6cu), 0x10));

            botw::abi::call<void>(0x03c6fe5cu, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8),
                                  &mVec14);
            botw::GuestLocal<be<u32>> msg_type(0x03800015u);
            const u32 recv_handle = botw::abi::call<u32>(0x030e0414u, actor_ref.ptr());
            botw::abi::call<void>(0x03799f3cu, detail::ptrOf(mActor), recv_handle, msg_type.ptr(),
                                  &mVec14, 1u);

            void* owner_handle = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x414);
            botw::abi::call<void>(0x033053bcu, owner_handle, handle_data);

            if (auto* npc =
                    dynamicCastActor<BuyHorseActorView, 0x104868f4u, 0x104868f8u, 0x10081d74u>(
                        detail::ptrOf(mActor))) {
                npc->mFlagsB34 = static_cast<u32>(npc->mFlagsB34) | 0x10000u;
                botw::abi::call<void>(0x0378dc60u, npc->mSubAec, handle_data);
            }

            botw::abi::call<void>(0x03317400u, horse_mgr, 0u);
            succeeded = true;
            botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
        }
    }

    if (!succeeded) {
        setFailed();
    }
}

void NPCBuyHorse::calc_() {
    if (callVirtual<u32>(0x2cu) != 0u || callVirtual<u32>(0x24u) != 0u)
        return;

    if (mFlag10 != 0u) {
        void* owner_link = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x414);
        botw::GuestLocal<BuyHorseActorRef> actor_ref;
        void* handle_data = detail::fieldPtr(owner_link, 0x08);
        if (resolveBuyHorseActorRef(actor_ref.ptr(), handle_data) != 0u) {
            const u32 bind_type_init = detail::readGlobal<u32>(0x10487678u);
            void* bind_unit = detail::readPtr(detail::ptrOf(mEventBindUnit_a), 0x0);
            if (bind_type_init == 0u) {
                detail::writeGlobal<u32>(0x10487678u, 1u);
                detail::writeGlobal<u32>(0x1048767cu, 0x10081d84u);
            }
            if (bind_unit != nullptr &&
                detail::vcallAt<u32>(bind_unit, 0x00, 0x0c, detail::globalPtr(0x1048767cu)) != 0u) {
                if (void* unit = detail::readPtr(bind_unit, 0x04)) {
                    void* sub_3b4 = botw::abi::call<void*>(0x030e13c4u, actor_ref.ptr());
                    const u32 default_bits = detail::readGlobal<u32>(0x10081da8u);
                    botw::GuestLocal<sead::Vector3f> vec;
                    detail::writeField<u32>(vec.ptr(), 0x0, default_bits);
                    detail::writeField<u32>(vec.ptr(), 0x8, default_bits);

                    bool has_y = false;
                    f32 y_offset = 0.0f;
                    if (sub_3b4 != nullptr) {
                        y_offset =
                            detail::vcallAt<f32>(detail::fieldPtr(sub_3b4, 0x100), 0x24, 0x6c);
                        has_y = true;
                    }

                    void* actor = detail::ptrOf(mActor);
                    if (void* mii = detail::readPtr(actor, 0x528)) {
                        void* mgr = detail::readGlobalPtr(0x1046d6d8u);
                        void* mii_data = mgr ? detail::readPtr(mgr, 0x14) : nullptr;
                        if (mii_data != nullptr) {
                            const u32 is_female = botw::abi::call<u32>(0x0342f78cu, mii);
                            if (is_female == 0u) {
                                if (!has_y) {
                                    y_offset = detail::readGlobal<f32>(0x10081da8u);
                                    has_y = true;
                                }
                                y_offset += detail::readField<f32>(mii_data, 0x4cc);
                            } else if (is_female == 1u) {
                                if (!has_y) {
                                    y_offset = detail::readGlobal<f32>(0x10081da8u);
                                    has_y = true;
                                }
                                y_offset += detail::readField<f32>(mii_data, 0x4dc);
                            }
                        }
                    }

                    if (has_y) {
                        detail::writeField<f32>(vec.ptr(), 0x4, y_offset);
                    } else {
                        detail::writeField<u32>(vec.ptr(), 0x4, default_bits);
                    }

                    botw::abi::call<void>(0x0378dc60u, unit, handle_data);
                    detail::vcallAt<void>(unit, 0x14, 0x54, unit);
                    detail::writeField<u32>(unit, 0x18, 0x10081dacu);
                    detail::writeField<u16>(unit, 0x1e, 0xffffu);
                    detail::writeField<u16>(unit, 0x1c, 0xffffu);
                    botw::abi::call<void>(0x02000afcu, detail::fieldPtr(unit, 0x3c),
                                          detail::globalPtr(0x10549dd0u), vec.ptr());
                    botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), unit);
                    setFinished();
                }
            }
            botw::abi::call<void>(0x031f9d70u, actor_ref.ptr(), 2u);
        }
    }

    mFlag10 = 0u;
}

void NPCBuyHorse::loadParams_() { getAITreeVariable(&mEventBindUnit_a, "EventBindUnit"); }

BOTW_EXPORT(0x0230ded8, &NPCBuyHorse::enter_);
BOTW_EXPORT(0x0230e510, &NPCBuyHorse::loadParams_);
BOTW_EXPORT(0x0230de7c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230e630, &NPCBuyHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
