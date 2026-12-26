// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void calc_LynelRepeatAttack_0274d1e0(ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(self, 0x28u) != 0)
        return;
    const u32 res = botw::abi::call<u32>(0x0274d12cu, self);
    if (res == 0) {
        auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_3 = virtualCall<u32>(res_2, 0xcu, 4u);
        if (res_3 != 0)
            return;
        const u32 res_4 = virtualCall<u32>(res_2, 0xcu, 3u);
        if (res_4 != 0)
            return;
        const u32 res_5 = virtualCall<u32>(res_2, 0xcu, 5u);
        if (res_5 == 0)
            return;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu))) >
            static_cast<s32>((
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                -1)))
            return;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu))) <
            static_cast<s32>((
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                -1))) {
            botw::abi::call<void>(0x0274d1c4u, self, 0x0u);
            return;
        } else {
            botw::abi::call<void>(0x0274d1a8u, self, 0x0u);
            return;
        }
    } else {
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x1u);
        return;
    }
}

void dtor_MagneShaftRoot_02758da8(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10125558u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) == 0)) {
            botw::abi::call<void>(0x03458948u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)));
            fieldAt<be<u32>>(self, 0x64u) = 0x0u;
        }
        botw::abi::call<void>(0x02759464u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_MagneSliderBlockRootThunder_02759b94(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101259f0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) == 0)) {
            botw::abi::call<void>(0x03458948u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)));
            fieldAt<be<u32>>(self, 0x64u) = 0x0u;
        }
        botw::abi::call<void>(0x02759464u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_MimicCliffStopEnemyNormal_0276406c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x144u) == 0)) {
            fieldAt<be<u32>>(self, 0x154u) = 0x10127a80u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x14cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x14cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x144u));
            }
        }
        botw::abi::call<void>(0x0254bf30u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_MimicFlagSelect_027675a8(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        phi = 0x10128340u;
    } else {
        phi = 0x10128338u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void dtor_MiniGolemLifted_02767fd4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x44u) == 0)) {
            fieldAt<be<u32>>(self, 0x54u) = 0x10128620u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x44u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
            fieldAt<be<u32>>(self, 0x3cu) = 0x10128620u;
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

void dtor_MoriblinSpearBattle_0276c638(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
            fieldAt<be<u32>>(self, 0x60u) = 0x10129260u;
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

void dtor_MoriblinUnarmedBattle_0276f6b0(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
            fieldAt<be<u32>>(self, 0x60u) = 0x10129798u;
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

bool handleMessage_NewMannequinRoot_02787924(ksys::act::ai::Ai* self,
                                             const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012c654u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 phi_3 = 0u;
    if (res == 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02957474u, message, (reinterpret_cast<u8*>(self) + 0x28u),
                                 static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        phi_3 = res_2;
    }
    return (phi_3 != 0);
}

void enter_NormalHumanEquipableShield_0278866c(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x027885dcu, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x1012ca44u;
    } else {
        phi_2 = 0x1012ca34u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_NPCArtistRoot_0278ba5c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1012d120u;
        botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(self) + 0x1a8u));
        if (!((reinterpret_cast<u8*>(self) + 0x1a8u) == 0)) {
            botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x1c0u), 0x2u);
        }
        botw::abi::call<void>(0x027b8364u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void leave_NPCAttack_0278e928(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) == 0) {
        return;
    }
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u)) &
         0xfffff7ffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u)) &
         0xffffefffu);
    return;
}

void helper_onPreDeleteNPCClerkRoot_02796340(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027bdd60u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x310u)) == 0)) {
        botw::abi::call<void>(0x02b27174u, (reinterpret_cast<u8*>(self) + 0x1a4u));
    }
    return;
}

void helper_onPreDeleteNPCTravel_027d0054(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) == 0)) {
        if (!(static_cast<const void*>(
                  rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x53cu))) !=
              static_cast<const void*>((reinterpret_cast<u8*>(self) + 0x19cu)))) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x53cu) = 0x0u;
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xccu)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xccu)), 0x0u)) ==
              0)) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xc0u)) !=
                  static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0xccu)), 0x0u)),
                      0x0u)))) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)) !=
                      static_cast<u32>(
                          fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0xccu)), 0x0u)),
                                           0x4u)))) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8000076u;
                    botw::abi::call<void>(
                        0x03799f3cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                        (reinterpret_cast<u8*>(self) + 0xc0u), local_buf.ptr(), 0x0u, 0x1u);
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) == 0)) {
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u) =
                            (static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u)) &
                             0xfffbffffu);
                    }
                }
            }
        }
    }
    return;
}

void helper_onPreDeleteNPCTravelerRoot_027d1130(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b42014u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02b42140u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x027bdd60u, self);
    return;
}

void dtor_OctarockOptionRoot_027da754(ksys::act::ai::Ai* self, u32 delete_flags) {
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

void leave_OctarockOptionRoot_027dabdc(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) == 0) {
        return;
    }
    botw::abi::call<void>(0x034c0e98u, static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
    return;
}

void enter_OnEnterEventModeSelect_027e3e00(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x031f6a5cu);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10135b48u;
    } else {
        phi_2 = 0x10135b3cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void enter_PartsNoticeSelect_027e6020(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x027e5e50u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10136490u;
    } else {
        phi_2 = 0x101364a0u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void enter_PartsSleepSelect_027e6820(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x027e665cu, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10136684u;
    } else {
        phi_2 = 0x10136678u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_PillarCrack_027e7ed4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x20u) == 0)) {
            fieldAt<be<u32>>(self, 0x30u) = 0x10136bbcu;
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

void dtor_PlayASSwitch_027e8e38(ksys::act::ai::Ai* self, u32 delete_flags) {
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

void dtor_PreyNormal_027f0bf0(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x1fcu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x220u));
            if (!((reinterpret_cast<u8*>(self) + 0x208u) == 0)) {
                fieldAt<be<u32>>(self, 0x210u) = 0x0u;
                fieldAt<be<u32>>(self, 0x214u) = 0x0u;
                fieldAt<be<u32>>(self, 0x20cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x208u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1fcu));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1d4u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x19cu));
        if (!((reinterpret_cast<u8*>(self) + 0x168u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x18cu));
            if (!((reinterpret_cast<u8*>(self) + 0x174u) == 0)) {
                fieldAt<be<u32>>(self, 0x17cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x180u) = 0x0u;
                fieldAt<be<u32>>(self, 0x178u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x174u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x168u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x158u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xfcu));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_PreyRoot_027fb01c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0xb4u) == 0)) {
            fieldAt<be<u32>>(self, 0xb4u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0xc0u) = 0x0u;
            fieldAt<be<u32>>(self, 0xb8u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa8u));
        if (!((reinterpret_cast<u8*>(self) + 0x90u) == 0)) {
            fieldAt<be<u32>>(self, 0xa0u) = 0x1013979cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x98u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x90u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x7cu) == 0)) {
            fieldAt<be<u32>>(self, 0x8cu) = 0x1013979cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x84u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x84u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x7cu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x68u) == 0)) {
            fieldAt<be<u32>>(self, 0x78u) = 0x1013979cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x68u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
            fieldAt<be<u32>>(self, 0x60u) = 0x1013979cu;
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

void dtor_PriestBossActorNormalMode_0280575c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1013b110u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xc8u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x1cu, 2u, 0x3u);
            fieldAt<be<u32>>(self, 0xc8u) = 0x0u;
        }
        botw::abi::call<void>(0x027fe828u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_PriestBossBowEquiped_0280fb7c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
            botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x20u));
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        }
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_PriestBossDamageTypeSelect_02814bfc(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x02b62774u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x1013cf88u;
    } else {
        phi_2 = 0x1013cf80u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void enter_PriestBossGiantDeadSelector_0281d100(ksys::act::ai::Ai* self,
                                                ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
    botw::abi::call<void>(0x0281d0a0u, self);
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        phi = 0x1013e358u;
    } else {
        phi = 0x1013e348u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, 0x0u);
    return;
}

void dtor_PriestBossGiantEnemyRoot_0281e6a4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x238u) == 0)) {
            fieldAt<be<u32>>(self, 0x248u) = 0x1013e7d4u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x240u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x240u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x238u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x1ecu) == 0)) {
            fieldAt<be<u32>>(self, 0x1fcu) = 0x1013e7d4u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1f4u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x1f4u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x1ecu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x1c8u) == 0)) {
            fieldAt<be<u32>>(self, 0x1c8u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x1d4u) = 0x0u;
            fieldAt<be<u32>>(self, 0x1ccu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x1d0u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1bcu));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1b0u));
        botw::abi::call<void>(0x027ff6bcu, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_PriestBossGiantStageRotate_02821e18(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    botw::abi::call<void>(0x027fea30u);
    fieldAt<u8>(self, 0xe4u) = static_cast<u8>(0x0u);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) != 0)) {
        botw::abi::call<void>(0x02821a88u, self);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2822588u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013ef08u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    u32 phi_2 = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
        phi_2 = 0x1013ef14u;
    } else {
        phi_2 = 0x1013ef00u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2822624u, 0x0u);
    return;
}

void dtor_PriestBossMetaAIRoot_02830720(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10140e04u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0xc4u)), 0x0u, 2u, 0x3u);
            fieldAt<be<u32>>(self, 0xc4u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xacu));
        botw::abi::call<void>(0x0282fe60u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_PriestBossNormalQuickRecover_02832c80(ksys::act::ai::Ai* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x027fea30u);
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
        phi = 0x10141128u;
    } else {
        phi = 0x1014110cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, 0x0u);
    return;
}

void dtor_PriestBossNormalReaction_028333a4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x48u) == 0)) {
            fieldAt<be<u32>>(self, 0x58u) = 0x101412a0u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x48u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_PriestBossShadowCloneEnemyRoot_0283bb98(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x194u));
        if (!((reinterpret_cast<u8*>(self) + 0x16cu) == 0)) {
            fieldAt<be<u32>>(self, 0x17cu) = 0x10142ad8u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x174u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x174u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x16cu));
            }
        }
        botw::abi::call<void>(0x027ff6bcu, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_RangeAttackSelect_0284e584(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x30u) == 0)) {
            fieldAt<be<u32>>(self, 0x40u) = 0x1014588cu;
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

void dtor_RemainElectricCannonBeamAttack_02858c50(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10147864u;
        const u32 res = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x20u));
        if (res != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
        }
        const u32 res_2 = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x2cu));
        if (res_2 != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
        }
        botw::abi::call<void>(0x037d6a30u, (reinterpret_cast<u8*>(self) + 0x38u), 0x2u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_RemainsFireDroneNormal_0285e404(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101487dcu;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x200u)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x200u)), 0x14u, 2u, 0x3u);
            fieldAt<be<u32>>(self, 0x200u) = 0x0u;
        }
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x1c8u), 0x2u);
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x1a8u), 0x2u);
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x188u), 0x2u);
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x168u), 0x2u);
        if (!((reinterpret_cast<u8*>(self) + 0x140u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x14cu) == 0)) {
                fieldAt<be<u32>>(self, 0x154u) = 0x0u;
                fieldAt<be<u32>>(self, 0x158u) = 0x0u;
                fieldAt<be<u32>>(self, 0x150u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x14cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x140u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xe8u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x118u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10cu));
            if (!((reinterpret_cast<u8*>(self) + 0xf4u) == 0)) {
                fieldAt<be<u32>>(self, 0xfcu) = 0x0u;
                fieldAt<be<u32>>(self, 0x100u) = 0x0u;
                fieldAt<be<u32>>(self, 0xf8u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xf4u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xe8u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xa4u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc0u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb4u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x94u));
        botw::abi::call<void>(0x0251090cu, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_RemoteBomb_02871bac(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0xccu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xf0u));
            if (!((reinterpret_cast<u8*>(self) + 0xd8u) == 0)) {
                fieldAt<be<u32>>(self, 0xe0u) = 0x0u;
                fieldAt<be<u32>>(self, 0xe4u) = 0x0u;
                fieldAt<be<u32>>(self, 0xdcu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xd8u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xccu));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xb0u) == 0)) {
            fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
            fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
            fieldAt<be<u32>>(self, 0xb4u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0xb0u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa4u));
        if (!((reinterpret_cast<u8*>(self) + 0x8cu) == 0)) {
            fieldAt<be<u32>>(self, 0x94u) = 0x0u;
            fieldAt<be<u32>>(self, 0x98u) = 0x0u;
            fieldAt<be<u32>>(self, 0x90u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x8cu) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x80u));
        if (!((reinterpret_cast<u8*>(self) + 0x68u) == 0)) {
            fieldAt<be<u32>>(self, 0x70u) = 0x0u;
            fieldAt<be<u32>>(self, 0x74u) = 0x0u;
            fieldAt<be<u32>>(self, 0x6cu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x68u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x5cu));
        if (!((reinterpret_cast<u8*>(self) + 0x3cu) == 0)) {
            fieldAt<be<u32>>(self, 0x44u) = 0x0u;
            fieldAt<be<u32>>(self, 0x48u) = 0x0u;
            fieldAt<be<u32>>(self, 0x40u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x3cu) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_SandfallWithSound_0287bb44(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1014c440u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
            botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
            fieldAt<be<u32>>(self, 0x20u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_SandwormRoot_02888c44(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x17cu) == 0)) {
            fieldAt<be<u32>>(self, 0x18cu) = 0x1014e110u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x184u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x184u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x17cu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x138u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x15cu));
            if (!((reinterpret_cast<u8*>(self) + 0x144u) == 0)) {
                fieldAt<be<u32>>(self, 0x144u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x150u) = 0x0u;
                fieldAt<be<u32>>(self, 0x148u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x14cu) = 0x0u;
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

void dtor_SandwormRRoot_0288a8cc(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x180u) == 0)) {
            fieldAt<be<u32>>(self, 0x190u) = 0x1014e498u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x188u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x180u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x13cu) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x160u));
            if (!((reinterpret_cast<u8*>(self) + 0x148u) == 0)) {
                fieldAt<be<u32>>(self, 0x148u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x154u) = 0x0u;
                fieldAt<be<u32>>(self, 0x14cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x150u) = 0x0u;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x13cu));
        }
        botw::abi::call<void>(0x025e7324u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_SeqTwoAction_0289849c(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x037b84ecu, self);
    if (res == 0) {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 35u);
        u32 phi_3 = 0u;
        if (res_2 == 0) {
            phi_3 = 0x101514c8u;
        } else {
            phi_3 = 0x101514bcu;
        }
        botw::abi::call<void>(0x037b8284u, self, phi_3, params);
    }
    return;
}

void dtor_SimpleLiftable_028a545c(ksys::act::ai::Ai* self, u32 delete_flags) {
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
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_SimpleLiftableDLC_028a572c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x74u));
            if (!((reinterpret_cast<u8*>(self) + 0x5cu) == 0)) {
                fieldAt<be<u32>>(self, 0x64u) = 0x0u;
                fieldAt<be<u32>>(self, 0x68u) = 0x0u;
                fieldAt<be<u32>>(self, 0x60u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x5cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x50u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x30u) == 0)) {
            fieldAt<be<u32>>(self, 0x38u) = 0x0u;
            fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x34u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_SimpleLineBeam_028a6284(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x44u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
                fieldAt<be<u32>>(self, 0x58u) = 0x0u;
                fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x20u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x2cu) == 0)) {
                fieldAt<be<u32>>(self, 0x34u) = 0x0u;
                fieldAt<be<u32>>(self, 0x38u) = 0x0u;
                fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x2cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_SiteBossBowChildDeviceRoot_028aca68(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10155284u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            botw::abi::call<void>(0x034bf948u,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x54u));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x48u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_SiteBossLswordRoot_028bc034(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028c573cu, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)) != 0)) {
        auto* res = botw::abi::call<void*>(0x02c19610u);
        virtualCall<void>(res, 0x4u, 2u);
        const u32 res_2 = botw::abi::call<u32>(
            0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x10156ab8u>("TgBarrier"));
        fieldAt<be<u32>>(self, 0xc4u) = res_2;
    }
    const u32 res_3 =
        botw::abi::call<u32>(0x02b7a89cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0.5f);
    u32 phi_4 = 0u;
    if (res_3 == 0) {
        phi_4 = 0x10156ad4u;
    } else {
        phi_4 = 0x10156ac4u;
    }
    botw::abi::call<void>(0x037b8798u, self, phi_4, 0x1u, 0x3u, 0x0u);
    return;
}

void dtor_SiteBossRoot_028c5388(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101582ecu;
        botw::abi::call<void>(0x028c51f0u, self);
        const u32 res = botw::abi::call<u32>(
            0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xd459613au);
        if (res != 0) {
            if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u) ==
                  botw::global_at<u8, 0x10263a00u>())) {
                botw::abi::call<void>(0x02e1cb18u, 0x0u, (reinterpret_cast<u8*>(self) + 0x60u),
                                      0x0u);
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_SiteBossSmallDamageRoot_028cf258(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    auto* res = botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        virtualCall<void>(res, 0x1cu, 7u);
        const u32 res_3 = virtualCall<u32>(res, 0x1cu, 8u, 0x1u);
        u32 phi_4 = 0u;
        if (res_3 == 0) {
            phi_4 = 0x10159110u;
        } else {
            phi_4 = 0x10159100u;
        }
        botw::abi::call<void>(0x037b8284u, self, phi_4, 0x0u);
    }
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    return;
}

void enter_SleepSelect_028e90a0(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x028e8fd4u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x1015bfe0u;
    } else {
        phi_2 = 0x1015bfd4u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void enter_SpearWeaponSelect_028eb260(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    u32 phi_2 = 0u;
    if (static_cast<s32>(res) != 2) {
        phi_2 = 0x1015c7e0u;
    } else {
        phi_2 = 0x1015c7d4u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_StalEnemyRoot_028f099c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1015da6cu;
        botw::abi::call<void>(0x02b5bed0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(0x02b5bed8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) == 0)) {
            if (!(static_cast<const void*>(rawPtr(
                      fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u))) !=
                  static_cast<const void*>((reinterpret_cast<u8*>(self) + 0x210u)))) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) = 0x0u;
            }
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)));
            fieldAt<be<u32>>(self, 0x38u) = 0x0u;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x168u));
        if (!((reinterpret_cast<u8*>(self) + 0xf0u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10cu));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x100u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xd0u) == 0)) {
            fieldAt<be<u32>>(self, 0xd8u) = 0x0u;
            fieldAt<be<u32>>(self, 0xdcu) = 0x0u;
            fieldAt<be<u32>>(self, 0xd4u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0xd0u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc4u));
        if (!((reinterpret_cast<u8*>(self) + 0x90u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xb4u));
            if (!((reinterpret_cast<u8*>(self) + 0x9cu) == 0)) {
                fieldAt<be<u32>>(self, 0xa4u) = 0x0u;
                fieldAt<be<u32>>(self, 0xa8u) = 0x0u;
                fieldAt<be<u32>>(self, 0xa0u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x9cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x90u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x80u));
        if (!((reinterpret_cast<u8*>(self) + 0x20u) == 0)) {
            fieldAt<be<u32>>(self, 0x30u) = 0x1015d63cu;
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

void dtor_StalPartRoot_028febd8(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x34u) == 0)) {
            fieldAt<be<u32>>(self, 0x44u) = 0x1015ef14u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x34u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x20u) == 0)) {
            fieldAt<be<u32>>(self, 0x30u) = 0x1015ef14u;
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

void enter_StalPartsHasSelect_028ff758(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(
        0x02b5c744u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x1015f110u;
    } else {
        phi_2 = 0x1015f108u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void calc_StoneBall_BRoot_029000dc(ksys::act::ai::Ai* self) {
    if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu)) > 0.0f)) {
        return;
    }
    fieldAt<be<f32>>(self, 0x3cu) = (static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu)) - 1.0f);
    return;
}

void dtor_StoneOctarockWait_0290162c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x28u) == 0)) {
            fieldAt<be<u32>>(self, 0x38u) = 0x1015fa10u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x28u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_StoneStickRoot_02902930(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1015ff18u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) == 0)) {
            botw::abi::call<void>(0x03458948u, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
            fieldAt<be<u32>>(self, 0x30u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_StraightMove_029040b4(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(
        0x02903d5cu, self, local_buf.ptr(), 0.0f,
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
    virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
    return;
}

void calc_StraightMove_0290411c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    if (res == 0)
        return;
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 == 0) {
            botw::abi::call<void>(0x030ea2ccu, self);
            return;
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                botw::abi::call<void>(
                    0x02903d5cu, self, local_buf.ptr(),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
                virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
                return;
            }
        }
    } else {
        const u32 res_4 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_4 == 0)
            return;
        const u32 res_5 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_5 == 0) {
            botw::abi::call<void>(0x030ea2ccu, self);
            return;
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                botw::abi::call<void>(
                    0x02903d5cu, self, local_buf.ptr(),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)),
                    static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
                virtualCall<void>(self, 0xcu, 33u, local_buf.ptr());
                return;
            }
        }
    }
}

void enter_SwitchTimer_02915ee0(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x02915ea8u, self);
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0339a0e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            botw::abi::call<void>(0x02915ec4u, self);
            return;
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_3 == 0) {
                botw::abi::call<void>(0x02915ec4u, self);
                return;
            } else {
                botw::abi::call<void>(0x02915ea8u, self);
                return;
            }
        }
    }
}

void dtor_SwitchWheel_02916b38(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10164050u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)));
            fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_TemperatureRandSelect_029334d0(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x02933300u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10169b74u;
    } else {
        phi_2 = 0x10169b68u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_TornadoRoot_02937b80(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1016af6cu;
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            botw::abi::call<void>(
                0x034c44a4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                    0xd0u)));
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_TowingPlayer_0293ad70(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<u8>(self, 0x5du) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0xe4u) = -1.0f;
    fieldAt<be<f32>>(self, 0xdcu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0x0u));
    fieldAt<be<f32>>(self, 0xe0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0x0u));
    fieldAt<be<f32>>(self, 0xf0u) = -1.0f;
    fieldAt<be<f32>>(self, 0xecu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x88u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x1016b3a4u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10263910u;
    fieldAt<be<f32>>(self, 0xe8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x88u)), 0x0u));
    auto* res = botw::abi::call<void*>(
        0x034bcbbcu,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (res != 0) {
        u32 phi_2 = 0u;
        if (static_cast<u32>(fieldAt<be<u32>>(res, 0xcu)) == 0) {
            phi_2 = 0x0u;
        } else {
            phi_2 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(res, 0x14u)), 0x0u));
        }
        if (phi_2 != 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x27u;
            botw::abi::call<void>(0x03487360u, phi_2, local_buf.ptr());
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)) ==
          0)) {
        botw::abi::call<void>(0x03171e9cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)));
    }
    botw::abi::call<void>(0x0293826cu, self, params);
    return;
}

void dtor_TreasureBox_0293bf24(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1016b910u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)) ==
              0)) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u) = 0x0u;
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) == 0)) {
            virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x24u, 2u, 0x3u);
        }
        if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
            fieldAt<be<u32>>(self, 0x58u) = 0x0u;
            fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x50u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_TreasureBoxRoot_0293e5dc(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    const u32 res =
        botw::abi::call<u32>(0x0339a0d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 =
        botw::abi::call<u32>(0x0379a9acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 phi_5 = 0u;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        phi_5 = 0x0u;
    } else {
        const u32 res_3 = botw::abi::call<u32>(
            0x0313abccu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)),
            0x11u);
        phi_5 = res_3;
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(0x0348609cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
    }
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u) == 0) {
        botw::abi::call<void>(0x0293dfb0u, self);
        return;
    } else {
        if (((res | res_2) | phi_5) != 0) {
            botw::abi::call<void>(0x0293dfb0u, self);
            return;
        } else {
            if (fieldAt<u8>(self, 0x41u) != 0) {
                botw::abi::call<void>(0x0293dfb0u, self);
                return;
            } else {
                botw::abi::call<void>(0x0293e4ecu, self);
                return;
            }
        }
    }
}

void enter_TrgTargetChangeToPlayerSelect_0293f670(ksys::act::ai::Ai* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        phi = 0x1016be2cu;
    } else {
        phi = 0x1016be34u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void leave_TrolleyGrabbedByMagnet_0293feb0(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0) {
        return;
    }
    botw::abi::call<void>(
        0x0348e490u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)), 1.0f);
    return;
}

void dtor_TrolleyRoot_02941eb0(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x1016c454u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)) == 0)) {
            botw::abi::call<void>(0x03458948u, static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)));
            fieldAt<be<u32>>(self, 0x88u) = 0x0u;
        }
        if (!((reinterpret_cast<u8*>(self) + 0x48u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x6cu));
            if (!((reinterpret_cast<u8*>(self) + 0x54u) == 0)) {
                fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
                fieldAt<be<u32>>(self, 0x60u) = 0x0u;
                fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x48u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_UnderWaterDepthSelect_0294b150(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x0294b0a4u, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x1016d050u;
    } else {
        phi_2 = 0x1016d048u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void dtor_WaterFallWithSound_0296b238(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101701a4u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
            botw::abi::call<void>(0x03be1738u, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
            fieldAt<be<u32>>(self, 0x20u) = 0x0u;
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_WeakPointRoot_0296ddb0(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0xc8u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0xd4u) == 0)) {
                fieldAt<be<u32>>(self, 0xdcu) = 0x0u;
                fieldAt<be<u32>>(self, 0xe0u) = 0x0u;
                fieldAt<be<u32>>(self, 0xd8u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xd4u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc8u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xa4u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0xb0u) == 0)) {
                fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
                fieldAt<be<u32>>(self, 0xbcu) = 0x0u;
                fieldAt<be<u32>>(self, 0xb4u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xb0u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa4u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x80u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x8cu) == 0)) {
                fieldAt<be<u32>>(self, 0x94u) = 0x0u;
                fieldAt<be<u32>>(self, 0x98u) = 0x0u;
                fieldAt<be<u32>>(self, 0x90u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x8cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x80u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x5cu) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0x68u) == 0)) {
                fieldAt<be<u32>>(self, 0x70u) = 0x0u;
                fieldAt<be<u32>>(self, 0x74u) = 0x0u;
                fieldAt<be<u32>>(self, 0x6cu) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x68u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x5cu));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x40u) == 0)) {
            fieldAt<be<u32>>(self, 0x50u) = 0x10170914u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x40u));
            }
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x34u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_WeakStateSelecter_0296f678(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
        phi = 0x10170c90u;
    } else {
        phi = 0x10170c80u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, params);
    return;
}

void leave_WeaponOnetimeUse_02971190(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(
        0x02950cacu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return;
}

void enter_WeaponPrepareSelect_02971a18(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(
        0x0294d674u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10171380u;
    } else {
        phi_2 = 0x10171378u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, params);
    return;
}

void enter_WeaponTrueFormSelect_02973868(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    const u32 res = botw::abi::call<u32>(0x029737ccu, self);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x10171bfcu;
    } else {
        phi_2 = 0x10171bf0u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, 0x0u);
    return;
}

void leave_WeatherReactionCheck_02974784(ksys::act::ai::Ai* self) {
    fieldAt<u8>(self, 0x34u) = static_cast<u8>((fieldAt<u8>(self, 0x34u) & 0xfffffffeu));
    return;
}

void enter_WillBallAttackLevelSelect_02975018(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    u32 phi = 0u;
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) <= 0) {
        phi = 0x1017225cu;
    } else {
        phi = 0x1017224cu;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, 0x0u);
    return;
}

void dtor_WillBallRoot_02979db8(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0xc0u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xe4u));
            if (!((reinterpret_cast<u8*>(self) + 0xccu) == 0)) {
                fieldAt<be<u32>>(self, 0xd4u) = 0x0u;
                fieldAt<be<u32>>(self, 0xd8u) = 0x0u;
                fieldAt<be<u32>>(self, 0xd0u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xccu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc0u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0x50u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x80u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x74u));
            if (!((reinterpret_cast<u8*>(self) + 0x5cu) == 0)) {
                fieldAt<be<u32>>(self, 0x64u) = 0x0u;
                fieldAt<be<u32>>(self, 0x68u) = 0x0u;
                fieldAt<be<u32>>(self, 0x60u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0x5cu) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x50u));
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_WizzrobeRoot_029884a4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x101748b0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x144u)) == 0)) {
            if (!(static_cast<const void*>(rawPtr(
                      fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x144u)), 0x0u))) !=
                  static_cast<const void*>((reinterpret_cast<u8*>(self) + 0x148u)))) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x144u)), 0x0u) = 0x0u;
            }
        }
        botw::abi::call<void>(0x025e7324u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_WolfLinkAmiibo_0298aad4(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0xcu) = 0x10174e4cu;
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) == 0)) {
            botw::abi::call<void>(0x03479bc8u,
                                  static_cast<u32>(botw::global_at<be<u32>, 0x1046fe50u>()),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_WolfLinkNormalRoot_0299499c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0xc8u) == 0)) {
            if (!((reinterpret_cast<u8*>(self) + 0xd4u) == 0)) {
                fieldAt<be<u32>>(self, 0xdcu) = 0x0u;
                fieldAt<be<u32>>(self, 0xe0u) = 0x0u;
                fieldAt<be<u32>>(self, 0xd8u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xd4u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc8u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xacu) == 0)) {
            fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
            fieldAt<be<u32>>(self, 0xb8u) = 0x0u;
            fieldAt<be<u32>>(self, 0xb0u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xa0u));
        if (!((reinterpret_cast<u8*>(self) + 0x80u) == 0)) {
            fieldAt<be<u32>>(self, 0x88u) = 0x0u;
            fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x84u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x80u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x74u));
        if (!((reinterpret_cast<u8*>(self) + 0x54u) == 0)) {
            fieldAt<be<u32>>(self, 0x5cu) = 0x0u;
            fieldAt<be<u32>>(self, 0x60u) = 0x0u;
            fieldAt<be<u32>>(self, 0x58u) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0x54u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x48u));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_WolfLinkRoot_0299d188(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x84u));
        if (!((reinterpret_cast<u8*>(self) + 0x70u) == 0)) {
            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x70u), 0x10u) = 0x1017672cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x70u), 0x8u)) ==
                  0)) {
                virtualCall<void>(
                    rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(self) + 0x70u), 0x8u)), 0x1cu,
                    11u, (reinterpret_cast<u8*>(self) + 0x70u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x5cu) == 0)) {
            fieldAt<be<u32>>(self, 0x6cu) = 0x1017672cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x5cu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x44u) == 0)) {
            fieldAt<be<u32>>(self, 0x54u) = 0x1017672cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x44u));
            }
        }
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_ZoraHeroRelicBattleNormal_029a94f8(ksys::act::ai::Ai* self) {
    if (fieldAt<u8>(self, 0x78u) != 0) {
        return;
    }
    botw::abi::call<void>(0x029a8a30u, self);
    return;
}

void dtor_CameraBow_02bfb200(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bd694u;
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        }
    }
    return;
}

void dtor_CameraEventReturnSavePoint_02bfc830(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self == 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bdcf4u;
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            if (self != 0) {
                fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
                botw::abi::call<void>(0x037b7d90u, self, 0x0u);
                if (!((delete_flags & 0x1u) == 0)) {
                    botw::abi::call<void>(0x0308e6d0u, self);
                }
            } else {
                fieldAt<be<u32>>(self, 0x24u) = 0x101bda20u;
                if (!((delete_flags & 0x1u) == 0)) {
                    botw::abi::call<void>(0x0308e6d0u, self);
                }
            }
        }
    }
    return;
}

void dtor_CameraEventTalkAI_02bfd6b0(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self == 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bddb4u;
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            fieldAt<be<u32>>(self, 0x24u) = 0x101be1b4u;
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
            if (self == 0) {
                if (!((delete_flags & 0x1u) == 0)) {
                    botw::abi::call<void>(0x0308e6d0u, self);
                }
            } else {
                if (self != 0) {
                    fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
                    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
                    if (!((delete_flags & 0x1u) == 0)) {
                        botw::abi::call<void>(0x0308e6d0u, self);
                    }
                } else {
                    fieldAt<be<u32>>(self, 0x24u) = 0x101bda20u;
                    if (!((delete_flags & 0x1u) == 0)) {
                        botw::abi::call<void>(0x0308e6d0u, self);
                    }
                }
            }
        }
    }
    return;
}

void dtor_CameraEventTalkAIRet_02bfed68(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self == 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101be404u;
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            fieldAt<be<u32>>(self, 0x24u) = 0x101be1b4u;
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
            if (self == 0) {
                if (!((delete_flags & 0x1u) == 0)) {
                    botw::abi::call<void>(0x0308e6d0u, self);
                }
            } else {
                if (self != 0) {
                    fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
                    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
                    if (!((delete_flags & 0x1u) == 0)) {
                        botw::abi::call<void>(0x0308e6d0u, self);
                    }
                } else {
                    fieldAt<be<u32>>(self, 0x24u) = 0x101bda20u;
                    if (!((delete_flags & 0x1u) == 0)) {
                        botw::abi::call<void>(0x0308e6d0u, self);
                    }
                }
            }
        }
    }
    return;
}

void dtor_CameraGameRoot_02bff510(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            fieldAt<be<u32>>(self, 0x24u) = 0x101be5a0u;
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        }
    }
    return;
}

void dtor_CameraRoot_02c01d48(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (self != 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            fieldAt<be<u32>>(self, 0x24u) = 0x101becc4u;
            if (!((delete_flags & 0x1u) == 0)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        }
    }
    return;
}

void dtor_CameraTool_02c02684(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x24u) = 0x101bee60u;
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x78u));
        if (self != 0) {
            fieldAt<be<u32>>(self, 0x24u) = 0x101bd460u;
            botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        }
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

bool handlePendingChildChange_PlayerBarrierBlow_02d00584(ksys::act::ai::Ai* self) {
    const bool res = botw::abi::call<bool>(0x037b7e9cu, self,
                                           static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), 0x0u);
    return res;
}

void dtor_PlayerNormal_02d219ec(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x140u) == 0)) {
            fieldAt<be<u32>>(self, 0x150u) = 0x101dfe5cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x148u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x148u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x140u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x12cu) == 0)) {
            fieldAt<be<u32>>(self, 0x13cu) = 0x101dfe5cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x134u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x134u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x12cu));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0x118u) == 0)) {
            fieldAt<be<u32>>(self, 0x128u) = 0x101dfe5cu;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x120u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x120u)), 0x1cu, 11u,
                                  (reinterpret_cast<u8*>(self) + 0x118u));
            }
        }
        if (!((reinterpret_cast<u8*>(self) + 0xc8u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xecu));
            if (!((reinterpret_cast<u8*>(self) + 0xd4u) == 0)) {
                fieldAt<be<u32>>(self, 0xdcu) = 0x0u;
                fieldAt<be<u32>>(self, 0xe0u) = 0x0u;
                fieldAt<be<u32>>(self, 0xd8u) = 0xffffffffu;
                fieldAt<be<u32>>(self, 0xd4u) = 0xffffffffu;
            }
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xc8u));
        }
        if (!((reinterpret_cast<u8*>(self) + 0xa8u) == 0)) {
            fieldAt<be<u32>>(self, 0xb0u) = 0x0u;
            fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
            fieldAt<be<u32>>(self, 0xacu) = 0xffffffffu;
            fieldAt<be<u32>>(self, 0xa8u) = 0xffffffffu;
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x9cu));
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((delete_flags & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

bool handlePendingChildChange_PlayerRideHorse_02d2b844(ksys::act::ai::Ai* self) {
    const bool res = botw::abi::call<bool>(0x037b7e9cu, self,
                                           static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)), 0x0u);
    return res;
}

void leave_HorseRiddenByNPCBase_032c18dc(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        return;
    }
    if (fieldAt<u8>(self, 0x24u) != 0) {
        return;
    }
    botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    return;
}

void leave_HorseRiddenByEnemyAI_032db7d0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x0u;
        virtualCall<void>(res, 0xfcu, 21u, local_buf.ptr());
    }
    return;
}

BOTW_EXPORT(0x0274d1e0, &calc_LynelRepeatAttack_0274d1e0);
BOTW_EXPORT(0x02758da8, &dtor_MagneShaftRoot_02758da8);
BOTW_EXPORT(0x02759b94, &dtor_MagneSliderBlockRootThunder_02759b94);
BOTW_EXPORT(0x0276406c, &dtor_MimicCliffStopEnemyNormal_0276406c);
BOTW_EXPORT(0x027675a8, &enter_MimicFlagSelect_027675a8);
BOTW_EXPORT(0x02767fd4, &dtor_MiniGolemLifted_02767fd4);
BOTW_EXPORT(0x0276c638, &dtor_MoriblinSpearBattle_0276c638);
BOTW_EXPORT(0x0276f6b0, &dtor_MoriblinUnarmedBattle_0276f6b0);
BOTW_EXPORT(0x02787924, &handleMessage_NewMannequinRoot_02787924);
BOTW_EXPORT(0x0278866c, &enter_NormalHumanEquipableShield_0278866c);
BOTW_EXPORT(0x0278ba5c, &dtor_NPCArtistRoot_0278ba5c);
BOTW_EXPORT(0x0278e928, &leave_NPCAttack_0278e928);
BOTW_EXPORT(0x02796340, &helper_onPreDeleteNPCClerkRoot_02796340);
BOTW_EXPORT(0x027d0054, &helper_onPreDeleteNPCTravel_027d0054);
BOTW_EXPORT(0x027d1130, &helper_onPreDeleteNPCTravelerRoot_027d1130);
BOTW_EXPORT(0x027da754, &dtor_OctarockOptionRoot_027da754);
BOTW_EXPORT(0x027dabdc, &leave_OctarockOptionRoot_027dabdc);
BOTW_EXPORT(0x027e3e00, &enter_OnEnterEventModeSelect_027e3e00);
BOTW_EXPORT(0x027e6020, &enter_PartsNoticeSelect_027e6020);
BOTW_EXPORT(0x027e6820, &enter_PartsSleepSelect_027e6820);
BOTW_EXPORT(0x027e7ed4, &dtor_PillarCrack_027e7ed4);
BOTW_EXPORT(0x027e8e38, &dtor_PlayASSwitch_027e8e38);
BOTW_EXPORT(0x027f0bf0, &dtor_PreyNormal_027f0bf0);
BOTW_EXPORT(0x027fb01c, &dtor_PreyRoot_027fb01c);
BOTW_EXPORT(0x0280575c, &dtor_PriestBossActorNormalMode_0280575c);
BOTW_EXPORT(0x0280fb7c, &dtor_PriestBossBowEquiped_0280fb7c);
BOTW_EXPORT(0x02814bfc, &enter_PriestBossDamageTypeSelect_02814bfc);
BOTW_EXPORT(0x0281d100, &enter_PriestBossGiantDeadSelector_0281d100);
BOTW_EXPORT(0x0281e6a4, &dtor_PriestBossGiantEnemyRoot_0281e6a4);
BOTW_EXPORT(0x02821e18, &enter_PriestBossGiantStageRotate_02821e18);
BOTW_EXPORT(0x02830720, &dtor_PriestBossMetaAIRoot_02830720);
BOTW_EXPORT(0x02832c80, &enter_PriestBossNormalQuickRecover_02832c80);
BOTW_EXPORT(0x028333a4, &dtor_PriestBossNormalReaction_028333a4);
BOTW_EXPORT(0x0283bb98, &dtor_PriestBossShadowCloneEnemyRoot_0283bb98);
BOTW_EXPORT(0x0284e584, &dtor_RangeAttackSelect_0284e584);
BOTW_EXPORT(0x02858c50, &dtor_RemainElectricCannonBeamAttack_02858c50);
BOTW_EXPORT(0x0285e404, &dtor_RemainsFireDroneNormal_0285e404);
BOTW_EXPORT(0x02871bac, &dtor_RemoteBomb_02871bac);
BOTW_EXPORT(0x0287bb44, &dtor_SandfallWithSound_0287bb44);
BOTW_EXPORT(0x02888c44, &dtor_SandwormRoot_02888c44);
BOTW_EXPORT(0x0288a8cc, &dtor_SandwormRRoot_0288a8cc);
BOTW_EXPORT(0x0289849c, &enter_SeqTwoAction_0289849c);
BOTW_EXPORT(0x028a545c, &dtor_SimpleLiftable_028a545c);
BOTW_EXPORT(0x028a572c, &dtor_SimpleLiftableDLC_028a572c);
BOTW_EXPORT(0x028a6284, &dtor_SimpleLineBeam_028a6284);
BOTW_EXPORT(0x028aca68, &dtor_SiteBossBowChildDeviceRoot_028aca68);
BOTW_EXPORT(0x028bc034, &enter_SiteBossLswordRoot_028bc034);
BOTW_EXPORT(0x028c5388, &dtor_SiteBossRoot_028c5388);
BOTW_EXPORT(0x028cf258, &enter_SiteBossSmallDamageRoot_028cf258);
BOTW_EXPORT(0x028e90a0, &enter_SleepSelect_028e90a0);
BOTW_EXPORT(0x028eb260, &enter_SpearWeaponSelect_028eb260);
BOTW_EXPORT(0x028f099c, &dtor_StalEnemyRoot_028f099c);
BOTW_EXPORT(0x028febd8, &dtor_StalPartRoot_028febd8);
BOTW_EXPORT(0x028ff758, &enter_StalPartsHasSelect_028ff758);
BOTW_EXPORT(0x029000dc, &calc_StoneBall_BRoot_029000dc);
BOTW_EXPORT(0x0290162c, &dtor_StoneOctarockWait_0290162c);
BOTW_EXPORT(0x02902930, &dtor_StoneStickRoot_02902930);
BOTW_EXPORT(0x029040b4, &enter_StraightMove_029040b4);
BOTW_EXPORT(0x0290411c, &calc_StraightMove_0290411c);
BOTW_EXPORT(0x02915ee0, &enter_SwitchTimer_02915ee0);
BOTW_EXPORT(0x02916b38, &dtor_SwitchWheel_02916b38);
BOTW_EXPORT(0x029334d0, &enter_TemperatureRandSelect_029334d0);
BOTW_EXPORT(0x02937b80, &dtor_TornadoRoot_02937b80);
BOTW_EXPORT(0x0293ad70, &enter_TowingPlayer_0293ad70);
BOTW_EXPORT(0x0293bf24, &dtor_TreasureBox_0293bf24);
BOTW_EXPORT(0x0293e5dc, &enter_TreasureBoxRoot_0293e5dc);
BOTW_EXPORT(0x0293f670, &enter_TrgTargetChangeToPlayerSelect_0293f670);
BOTW_EXPORT(0x0293feb0, &leave_TrolleyGrabbedByMagnet_0293feb0);
BOTW_EXPORT(0x02941eb0, &dtor_TrolleyRoot_02941eb0);
BOTW_EXPORT(0x0294b150, &enter_UnderWaterDepthSelect_0294b150);
BOTW_EXPORT(0x0296b238, &dtor_WaterFallWithSound_0296b238);
BOTW_EXPORT(0x0296ddb0, &dtor_WeakPointRoot_0296ddb0);
BOTW_EXPORT(0x0296f678, &enter_WeakStateSelecter_0296f678);
BOTW_EXPORT(0x02971190, &leave_WeaponOnetimeUse_02971190);
BOTW_EXPORT(0x02971a18, &enter_WeaponPrepareSelect_02971a18);
BOTW_EXPORT(0x02973868, &enter_WeaponTrueFormSelect_02973868);
BOTW_EXPORT(0x02974784, &leave_WeatherReactionCheck_02974784);
BOTW_EXPORT(0x02975018, &enter_WillBallAttackLevelSelect_02975018);
BOTW_EXPORT(0x02979db8, &dtor_WillBallRoot_02979db8);
BOTW_EXPORT(0x029884a4, &dtor_WizzrobeRoot_029884a4);
BOTW_EXPORT(0x0298aad4, &dtor_WolfLinkAmiibo_0298aad4);
BOTW_EXPORT(0x0299499c, &dtor_WolfLinkNormalRoot_0299499c);
BOTW_EXPORT(0x0299d188, &dtor_WolfLinkRoot_0299d188);
BOTW_EXPORT(0x029a94f8, &calc_ZoraHeroRelicBattleNormal_029a94f8);
BOTW_EXPORT(0x02bfb200, &dtor_CameraBow_02bfb200);
BOTW_EXPORT(0x02bfc830, &dtor_CameraEventReturnSavePoint_02bfc830);
BOTW_EXPORT(0x02bfd6b0, &dtor_CameraEventTalkAI_02bfd6b0);
BOTW_EXPORT(0x02bfed68, &dtor_CameraEventTalkAIRet_02bfed68);
BOTW_EXPORT(0x02bff510, &dtor_CameraGameRoot_02bff510);
BOTW_EXPORT(0x02c01d48, &dtor_CameraRoot_02c01d48);
BOTW_EXPORT(0x02c02684, &dtor_CameraTool_02c02684);
BOTW_EXPORT(0x02d00584, &handlePendingChildChange_PlayerBarrierBlow_02d00584);
BOTW_EXPORT(0x02d219ec, &dtor_PlayerNormal_02d219ec);
BOTW_EXPORT(0x02d2b844, &handlePendingChildChange_PlayerRideHorse_02d2b844);
BOTW_EXPORT(0x032c18dc, &leave_HorseRiddenByNPCBase_032c18dc);
BOTW_EXPORT(0x032db7d0, &leave_HorseRiddenByEnemyAI_032db7d0);

} // namespace uking::ai
