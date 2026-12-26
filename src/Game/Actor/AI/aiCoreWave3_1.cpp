// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void dtor_AirOctaRoot_024c5dd8(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100c8478u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u, 2u, 0x3u);
        }
        fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        botw::abi::call<void>(0x03159490u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_AnimalTimelineAI_024dea14(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x684u>> local_buf;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) ==
        botw::global_at<u8, 0x10263a00u>()) {
        botw::abi::call<void>(0x03276d64u, self);
        return;
    } else {
        auto* res = virtualCall<void*>(self, 0xcu, 33u);
        botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x24ded28u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x680u) = 0x0u;
        virtualCall<void>(self, 0xcu, 35u, res, local_buf.ptr());
        virtualCall<void>(res, 0x4u, 2u);
        botw::abi::call<void>(0x037b8284u, self, static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)),
                              local_buf.ptr());
        botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x24dedc4u, 0x0u);
        return;
    }
}

void dtor_AppearFromTarget_024df7dc(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x34u) == 0)) {
            fieldAt<be<u32>>(self, 0x44u) = 0x100cba20u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x34u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_AroundEnemyCheckSelect_024e4f24(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x024e4e44u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100cc714u;
    } else {
        phi_2 = 0x100cc70cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_AssassinBossFirstRoot_024f0f78(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1b4u) == 0)) {
            fieldAt<be<u32>>(self, 0x1c4u) = 0x100ce410u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1bcu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x1bcu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x1b4u));
            }
        }
        botw::abi::call<void>(0x024f5db4u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_AssassinBossLastAttack_024f2744(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x024f250cu, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x024f1a28u, self);
        u32 phi_3 = 0u;
        if (res_2 == 0) {
            phi_3 = 0x100ce9f0u;
        } else {
            phi_3 = 0x100ce9e0u;
        }
        botw::abi::call<void>(0x037b8284u, self, phi_3, params);
    } else {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100ce9d0u>("\346\224\273\346\222\203\345\244\261\346\225\227"), params);
    }
    return;
}

void dtor_AssassinBossRootBase_024f5db4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x19cu) == 0)) {
            fieldAt<be<u32>>(self, 0x1acu) = 0x100cf148u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x1a4u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x19cu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x184u) == 0)) {
            fieldAt<be<u32>>(self, 0x194u) = 0x100cf148u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x18cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x18cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x184u),
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x18cu)), 0x1cu)),
                                      0x64u)));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x15cu) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x168u) == 0)) {
                fieldAt<be<u32>>(self, 0x170u) = 0x0u;
                fieldAt<be<u32>>(self, 0x174u) = 0x0u;
                fieldAt<be<u32>>(self, 0x16cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x168u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x15cu));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x138u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x144u) == 0)) {
                fieldAt<be<u32>>(self, 0x14cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x150u) = 0x0u;
                fieldAt<be<u32>>(self, 0x148u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x144u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x138u));
        }
        botw::abi::call<void>(0x025e7324u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_AssassinMiddleRoot_02500818(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100d12a0u;
        if (!(fieldAt<u8>(self, 0x148u) == 0)) {
            botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0x148u));
        }
        if (!(fieldAt<u8>(self, 0x198u) == 0)) {
            botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(self) + 0x198u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x21cu));
        if (!((reinterpret_cast<u8*>(self) + 0x198u) == 0)) {
            botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x1b0u), 0x2u);
        }
        botw::abi::call<void>(0x025e7324u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_AttackGrave_02504de4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x44u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x68u));
            if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
                fieldAt<be<u32>>(self, 0x58u) = 0x0u;
                fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
            fieldAt<be<u32>>(self, 0x34u) = 0x0u;
            fieldAt<be<u32>>(self, 0x38u) = 0x0u;
            fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_BackAttackEnemyBattle_02509394(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
            fieldAt<be<u32>>(self, 0x60u) = 0x100d2884u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x58u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x50u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_BarrelBomb_0250c64c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            if (!((reinterpret_cast<u8*>(self) + 0x4cu) == 0)) {
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x70u));
                if (!((reinterpret_cast<u8*>(self) + 0x58u) == 0)) {
                    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x5cu) = 0xffffffffu;
                    fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
                }
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4cu));
            }
            if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
                fieldAt<be<u32>>(self, 0x34u) = 0x0u;
                fieldAt<be<u32>>(self, 0x38u) = 0x0u;
                fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        }
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_BigCannon_0251238c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100d47e4u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            botw::abi::call<void>(0x034bf948u,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        }
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x60u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_BokoblinArrowBattle_0251a904(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x68u) == 0)) {
            fieldAt<be<u32>>(self, 0x78u) = 0x100d5480u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x68u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_BossBattleRoomRoot_02520c7c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100d6250u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x184u)) == 0)) {
            botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x184u)));
            fieldAt<be<u32>>(self, 0x184u) = 0x0u;
        }
        if (!((reinterpret_cast<u8*>(self) + 0x160u) == 0)) {
            fieldAt<be<u32>>(self, 0x168u) = 0x0u;
            fieldAt<be<u32>>(self, 0x16cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x164u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x160u) = 0xffffffffu;
        }
        if (!((reinterpret_cast<u8*>(self) + 0x104u) == 0)) {
            fieldAt<be<u32>>(self, 0x10cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x110u) = 0x0u;
            fieldAt<be<u32>>(self, 0x108u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x104u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xf8u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_BoxWaterRoot_0252be34(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100d7078u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
            botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
            fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) == 0)) {
            botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
            fieldAt<be<u32>>(self, 0x30u) = 0x0u;
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
            botw::abi::call<void>(
                0x034c4a28u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
            fieldAt<be<u32>>(self, 0x20u) = 0x0u;
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0)) {
            botw::abi::call<void>(
                0x034c4a28u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
            fieldAt<be<u32>>(self, 0x24u) = 0x0u;
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
            botw::abi::call<void>(
                0x034c4a28u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

bool init_BreathEnemyRangeKeepMove_02530044(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x025d7ca0u, self, heap);
    u32 phi_3 = 0u;
    if (res == 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0252fc60u, self, heap);
        phi_3 = res_2;
    }
    return (phi_3 != 0);
}

void dtor_ChildDeviceReflectArrow_0253efe4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100d9f60u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            botw::abi::call<void>(0x034bf948u,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        }
        botw::abi::call<void>(0x0297c644u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_CloseSmallAttack_0254ec94(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x30u) == 0)) {
            fieldAt<be<u32>>(self, 0x40u) = 0x100dcb64u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x30u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_ColGroundHitSelect_0254f4ec(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x02c1b6c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100dcec0u;
    } else {
        phi_2 = 0x100dceb8u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void enter_CountSelect_02557890(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x24u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) + 0x1u);
    u32 phi = 0u;
    if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) + 1)) <=
        static_cast<s32>(
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
        phi = 0x100ddef0u;
    } else {
        phi = 0x100ddee8u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void leave_CreateActor_02558050(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) != 0)) {
        if (fieldAt<u8>(self, 0x34u) == 0) {
            return;
        }
    }
    botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x30u));
    return;
}

void enter_CreateOnFaceSelect_0255a17c(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        phi = 0x100de638u;
    } else {
        phi = 0x100de640u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void enter_DamageAttrSelect_0255ab5c(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0255aa64u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100de994u;
    } else {
        phi_2 = 0x100de98cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_DgnObj_DLC_CogWheel2_0255f854(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100dfb10u;
        fieldAt<be<u32>>(self, 0x34u) = 0x100dfc50u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) == 0)) {
            botw::abi::call<void>(0x03458948u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)));
            fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_DgnObj_DLC_CW_WithEntityBody00_02561460(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100e0110u;
        fieldAt<be<u32>>(self, 0x34u) = 0x100e0250u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) == 0)) {
            botw::abi::call<void>(0x03458948u, static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)));
            fieldAt<be<u32>>(self, 0x60u) = 0x0u;
        }
        botw::abi::call<void>(0x0255f854u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void leave_DoorRoot_0256c580(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        return;
    }
    botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    return;
}

void dtor_DungeonRotateTag3D_025864bc(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100e59b8u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u)) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u)));
            fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_ElectricBall_0258dacc(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            if (!((reinterpret_cast<u8*>(self) + 0x4cu) == 0)) {
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x70u));
                if (!((reinterpret_cast<u8*>(self) + 0x58u) == 0)) {
                    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x5cu) = 0xffffffffu;
                    fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
                }
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4cu));
            }
            if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
                fieldAt<be<u32>>(self, 0x34u) = 0x0u;
                fieldAt<be<u32>>(self, 0x38u) = 0x0u;
                fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        }
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_ElectricCable_0258dc50(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100e75c8u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) == 0)) {
            botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
            fieldAt<be<u32>>(self, 0x48u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_EnemyChemicalPowerSelect_0259ce8c(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(
        0x02b174e8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xffffffffu);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100e8f40u;
    } else {
        phi_2 = 0x100e8f2cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_EnemyHorseRide_025b6338(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0xc8u) == 0)) {
            fieldAt<be<u32>>(self, 0xd8u) = 0x100ec060u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xd0u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0xd0u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0xc8u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0xb4u) == 0)) {
            fieldAt<be<u32>>(self, 0xc4u) = 0x100ec060u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xbcu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0xbcu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0xb4u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0xa0u) == 0)) {
            fieldAt<be<u32>>(self, 0xb0u) = 0x100ec060u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xa8u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0xa8u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0xa0u),
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0xa8u)), 0x1cu)));
            }
        }
        botw::abi::call<void>(0x032dd7a4u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_EnemyLifted_025b8b08(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
            fieldAt<be<u32>>(self, 0x3cu) = 0x100ec49cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x2cu));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_EnemyNormal_025c21d0(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100edd98u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
            botw::abi::call<void>(0x0378da14u,
                                  (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x48u));
            botw::abi::call<void>(0x0308e6d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x298u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x274u));
        if (!((reinterpret_cast<u8*>(self) + 0x20cu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x230u));
            if (!((reinterpret_cast<u8*>(self) + 0x218u) == 0)) {
                fieldAt<be<u32>>(self, 0x220u) = 0x0u;
                fieldAt<be<u32>>(self, 0x224u) = 0x0u;
                fieldAt<be<u32>>(self, 0x21cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x218u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20cu));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x1b8u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1dcu));
            if (!((reinterpret_cast<u8*>(self) + 0x1c4u) == 0)) {
                fieldAt<be<u32>>(self, 0x1ccu) = 0x0u;
                fieldAt<be<u32>>(self, 0x1d0u) = 0x0u;
                fieldAt<be<u32>>(self, 0x1c8u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x1c4u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1b8u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x148u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x178u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x16cu));
            if (!((reinterpret_cast<u8*>(self) + 0x154u) == 0)) {
                fieldAt<be<u32>>(self, 0x15cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x160u) = 0x0u;
                fieldAt<be<u32>>(self, 0x158u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x154u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x148u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xf0u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x120u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x114u));
            if (!((reinterpret_cast<u8*>(self) + 0xfcu) == 0)) {
                fieldAt<be<u32>>(self, 0x104u) = 0x0u;
                fieldAt<be<u32>>(self, 0x108u) = 0x0u;
                fieldAt<be<u32>>(self, 0x100u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xfcu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xf0u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xacu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc8u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xbcu));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_EnemyPermitAttackSelect_025d3700(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x025d35f8u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100ef1fcu;
    } else {
        phi_2 = 0x100ef1ecu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_EnemyPursuingArrowBattle_025d3db8(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x68u) == 0)) {
            fieldAt<be<u32>>(self, 0x78u) = 0x100ef388u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x68u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_EnemyReturnSelect_025e292c(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e2c1cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0bc0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    const u32 res = botw::abi::call<u32>(0x025e2874u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100f0bacu;
    } else {
        phi_2 = 0x100f0bb4u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e2cb8u, 0x0u);
    return;
}

void dtor_EnemyRoot_025e7324(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100f16f0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
            fieldAt<be<u32>>(self, 0x20u) = 0x0u;
        }
        botw::abi::call<void>(0x02b25b68u, (reinterpret_cast<u8*>(self) + 0x124u), 0x2u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x110u));
        if (!((reinterpret_cast<u8*>(self) + 0xa4u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc0u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb4u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x84u) == 0)) {
            fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x90u) = 0x0u;
            fieldAt<be<u32>>(self, 0x88u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x84u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x78u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void leave_EnemyTimelineAI_025fa15c(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x03277200u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u);
    }
    return;
}

void enter_EnterFromResetSelect_026042f8(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
            0xacu))) == 5) {
        phi = 0x100f4bb4u;
    } else {
        phi = 0x100f4bbcu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void enter_EscapeFromTargetFront_02606a5c(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<f32>>(self, 0x30u) = 0.0f;
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x260739cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f5544u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f553cu;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f5550u>("\345\233\236\350\273\242\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2607438u, 0x0u);
    return;
}

void enter_EscapeOppositeToTargetInWater_02607c28(ksys::act::ai::Ai* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(self, 0x44u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(self, 0x48u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(self, 0x40u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    virtualCall<void>(self, 0xcu, 33u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26084acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f58a0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x34u), local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f5890u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f5888u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2608548u, 0x0u);
    return;
}

void enter_ExplodeCheck_0260a6e4(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0260a644u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100f6138u;
    } else {
        phi_2 = 0x100f6130u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_FixableLiftable_02614c9c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            if (!((reinterpret_cast<u8*>(self) + 0x4cu) == 0)) {
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x70u));
                if (!((reinterpret_cast<u8*>(self) + 0x58u) == 0)) {
                    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x5cu) = 0xffffffffu;
                    fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
                }
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4cu));
            }
            if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
                fieldAt<be<u32>>(self, 0x34u) = 0x0u;
                fieldAt<be<u32>>(self, 0x38u) = 0x0u;
                fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        }
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

bool handleMessage_ForestGiantRoot_02626a98(ksys::act::ai::Ai* self, const ksys::Message* message) {
    const u32 res =
        botw::abi::call<u32>(0x02b30334u, (reinterpret_cast<u8*>(self) + 0x15cu), message);
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x1u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x025e85f0u, self, message);
        phi_3 = res_2;
    }
    return (phi_3 != 0);
}

void enter_GameDataFlagSelector_0262bf78(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) ==
        botw::global_at<u8, 0x10263a00u>()) {
        phi = 0x0u;
    } else {
        botw::abi::call<void>(
            0x0320fa14u,
            static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(botw::global_at<gptr<void>, 0x1046d5b0u>()), 0x710u)),
                                 0x0u)),
            local_buf.ptr(), (reinterpret_cast<u8*>(self) + 0x24u),
            fieldAt<u8>(rawPtr(botw::global_at<gptr<void>, 0x1046d5b0u>()), 0x714u), 0x1u);
        phi = fieldAt<u8>(local_buf.ptr(), 0x0u);
    }
    u32 phi_2 = 0u;
    if (phi == 0) {
        phi_2 = 0x100fb338u;
    } else {
        phi_2 = 0x100fb340u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, 0x0u);
    return;
}

void dtor_GanonFlameBall_0263e390(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100fddf0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0)) {
            if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0)) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                        0x3a0u)) == 0)) {
                    botw::abi::call<void>(0x034bf948u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
                }
            }
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xf8u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xecu));
        if (!((reinterpret_cast<u8*>(self) + 0x98u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb0u));
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_GearRangeSelect_0264c85c(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0264c7c8u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100ff90cu;
    } else {
        phi_2 = 0x100ff8fcu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void leave_GerudoHeroSoulGiftRoot_0264dd54(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026a82acu, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0x0u);
    return;
}

void leave_GiantEarthReleaseAttack_02652c84(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0258d14cu, self);
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u) = -1.0f;
    return;
}

void enter_GolemPartsSelect_0265dfec(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(
        0x0398863cu, (reinterpret_cast<u8*>(self) + 0x34u),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
        (reinterpret_cast<u8*>(self) + 0x28u));
    botw::abi::call<void>(
        0x0398863cu, (reinterpret_cast<u8*>(self) + 0x54u),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
        (reinterpret_cast<u8*>(self) + 0x20u));
    const u32 res = botw::abi::call<u32>(0x0265ded4u, self);
    const u32 res_2 = botw::abi::call<u32>(0x0265df60u, self);
    if (res == 0) {
        u32 phi_3 = 0u;
        if (res_2 == 0) {
            phi_3 = 0x10102d10u;
        } else {
            phi_3 = 0x10102d2cu;
        }
        botw::abi::call<void>(0x037b8284u, self, phi_3, params);
    } else {
        if (res_2 == 0) {
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x10102d1cu>("\345\267\246\350\205\225\343\201\256\343\201\277"), params);
        } else {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x10102d04u>("\344\270\241\350\205\225\346\234\211"),
                                  params);
        }
    }
    return;
}

void dtor_GolemRoot_02660a3c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101034a0u;
        botw::abi::call<void>(0x026608a4u, self);
        if (!((reinterpret_cast<u8*>(self) + 0x220u) == 0)) {
            fieldAt<be<u32>>(self, 0x230u) = 0x10103300u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x228u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x228u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x220u));
            }
        }
        botw::abi::call<void>(0x026625b8u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_GolemSleepNormal_02664a34(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x40u) == 0)) {
            fieldAt<be<u32>>(self, 0x50u) = 0x10103c14u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x40u));
            }
        }
        botw::abi::call<void>(0x028e7f84u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_GroundAngleSelect_02670070(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0266ffacu, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10105514u;
    } else {
        phi_2 = 0x1010550cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_GrudgeEyeball_02670b7c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x24u) == 0)) {
            fieldAt<be<u32>>(self, 0x34u) = 0x1010581cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x24u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_GuardianBeam_02675964(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        botw::abi::call<void>(0x031979fcu, res, 0x0u, 0x3u, 0x0u, 0x1u, 0x0u);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0)) {
        botw::abi::call<void>(0x034c1460u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0)) {
        botw::abi::call<void>(0x03486cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0x1u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x4u;
        botw::abi::call<void>(0x034878b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)),
                              local_buf.ptr());
        botw::abi::call<void>(0x03485e4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
        botw::abi::call<void>(0x03486cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)),
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0x1u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x24u;
        botw::abi::call<void>(0x034878b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        botw::abi::call<void>(0x03485e4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    }
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x2676198u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10106734u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1010673cu>("\347\235\200\345\274\276\345\211\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x2676234u, 0x0u);
    return;
}

void dtor_GuardianBeamAttack_02676640(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10106b14u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x14u, 2u, 0x3u);
            fieldAt<be<u32>>(self, 0x48u) = 0x0u;
        }
        botw::abi::call<void>(0x0267ac0cu, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_GuardianChase_02679514(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02674a80u);
    const u32 res = botw::abi::call<u32>(0x02674e78u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10106e68u;
    } else {
        phi_2 = 0x10106e60u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, 0x0u);
    return;
}

void dtor_GuardianMini2ndBattleAttack_0267d034(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101080c4u;
        botw::abi::call<void>(0x0267cef4u, self);
        if (!((reinterpret_cast<u8*>(self) + 0x6cu) == 0)) {
            fieldAt<be<u32>>(self, 0x7cu) = 0x10107f30u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x6cu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x54u) == 0)) {
            fieldAt<be<u32>>(self, 0x64u) = 0x10107f30u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x54u));
            }
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_GuardianMiniBlownOff_026882c8(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1010963cu;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0xcu, 0u, 0x3u);
            fieldAt<be<u32>>(self, 0x28u) = 0x0u;
        }
        if (!((reinterpret_cast<u8*>(self) + 0x38u) == 0)) {
            fieldAt<be<u32>>(self, 0x40u) = 0x0u;
            fieldAt<be<u32>>(self, 0x44u) = 0x0u;
            fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_GuardianMiniChangeWeapon_02688cb4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10109904u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xcu, 0u, 0x3u);
            fieldAt<be<u32>>(self, 0x54u) = 0x0u;
        }
        if (!((reinterpret_cast<u8*>(self) + 0x64u) == 0)) {
            fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x70u) = 0x0u;
            fieldAt<be<u32>>(self, 0x68u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x64u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x58u));
        if (!((reinterpret_cast<u8*>(self) + 0x40u) == 0)) {
            fieldAt<be<u32>>(self, 0x50u) = 0x10109780u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x40u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_GuardianMiniFinalBattle_0268a0e4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x94u) == 0)) {
            fieldAt<be<u32>>(self, 0xa4u) = 0x10109a44u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x9cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x94u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x7cu) == 0)) {
            fieldAt<be<u32>>(self, 0x8cu) = 0x10109a44u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x7cu));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_GuardianMiniGuardSelect_0268cdc0(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0268cb2cu, self);
    if (res == 0x1u) {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x1010a2c8u>("\345\267\246\350\205\225\343\202\254\343\203\274\343\203\211"),
            params);
    } else {
        u32 phi_2 = 0u;
        if (res == 0x2u) {
            phi_2 = 0x1010a2d8u;
        } else {
            botw::abi::call<void>(0x0268cd14u, self);
            phi_2 = 0x1010a2b8u;
        }
        botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    }
    return;
}

void enter_GuardianMiniTransformSelect_0269f7b0(ksys::act::ai::Ai* self,
                                                ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        phi = 0x1010c358u;
    } else {
        phi = 0x1010c34cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void dtor_GuideBeamAttackEnemyBattle_026a4a38(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x12cu) == 0)) {
            fieldAt<be<u32>>(self, 0x13cu) = 0x1010d110u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x134u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x134u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x12cu));
            }
        }
        botw::abi::call<void>(0x02b12214u, (reinterpret_cast<u8*>(self) + 0x88u), 0x2u);
        botw::abi::call<void>(0x0252dfa4u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_HangedLamp_026a644c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x20u) == 0)) {
            fieldAt<be<u32>>(self, 0x30u) = 0x1010d638u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x20u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void leave_HangedLamp_026a65fc(ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0) {
        return;
    }
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x20u));
    return;
}

void enter_HasPreActorSelect_026a6ae0(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        phi = 0x1010d84cu;
    } else {
        phi = 0x1010d85cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void leave_HeroSoulGiftRoot_026a82ac(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) == 0) {
        return;
    }
    fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x26u) =
        static_cast<u16>(
            (static_cast<u16>(fieldAt<be<u16>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                 0x26u)) &
             0xfffffffeu));
    return;
}

void dtor_HiddenKorokRoot_026a8ecc(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1010e378u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) == 0)) {
            botw::abi::call<void>(0x034ceb00u, static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)));
            fieldAt<be<u32>>(self, 0x40u) = 0x0u;
        }
        botw::abi::call<void>(0x02b565bcu, (reinterpret_cast<u8*>(self) + 0x58u), 0x2u);
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void leave_HiddenKorokRoot_026aa600(ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(self, 0x46u) == 0) {
        return;
    }
    fieldAt<u8>(self, 0x46u) = static_cast<u8>(0x0u);
    return;
}

void enter_HorseRideEnemyNormal_026c59f0(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025c2408u, self);
    fieldAt<be<u32>>(self, 0x290u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x54u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f9b4u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2a4u)), 0x0u)));
    }
    return;
}

void dtor_HorseRideMoveTo_026c63dc(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x58u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x64u) == 0)) {
                fieldAt<be<u32>>(self, 0x6cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x70u) = 0x0u;
                fieldAt<be<u32>>(self, 0x68u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x64u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x58u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x34u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x40u) == 0)) {
                fieldAt<be<u32>>(self, 0x48u) = 0x0u;
                fieldAt<be<u32>>(self, 0x4cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x44u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x40u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x34u));
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_HorseRideTurn_026c8e3c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x4cu) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x58u) == 0)) {
                fieldAt<be<u32>>(self, 0x60u) = 0x0u;
                fieldAt<be<u32>>(self, 0x64u) = 0x0u;
                fieldAt<be<u32>>(self, 0x5cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4cu));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x28u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x34u) == 0)) {
                fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x40u) = 0x0u;
                fieldAt<be<u32>>(self, 0x38u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_IAIAttack_026ca048(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x026c9ef0u, self, local_buf.ptr());
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u) == 0) {
        virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
        return;
    } else {
        const u32 res = virtualCall<u32>(self, 0xcu, 35u, local_buf.ptr());
        if (res == 0) {
            virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
            return;
        } else {
            virtualCall<void>(self, 0xcu, 34u, local_buf.ptr());
            return;
        }
    }
}

void dtor_IncredibleAction_026d03bc(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        if (!((reinterpret_cast<u8*>(self) + 0x30u) == 0)) {
            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x30u), 0x10u) = 0x101130f0u;
            if (!(static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x30u), 0x8u)) ==
                  0)) {
                virtualCall<void>(
                    rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(self) + 0x30u), 0x8u)), 0x1cu,
                    11u, (reinterpret_cast<u8*>(self) + 0x30u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_InvincibleHiddenOctarock_026d5620(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x20u) == 0)) {
            fieldAt<be<u32>>(self, 0x30u) = 0x1011420cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x20u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_InvincibleNearTargetBase_026d6600(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x34u) == 0)) {
            fieldAt<be<u32>>(self, 0x44u) = 0x10114594u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x34u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_IsPlacementAreaEnemy_026d89d8(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const u32 res =
        botw::abi::call<u32>(0x026d88f0u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10114d80u;
    } else {
        phi_2 = 0x10114d78u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, 0x0u);
    return;
}

void dtor_KeeseNormal_026e1050(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x324u));
        if (!((reinterpret_cast<u8*>(self) + 0x30cu) == 0)) {
            fieldAt<be<u32>>(self, 0x31cu) = 0x10116304u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x314u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x314u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x30cu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x2acu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2d0u));
            if (!((reinterpret_cast<u8*>(self) + 0x2b8u) == 0)) {
                fieldAt<be<u32>>(self, 0x2b8u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x2c4u) = 0x0u;
                fieldAt<be<u32>>(self, 0x2bcu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x2c0u) = 0x0u;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2acu));
        }
        botw::abi::call<void>(0x025c21d0u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_KokkoRoot_026e708c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x174u) == 0)) {
            fieldAt<be<u32>>(self, 0x184u) = 0x101175f8u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x17cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x17cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x174u));
            }
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x15cu));
        botw::abi::call<void>(0x027fb01cu, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_KorokStoneLift_026f02ec(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            if (!((reinterpret_cast<u8*>(self) + 0x4cu) == 0)) {
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x70u));
                if (!((reinterpret_cast<u8*>(self) + 0x58u) == 0)) {
                    fieldAt<be<u32>>(self, 0x60u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x64u) = 0x0u;
                    fieldAt<be<u32>>(self, 0x5cu) = 0xffffffffu;
                    fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
                }
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4cu));
            }
            if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
                fieldAt<be<u32>>(self, 0x34u) = 0x0u;
                fieldAt<be<u32>>(self, 0x38u) = 0x0u;
                fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        }
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_LandingChemicalBall_027141a4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1011b920u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) == 0)) {
            botw::abi::call<void>(0x0378a374u, static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)),
                                  0x0u);
            fieldAt<be<u32>>(self, 0x44u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void leave_LastBossWeaponAttackRoot_027280d4(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        return;
    }
    botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    return;
}

void enter_LifeChangeDemoCaller_0272c6c0(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    if (!(fieldAt<u8>(self, 0x1b4u) != 0)) {
        botw::abi::call<void>(0x02b27414u, (reinterpret_cast<u8*>(self) + 0x3cu));
    }
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x1u;
    } else {
        phi_2 = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    }
    fieldAt<be<u32>>(self, 0x1b0u) = phi_2;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011f0d0u>("\350\241\214\345\213\225"),
                          params);
    return;
}

void dtor_LineCheckTag_0272f74c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1011f8e8u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
            botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
            fieldAt<be<u32>>(self, 0x20u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_LumberjackFallenTree_02732684(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10120544u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x80u)), 0x10u, 3u);
        }
        botw::abi::call<void>(0x0273264cu, self);
        if (!((reinterpret_cast<u8*>(self) + 0x10cu) == 0)) {
            fieldAt<be<u32>>(self, 0x190u) = 0x10120310u;
            botw::abi::call<void>(0x03177798u, (reinterpret_cast<u8*>(self) + 0x10cu));
            botw::abi::call<void>(0x03176280u, (reinterpret_cast<u8*>(self) + 0x11cu), 0x2u);
        }
        if (!((reinterpret_cast<u8*>(self) + 0x84u) == 0)) {
            fieldAt<be<u32>>(self, 0x108u) = 0x10120310u;
            botw::abi::call<void>(0x03177798u, (reinterpret_cast<u8*>(self) + 0x84u));
            botw::abi::call<void>(0x03176280u, (reinterpret_cast<u8*>(self) + 0x94u), 0x2u);
        }
        if (!((reinterpret_cast<u8*>(self) + 0x38u) == 0)) {
            fieldAt<be<u32>>(self, 0x48u) = 0x101202b8u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x38u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x20u) == 0)) {
            fieldAt<be<u32>>(self, 0x30u) = 0x101202b8u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x20u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_LumberjackTree_02734b08(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10120a28u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
            virtualCall<void>(
                rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x1fcu, 0u, 0x3u,
                static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x1fcu)),
                    0xcu)));
            fieldAt<be<u32>>(self, 0x20u) = 0x0u;
        }
        botw::abi::call<void>(0x031b078cu,
                              (static_cast<u32>(botw::global_at<be<u32>, 0x1047c210u>()) + 0x71ccu),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1f8u)) == 0)) {
            botw::abi::call<void>(0x03458948u, static_cast<u32>(fieldAt<be<u32>>(self, 0x1f8u)));
            fieldAt<be<u32>>(self, 0x1f8u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xe4u));
        if (!((reinterpret_cast<u8*>(self) + 0xa0u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc4u));
            if (!((reinterpret_cast<u8*>(self) + 0xacu) == 0)) {
                fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
                fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
                fieldAt<be<u32>>(self, 0xb0u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa0u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x5cu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x80u));
            if (!((reinterpret_cast<u8*>(self) + 0x68u) == 0)) {
                fieldAt<be<u32>>(self, 0x70u) = 0x0u;
                fieldAt<be<u32>>(self, 0x74u) = 0x0u;
                fieldAt<be<u32>>(self, 0x6cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x68u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x5cu));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x24u) == 0)) {
            fieldAt<be<u32>>(self, 0x34u) = 0x1012076cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x24u),
                                  (reinterpret_cast<u8*>(self) + 0x24u), rodataStr<0x1012076cu>(""),
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x1cu)));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

BOTW_EXPORT(0x024c5dd8, &dtor_AirOctaRoot_024c5dd8);
BOTW_EXPORT(0x024dea14, &enter_AnimalTimelineAI_024dea14);
BOTW_EXPORT(0x024df7dc, &dtor_AppearFromTarget_024df7dc);
BOTW_EXPORT(0x024e4f24, &enter_AroundEnemyCheckSelect_024e4f24);
BOTW_EXPORT(0x024f0f78, &dtor_AssassinBossFirstRoot_024f0f78);
BOTW_EXPORT(0x024f2744, &enter_AssassinBossLastAttack_024f2744);
BOTW_EXPORT(0x024f5db4, &dtor_AssassinBossRootBase_024f5db4);
BOTW_EXPORT(0x02500818, &dtor_AssassinMiddleRoot_02500818);
BOTW_EXPORT(0x02504de4, &dtor_AttackGrave_02504de4);
BOTW_EXPORT(0x02509394, &dtor_BackAttackEnemyBattle_02509394);
BOTW_EXPORT(0x0250c64c, &dtor_BarrelBomb_0250c64c);
BOTW_EXPORT(0x0251238c, &dtor_BigCannon_0251238c);
BOTW_EXPORT(0x0251a904, &dtor_BokoblinArrowBattle_0251a904);
BOTW_EXPORT(0x02520c7c, &dtor_BossBattleRoomRoot_02520c7c);
BOTW_EXPORT(0x0252be34, &dtor_BoxWaterRoot_0252be34);
BOTW_EXPORT(0x02530044, &init_BreathEnemyRangeKeepMove_02530044);
BOTW_EXPORT(0x0253efe4, &dtor_ChildDeviceReflectArrow_0253efe4);
BOTW_EXPORT(0x0254ec94, &dtor_CloseSmallAttack_0254ec94);
BOTW_EXPORT(0x0254f4ec, &enter_ColGroundHitSelect_0254f4ec);
BOTW_EXPORT(0x02557890, &enter_CountSelect_02557890);
BOTW_EXPORT(0x02558050, &leave_CreateActor_02558050);
BOTW_EXPORT(0x0255a17c, &enter_CreateOnFaceSelect_0255a17c);
BOTW_EXPORT(0x0255ab5c, &enter_DamageAttrSelect_0255ab5c);
BOTW_EXPORT(0x0255f854, &dtor_DgnObj_DLC_CogWheel2_0255f854);
BOTW_EXPORT(0x02561460, &dtor_DgnObj_DLC_CW_WithEntityBody00_02561460);
BOTW_EXPORT(0x0256c580, &leave_DoorRoot_0256c580);
BOTW_EXPORT(0x025864bc, &dtor_DungeonRotateTag3D_025864bc);
BOTW_EXPORT(0x0258dacc, &dtor_ElectricBall_0258dacc);
BOTW_EXPORT(0x0258dc50, &dtor_ElectricCable_0258dc50);
BOTW_EXPORT(0x0259ce8c, &enter_EnemyChemicalPowerSelect_0259ce8c);
BOTW_EXPORT(0x025b6338, &dtor_EnemyHorseRide_025b6338);
BOTW_EXPORT(0x025b8b08, &dtor_EnemyLifted_025b8b08);
BOTW_EXPORT(0x025c21d0, &dtor_EnemyNormal_025c21d0);
BOTW_EXPORT(0x025d3700, &enter_EnemyPermitAttackSelect_025d3700);
BOTW_EXPORT(0x025d3db8, &dtor_EnemyPursuingArrowBattle_025d3db8);
BOTW_EXPORT(0x025e292c, &enter_EnemyReturnSelect_025e292c);
BOTW_EXPORT(0x025e7324, &dtor_EnemyRoot_025e7324);
BOTW_EXPORT(0x025fa15c, &leave_EnemyTimelineAI_025fa15c);
BOTW_EXPORT(0x026042f8, &enter_EnterFromResetSelect_026042f8);
BOTW_EXPORT(0x02606a5c, &enter_EscapeFromTargetFront_02606a5c);
BOTW_EXPORT(0x02607c28, &enter_EscapeOppositeToTargetInWater_02607c28);
BOTW_EXPORT(0x0260a6e4, &enter_ExplodeCheck_0260a6e4);
BOTW_EXPORT(0x02614c9c, &dtor_FixableLiftable_02614c9c);
BOTW_EXPORT(0x02626a98, &handleMessage_ForestGiantRoot_02626a98);
BOTW_EXPORT(0x0262bf78, &enter_GameDataFlagSelector_0262bf78);
BOTW_EXPORT(0x0263e390, &dtor_GanonFlameBall_0263e390);
BOTW_EXPORT(0x0264c85c, &enter_GearRangeSelect_0264c85c);
BOTW_EXPORT(0x0264dd54, &leave_GerudoHeroSoulGiftRoot_0264dd54);
BOTW_EXPORT(0x02652c84, &leave_GiantEarthReleaseAttack_02652c84);
BOTW_EXPORT(0x0265dfec, &enter_GolemPartsSelect_0265dfec);
BOTW_EXPORT(0x02660a3c, &dtor_GolemRoot_02660a3c);
BOTW_EXPORT(0x02664a34, &dtor_GolemSleepNormal_02664a34);
BOTW_EXPORT(0x02670070, &enter_GroundAngleSelect_02670070);
BOTW_EXPORT(0x02670b7c, &dtor_GrudgeEyeball_02670b7c);
BOTW_EXPORT(0x02675964, &enter_GuardianBeam_02675964);
BOTW_EXPORT(0x02676640, &dtor_GuardianBeamAttack_02676640);
BOTW_EXPORT(0x02679514, &enter_GuardianChase_02679514);
BOTW_EXPORT(0x0267d034, &dtor_GuardianMini2ndBattleAttack_0267d034);
BOTW_EXPORT(0x026882c8, &dtor_GuardianMiniBlownOff_026882c8);
BOTW_EXPORT(0x02688cb4, &dtor_GuardianMiniChangeWeapon_02688cb4);
BOTW_EXPORT(0x0268a0e4, &dtor_GuardianMiniFinalBattle_0268a0e4);
BOTW_EXPORT(0x0268cdc0, &enter_GuardianMiniGuardSelect_0268cdc0);
BOTW_EXPORT(0x0269f7b0, &enter_GuardianMiniTransformSelect_0269f7b0);
BOTW_EXPORT(0x026a4a38, &dtor_GuideBeamAttackEnemyBattle_026a4a38);
BOTW_EXPORT(0x026a644c, &dtor_HangedLamp_026a644c);
BOTW_EXPORT(0x026a65fc, &leave_HangedLamp_026a65fc);
BOTW_EXPORT(0x026a6ae0, &enter_HasPreActorSelect_026a6ae0);
BOTW_EXPORT(0x026a82ac, &leave_HeroSoulGiftRoot_026a82ac);
BOTW_EXPORT(0x026a8ecc, &dtor_HiddenKorokRoot_026a8ecc);
BOTW_EXPORT(0x026aa600, &leave_HiddenKorokRoot_026aa600);
BOTW_EXPORT(0x026c59f0, &enter_HorseRideEnemyNormal_026c59f0);
BOTW_EXPORT(0x026c63dc, &dtor_HorseRideMoveTo_026c63dc);
BOTW_EXPORT(0x026c8e3c, &dtor_HorseRideTurn_026c8e3c);
BOTW_EXPORT(0x026ca048, &enter_IAIAttack_026ca048);
BOTW_EXPORT(0x026d03bc, &dtor_IncredibleAction_026d03bc);
BOTW_EXPORT(0x026d5620, &dtor_InvincibleHiddenOctarock_026d5620);
BOTW_EXPORT(0x026d6600, &dtor_InvincibleNearTargetBase_026d6600);
BOTW_EXPORT(0x026d89d8, &enter_IsPlacementAreaEnemy_026d89d8);
BOTW_EXPORT(0x026e1050, &dtor_KeeseNormal_026e1050);
BOTW_EXPORT(0x026e708c, &dtor_KokkoRoot_026e708c);
BOTW_EXPORT(0x026f02ec, &dtor_KorokStoneLift_026f02ec);
BOTW_EXPORT(0x027141a4, &dtor_LandingChemicalBall_027141a4);
BOTW_EXPORT(0x027280d4, &leave_LastBossWeaponAttackRoot_027280d4);
BOTW_EXPORT(0x0272c6c0, &enter_LifeChangeDemoCaller_0272c6c0);
BOTW_EXPORT(0x0272f74c, &dtor_LineCheckTag_0272f74c);
BOTW_EXPORT(0x02732684, &dtor_LumberjackFallenTree_02732684);
BOTW_EXPORT(0x02734b08, &dtor_LumberjackTree_02734b08);

} // namespace uking::ai
