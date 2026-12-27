// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossGiantEnemyRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace {

namespace detail = uking::action::detail;

void initRttiGuard(u32 guard_addr, u32 slot_addr, u32 vtbl_addr) {
    if (detail::readGlobal<u32>(guard_addr) == 0u) {
        detail::writeGlobal<u32>(guard_addr, 1u);
        detail::writeGlobal<u32>(slot_addr, vtbl_addr);
    }
}

} // namespace

PriestBossGiantEnemyRoot* PriestBossGiantEnemyRoot::construct(PriestBossGiantEnemyRoot* self,
                                                              const InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<PriestBossGiantEnemyRoot*>(kOperatorNew, 0x25cu);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x027ff540u, self, arg);
    self->mVtable = gptr<const void>::from_raw(0x1013ea08u);

    fieldAt<be<u32>>(self, 0x16cu) = 0u;
    fieldAt<be<u32>>(self, 0x170u) = 0u;
    fieldAt<be<u32>>(self, 0x174u) = 0u;

    fieldAt<be<u32>>(self, 0x178u) = 0x101af4e8u;
    fieldAt<be<u32>>(self, 0x17cu) = 0x7f800000u;
    fieldAt<be<u32>>(self, 0x180u) = 0x101af500u;
    fieldAt<be<u32>>(self, 0x184u) = 0x7f800000u;

    fieldAt<be<u32>>(self, 0x188u) = 0u;
    fieldAt<be<u32>>(self, 0x18cu) = 0x080000dau;
    fieldAt<u8>(self, 0x190u) = 0u;
    fieldAt<be<u32>>(self, 0x194u) = 0x1013e7fcu;
    fieldAt<be<u32>>(self, 0x198u) = 0u;
    fieldAt<be<u32>>(self, 0x1a8u) = 0u;
    fieldAt<be<u32>>(self, 0x1acu) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1b0u);

    fieldAt<be<u32>>(self, 0x1dcu) = 0x1013e78cu;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x1bcu);
    fieldAt<be<u32>>(self, 0x1c8u) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1ccu) = 0xffffffffu;
    fieldAt<be<u32>>(self, 0x1d0u) = 0u;
    fieldAt<be<u32>>(self, 0x1d4u) = 0u;
    fieldAt<u8>(self, 0x1d8u) = 0u;
    fieldAt<be<u32>>(self, 0x1dcu) = 0x101ad5e0u;
    fieldAt<be<u32>>(self, 0x1e0u) = 0u;
    fieldAt<be<u32>>(self, 0x1e4u) = 1u;
    fieldAt<be<u32>>(self, 0x1e8u) = 0xffffffffu;

    for (u32 off = 0x1ecu; off <= 0x1f8u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x1fcu) = 0x1013ebc0u;
    fieldAt<be<u32>>(self, 0x200u) = 0u;
    fieldAt<be<u32>>(self, 0x204u) = 0u;
    fieldAt<be<u32>>(self, 0x208u) = 0u;
    fieldAt<be<f32>>(self, 0x20cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x210u) = 0.0f;
    fieldAt<be<f32>>(self, 0x214u) = -1.0f;

    fieldAt<be<u32>>(self, 0x218u) = 0x1013e83cu;
    fieldAt<be<u32>>(self, 0x21cu) = 0u;
    fieldAt<be<u16>>(self, 0x220u) = 0u;
    fieldAt<be<u16>>(self, 0x222u) = 0u;
    fieldAt<be<u32>>(self, 0x224u) = 0u;

    fieldAt<be<u32>>(self, 0x228u) = 0x1013e86cu;
    fieldAt<be<u32>>(self, 0x22cu) = 0u;
    fieldAt<be<u16>>(self, 0x230u) = 0u;
    fieldAt<be<u16>>(self, 0x232u) = 0u;
    fieldAt<be<u32>>(self, 0x234u) = 0u;

    for (u32 off = 0x238u; off <= 0x244u; off += 4u)
        fieldAt<be<u32>>(self, off) = 0u;
    fieldAt<be<u32>>(self, 0x248u) = 0x1013ebe8u;
    fieldAt<be<u32>>(self, 0x24cu) = 1u;

    fieldAt<be<u32>>(self, 0x250u) = 0u;
    fieldAt<be<u32>>(self, 0x254u) = 0u;
    fieldAt<be<u32>>(self, 0x258u) = 0u;
    return self;
#else
    (void)arg;
    return self;
#endif
}

bool PriestBossGiantEnemyRoot::handleMessage_(const ksys::Message& message) {
    botw::abi::call<bool>(0x027ff718u, this, &message);
    if (void* sub = detail::vcallAt<void*>(rawPtr(mActor), 0xe8, 0x444); sub != nullptr) {
        if (msgType(message) == 0x080000ddu) {
            void* sub_target = detail::vcallAt<void*>(rawPtr(mActor), 0xe8, 0x444);
            botw::abi::call<void>(0x031634b4u, sub_target, &message);
            return true;
        }
    }
    if (botw::abi::call<u32>(0x02b371f0u, detail::fieldPtr(this, 0x1bc), &message) == 0u)
        return false;

    const s32 idx = detail::readField<s32>(this, 0x1e8);
    if (idx < 0) {
        botw::abi::call<void>(0x0281e794u, mField1ec);
    } else {
        const u32 flag = (detail::readField<u32>(this, 0x1e4) != 0u) ? 1u : 0u;
        botw::abi::call<void>(0x0281e854u, mField1ec, idx, flag);
    }
    return true;
}

void PriestBossGiantEnemyRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028003fcu, this, params);
    if (detail::readField<u32>(this, 0x1f4) == 0u) {
        void* sub = detail::vcallAt<void*>(rawPtr(mActor), 0xe8, 0x3fc);
        detail::vcallAt<void>(sub, 0x1c, 0x5c, 0u, mField1ec);
    }
    if (detail::readField<u32>(this, 0x240) == 0u) {
        void* sub = detail::vcallAt<void*>(rawPtr(mActor), 0xe8, 0x3fc);
        detail::vcallAt<void>(sub, 0x1c, 0x5c, 2u, mField238);
    }
    if (auto* damage_frame_ptr = rawPtr(mInvalidateIronBallDamageFrame_s);
        damage_frame_ptr != nullptr) {
        botw::abi::call<void>(0x0281ed80u, mField1ec, static_cast<u32>(*damage_frame_ptr));
    }

    botw::GuestLocal<LocalStorage<8>> pmf1;
    detail::writeField<u32>(pmf1.ptr(), 0x00, detail::readGlobal<u32>(0x1013e718u));
    detail::writeField<u32>(pmf1.ptr(), 0x04, detail::readGlobal<u32>(0x1013e71cu));
    botw::abi::call<void>(0x0281ed88u, mField1ec, this, pmf1.ptr());

    botw::GuestLocal<LocalStorage<8>> pmf2;
    detail::writeField<u32>(pmf2.ptr(), 0x00, detail::readGlobal<u32>(0x1013e720u));
    detail::writeField<u32>(pmf2.ptr(), 0x04, detail::readGlobal<u32>(0x1013e724u));
    botw::abi::call<void>(0x0281eda0u, mField1ec, this, pmf2.ptr());

    botw::GuestLocal<sead::SafeString> str1(sead::SafeString::fromGuestAddr(0x1013e940u));
    botw::GuestLocal<sead::SafeString> str2(sead::SafeString::fromGuestAddr(0x1013e938u));
    botw::abi::call<void>(0x02b55ebcu, detail::fieldPtr(this, 0x178), rawPtr(mActor), str1.ptr(),
                          str2.ptr(), detail::globalPtr<u8>(0x10549fecu),
                          detail::readGlobal<f32>(0x1013e910u));

    botw::abi::call<void>(0x0281ececu, this, 0u);
    u8* mgr = botw::abi::call<u8*>(0x02c199c0u, rawPtr(mActor));
    detail::writeField<u32>(mgr, 0x18, detail::readField<u32>(mgr, 0x18) | 8u);
    detail::writeField<s32>(this, 0x250, -1);
}

void PriestBossGiantEnemyRoot::calc_() {
    botw::abi::call<void>(0x02b51878u, rawPtr(mActor));
    initRttiGuard(0x10485ce0u, 0x10485ce4u, 0x1013e894u);

    const auto finishCalc = [this]() {
        botw::abi::call<void>(0x0281ef20u, this);
        botw::abi::call<void>(0x02800598u, this);
        detail::writeField<u8>(rawPtr(mPriestBossDownSideASPlaying_a), 0,
                               botw::abi::call<u8>(0x02b518d0u, rawPtr(mActor)));
    };

    auto* actor = rawPtr(mActor);
    if (actor != nullptr &&
        detail::vcallAt<u32>(actor, 0xe8, 0x0c, detail::globalPtr<u8>(0x10485ce4u)) != 0u &&
        actor != nullptr) {
        u8* sub550 = detail::readPtr<u8>(actor, 0x550);
        const s32 state250 = detail::readField<s32>(this, 0x250);
        if (state250 < 0) {
            u8* sub3fc = detail::vcallAt<u8*>(rawPtr(mActor), 0xe8, 0x3fc);
            initRttiGuard(0x10486254u, 0x10486510u, 0x1013e8b4u);
            if (sub3fc != nullptr &&
                detail::vcallAt<u32>(sub3fc, 0x1c, 0x0c, detail::globalPtr<u8>(0x10486510u)) !=
                    0u &&
                sub3fc != nullptr && detail::vcallAt<u32>(sub3fc, 0x1c, 0x3c) == 5u) {
                botw::GuestLocal<LocalStorage<0x0c>> handle_buf;
                detail::writeField<u8>(handle_buf.ptr(), 0x08, 0u);
                detail::writeField<u8>(handle_buf.ptr(), 0x00, 0u);
                detail::writeField<u32>(handle_buf.ptr(), 0x04, 0u);

                u8* slot = detail::vcallAt<u8*>(sub3fc, 0x1c, 0x12c);
                if (detail::readField<s32>(slot, 0x04) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, handle_buf.ptr(), nullptr);
                } else {
                    void* mgr = detail::readPtr<void>(slot, 0x00);
                    void* lock = botw::abi::call<void*>(0x0378d87cu, mgr);
                    u8* proc =
                        botw::abi::call<u8*>(0x0378d8dcu, detail::readPtr<void>(slot, 0x00),
                                             detail::readField<u32>(slot, 0x04),
                                             static_cast<u32>(detail::readField<u8>(slot, 0x08)));
                    if (proc != nullptr) {
                        initRttiGuard(0x10485cd8u, 0x10485cdcu, 0x1013e77cu);
                        if (detail::vcallAt<u32>(proc, 0xe8, 0x0c,
                                                 detail::globalPtr<u8>(0x10485cdcu)) == 0u) {
                            proc = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, handle_buf.ptr(), proc);
                    }
                    if (lock != nullptr)
                        botw::abi::call<void>(0x030bb69cu, lock);
                }

                if (detail::readField<u32>(handle_buf.ptr(), 0x04) != 0u) {
                    auto* str1 = botw::abi::call<sead::SafeString*>(0x030e0578u, handle_buf.ptr());
                    auto* target_str = detail::globalPtr<sead::SafeString>(0x104e7f50u);
                    if (target_str != nullptr && str1->isEqual(*target_str) && sub550 != nullptr) {
                        detail::writeField<u32>(this, 0x250, detail::readField<u32>(sub550, 0xc0));
                        botw::abi::call<void>(0x02b0cb58u, sub550,
                                              detail::globalPtr<u8>(0x104e7f60u));
                    }
                }
                botw::abi::call<void>(0x031f9d70u, handle_buf.ptr(), 2);
            }
        } else if (sub550 != nullptr) {
            u8* phys = detail::readPtr<u8>(rawPtr(mActor), 0x3a0);
            if (botw::abi::call<u32>(0x03798de0u, rawPtr(mActor)) == 0u) {
                detail::writeField<u32>(sub550, 0xc0, static_cast<u32>(state250));
                detail::writeField<s32>(this, 0x250, -1);
                finishCalc();
                return;
            }
            if (phys != nullptr) {
                const u32 val =
                    botw::abi::call<u32>(0x034c3a18u, phys, detail::globalPtr<u8>(0x104e7f60u));
                if (val != detail::readField<u32>(sub550, 0xc0)) {
                    detail::writeField<u32>(this, 0x250, detail::readField<u32>(sub550, 0xc0));
                    finishCalc();
                    return;
                }
            }
        }
    }

    finishCalc();
}

void PriestBossGiantEnemyRoot::leave_() {
    botw::abi::call<void>(0x02800648u, this);
    botw::abi::call<void>(0x02950880u, rawPtr(mActor));
    auto* dmg1 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    virtualCall<void>(dmg1, 0x1cu, 11u, mField1ec);
    auto* dmg2 = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
    virtualCall<void>(dmg2, 0x1cu, 11u, mField238);
}

void PriestBossGiantEnemyRoot::loadParams_() {
    botw::abi::call<void>(0x0280068cu, this); // uking::ai::PriestBossActorEnemyRoot::loadParams_
    getStaticParam(&mInvalidateIronBallDamageFrame_s, "InvalidateIronBallDamageFrame");
    getAITreeVariable(&mPriestBossDownSideASPlaying_a, "PriestBossDownSideASPlaying");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

BOTW_EXPORT(0x0281e21c, &PriestBossGiantEnemyRoot::construct);
BOTW_EXPORT(0x0281e8d8, &PriestBossGiantEnemyRoot::handleMessage_);
BOTW_EXPORT(0x0281edb8, &PriestBossGiantEnemyRoot::enter_);
BOTW_EXPORT(0x0281f05c, &PriestBossGiantEnemyRoot::calc_);
BOTW_EXPORT(0x0281f404, &PriestBossGiantEnemyRoot::leave_);
BOTW_EXPORT(0x0281f488, &PriestBossGiantEnemyRoot::loadParams_);

BOTW_EXPORT(0x02820890, &aiHandlePendingChildChange);

} // namespace uking::ai
