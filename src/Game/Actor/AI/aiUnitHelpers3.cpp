// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

u32 helper_LynelRecognizeTarget_0274a98c(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x030e01e4u, param_b);
    if (res == 0) {
        return botw::abi::call<u32>(0x030e7f14u, param_b);
    } else {
        return botw::abi::call<u32>(0x02d3df54u, param_b);
    }
}

u32 helper_LynelRecognizeTarget_0274a9e4(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x030e01e4u, param_b);
    if (res != 0) {
        return ((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x10463798u>()), 0x4cu)) >>
                 0x4u) &
                0x1u);
    } else {
        return 0x0u;
    }
}

u32 helper_LynelRepeatAttack_0274d12c(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x02c19940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        return 0x0u;
    } else {
        auto* res_2 = botw::abi::call<void*>(0x02c19904u,
                                             static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            if ((static_cast<u32>(fieldAt<be<u32>>(res_2, 0x18u)) & 0x1u) != 0) {
                return 0x0u;
            } else {
                if ((static_cast<u32>(fieldAt<be<u32>>(res_2, 0x18u)) & 0x2u) != 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

void helper_LynelRepeatAttack_0274d1a8(void* self, u32 param_b) {
    fieldAt<be<u32>>(self, 0x2cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0x1u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10123a18u>("\xe3\x83\xa9\xe3\x82\xb9\xe3\x83\x88"), param_b);
}

void helper_LynelRepeatAttack_0274d1c4(void* self, u32 param_b) {
    fieldAt<be<u32>>(self, 0x2cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0x1u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10123a24u>("\xe9\x80\xa3\xe6\x92\x83"),
                          param_b);
}

void helper_LynelRepeatAttack_0274e8a0(void* self) {
    if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x74u)) > 1.1920929e-07f)) {
        botw::abi::call<void>(0x0274e834u, self);
        return;
    } else {
        botw::abi::call<void>(0x0274e0c8u, self);
        return;
    }
}

void helper_LynelRoot_02752d74(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(self, 0x0u) = 0x10263a00u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(res, 0x0u) = 0x10263a00u;
        }
    }
}

void helper_LynelRoot_02752f00(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10124060u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10124068u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_LynelWarp_02755cfc(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x10124934u>("JumpRide"));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10124928u>("\xe3\x83\xaf\xe3\x83\xbc\xe3\x83\x97"), 0x0u);
}

void helper_LynelWarp_02755d5c(void* self) {
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x434u) = static_cast<u8>(0x0u);
    aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x10124948u>("JumpRide"));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10124940u>("\xe5\x87\xba\xe7\x8f\xbe"),
                          0x0u);
}

u32 helper_MagicBattle_027579c4(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_MagneGrabSelect_02759100(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        botw::abi::call<void>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              rodataStr<0x10125540u>("BodyParts_00"),
                              rodataStr<0x10125534u>("RigidBody_0"));
    }
}

void helper_MagneGrabSelect_0275913c(void* self) {
    botw::abi::call<void>(0x02759888u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463748u>()) == 0)) {
                botw::abi::call<void>(
                    0x034c44a4u,
                    static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                    static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(botw::global_at<gptr<void>, 0x10463748u>()), 0xa30u)));
            }
        }
    }
}

void helper_MagneGrabSelect_02759198(void* self) {
    botw::abi::call<void>(0x027598d0u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            botw::abi::call<void>(
                0x034c44a4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                    0xd0u)));
            botw::abi::call<void>(
                0x034c44a4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                    0xd4u)));
        }
    }
}

void helper_MagneSliderBlockRootThunder_02759f30(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        botw::abi::call<void>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              rodataStr<0x101259d4u>("BodyParts_00"),
                              rodataStr<0x101259ccu>("Body"));
    }
}

void helper_Magnetglove_0275c9ec(void* self, u32 param_b) {
    botw::abi::call<void>(0x030e0790u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)));
}

void helper_MasquaradeSubTargetSelect_0275df40(void* self) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2du) = static_cast<u8>(0x0u);
}

void helper_MasquaradeSubTargetSelect_0275ec00(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<f32>>(self, 0x50u) = 0.0f;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101267b8u>("\xe3\x82\xa2\xe3\x83\x86\xe3\x83\xb3\xe3\x82\xb7\xe3\x83\xa7\xe3"
                               "\x83\xb3\xe3\x81\xaa\xe3\x81\x97\xe5\xbe\x85\xe6\xa9\x9f"),
        0x0u);
}

void helper_MasquaradeSubTargetSelect_0275f780(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_MasterSwordRoot_027602cc(void* self) {
    if (!((reinterpret_cast<u8*>(self) + 0xb4u) == 0)) {
        const u32 res = botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0xb4u));
        if (res != 0) {
            const u32 res_2 =
                botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0xb4u));
            if (res_2 != 0) {
                botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0xb4u));
            }
            botw::abi::call<void>(0x0275f9c8u, self);
        } else {
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xb4u)) != 0)) {
                if (!(fieldAt<u8>(self, 0xb8u) != 0)) {
                    const u32 res_3 =
                        botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0xb4u));
                    if (res_3 != 0) {
                        botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0xb4u));
                    }
                    botw::abi::call<void>(0x0275f9c8u, self);
                }
            }
        }
    }
}

void helper_MasterSwordRoot_0276086c(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_MergedDungeonPartsRoot_02761a60(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) < 0x1u) {
        return fieldAt<u8>(self, 0x44u);
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ==
            0x1u) {
            return fieldAt<u8>(self, 0x20u);
        } else {
            return 0x0u;
        }
    }
}

void helper_MessageReceiveCheckBasic_02761cc4(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_MessageReceiveCheckBasic_02761de0(void* self) {
    virtualCall<void>(self, 0xcu, 35u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10127400u>("\xe3\x82\xaa\xe3\x83\x95"),
                          0x0u);
}

void helper_MessageReceiveCheckBasic_02761e64(void* self) {
    virtualCall<void>(self, 0xcu, 35u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10127408u>("\xe3\x82\xaa\xe3\x83\xb3"),
                          0x0u);
}

u32 helper_MessageReceiveCheckEveryFrame_02762408(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_MetalObjectBuried_02762898(void* self) {
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            botw::abi::call<void>(0x034c0f1cu,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        }
    }
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0x1u);
    fieldAt<u8>(self, 0x3eu) = static_cast<u8>(0x1u);
    fieldAt<u8>(self, 0x3du) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10127710u>("\xe5\x9c\xb0\xe4\xb8\x8a"),
                          0x0u);
}

void helper_MetalObjectFixed_02763bf4(void* self) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            botw::abi::call<void>(0x034c0f1cu,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
        }
    }
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10127910u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_MimicCliffStopEnemyNormal_0276413c(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f5ccu, res);
    }
}

void helper_MimicEnemyFindPlayer_02764d94(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f5ccu, res);
    }
}

void helper_MimicEnemyFindPlayer_027667bc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f5ccu, res);
    }
}

void helper_MiniGolemRoot_02768e5c(void* self) {
    if (fieldAt<u8>(self, 0x1d4u) == 0) {
        botw::abi::call<void>(0x02663e2cu, self);
        return;
    } else {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10128a7cu>("\xe9\x80\x86\xe3\x81\x95\xe3\x81\xbe\xe3\x83\xaa\xe3\x82\xa2"
                                   "\xe3\x82\xaf\xe3\x82\xb7\xe3\x83\xa7\xe3\x83\xb3"),
            0x0u);
        return;
    }
}

void helper_MiniGolemRoot_02768e7c(void* self) {
    if (fieldAt<u8>(self, 0x1d4u) == 0) {
        botw::abi::call<void>(0x02663e30u, self);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x10128a98u>("\xe9\x80\x86\xe3\x81\x95\xe3\x81\xbe"), 0x0u);
        return;
    }
}

void helper_MiniGolemRoot_02768e9c(void* self) {
    botw::abi::call<void>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x1d4u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x025e8c84u, self);
}

void helper_MoriblinSpearBattle_0276ad28(void* self) {
    const u32 res = botw::abi::call<u32>(0x0276a984u, self);
    if (res == 0) {
        fieldAt<be<f32>>(self, 0x48u) = 10.0f;
        fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
        fieldAt<be<f32>>(self, 0x44u) = 10.0f;
        return;
    } else {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x44u));
        return;
    }
}

void helper_MoriblinSpearNearBattle_0276e3bc(void* self) {
    const u32 res = botw::abi::call<u32>(0x0276dc14u, self);
    if (res == 0) {
        fieldAt<be<f32>>(self, 0x48u) = 10.0f;
        fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
        fieldAt<be<f32>>(self, 0x44u) = 10.0f;
        return;
    } else {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x44u));
        return;
    }
}

void helper_MotorcycleRoot_0277021c(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)) ==
          0)) {
        const u32 res = aiCallWithName<u32>(
            0x03171cd8u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)),
            rodataStr<0x10129d50u>("Cook"));
        if (res != 0) {
            botw::abi::call<void>(0x031707ccu, res);
        }
    }
}

void helper_MotorcycleRoot_02770390(void* self, void* param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10129d58u>("\xe8\xbb\xa2\xe5\x80\x92"),
                          0x0u);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(param_b, 0x0u) = 0x200u;
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x45u) = static_cast<u8>((fieldAt<u8>(self, 0x45u) | 0x8u));
}

void helper_MoveAndFreeFallGondola_02772cac(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_MoveAndFreeFallGondola_02772ee0(void* self, void* param_b) {
    fieldAt<gptr<void>>(self, 0xa0u) = param_b;
    fieldAt<be<f32>>(self, 0xa4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x0u));
}

u32 helper_MoveAndFreeFallGondola_0277373c(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x033aa78cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res == 0) {
        return static_cast<u32>(fieldAt<be<u32>>(self, 0xa0u));
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02511948u, self);
        return res_2;
    }
}

void helper_MoveRemainsElectric_02777d68(u32 self, u32 param_b) {
    botw::abi::call<void>(0x028494acu, self, param_b);
    botw::abi::call<void>(0x027776fcu, self);
    botw::abi::call<void>(0x027778f4u, self);
    botw::abi::call<void>(0x02777b4cu, self);
}

void helper_MoveRemainsElectric_027798e0(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0420cd64u, self, 0x4u, 0x8u, 0x27798ccu, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_MoveToCameraFrontXZ_0277a06c(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_NavMove_0277e850(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_NavMove_0277e918(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0295aac0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(self, 0x2cu) = res;
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
    if (res_3 != 0) {
        virtualCall<void>(self, 0xcu, 36u);
        return;
    } else {
        botw::abi::call<void>(0x0277e908u, self);
        return;
    }
}

u32 helper_NavMove_0277e9b8(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0) {
        return 0xffffffffu;
    } else {
        return static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u));
    }
}

void helper_NavMove_0277eed4(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1012b5a4u>("WeaponIdx"));
        botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1012b594u>("ReachTargetArea"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1012b5b0u>("TurnStartAng"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                              key_0.ptr());
    }
}

u32 helper_NavMove_0277f994(void* self, void* param_b) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) ==
            0) {
            return 0x0u;
        } else {
            if (static_cast<s32>(static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u))) == 3) {
                botw::abi::call<void>(0x030bb668u,
                                      (static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) +
                                       0x198u));
                fieldAt<be<u32>>(param_b, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                    0x168u));
                fieldAt<be<u32>>(param_b, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                    0x16cu));
                fieldAt<be<u32>>(param_b, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                    0x170u));
                botw::abi::call<void>(0x030bb69cu,
                                      (static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) +
                                       0x198u));
                return 0x1u;
            } else {
                if (static_cast<s32>(static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u))) != 1) {
                    return 0x0u;
                } else {
                    botw::abi::call<void>(0x030bb668u,
                                          (static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) +
                                           0x198u));
                    fieldAt<be<u32>>(param_b, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                        0x168u));
                    fieldAt<be<u32>>(param_b, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                        0x16cu));
                    fieldAt<be<u32>>(param_b, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(
                        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                        0x170u));
                    botw::abi::call<void>(0x030bb69cu,
                                          (static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) +
                                           0x198u));
                    return 0x1u;
                }
            }
        }
    }
}

void helper_NavMoveTarget_02783b08(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

u32 helper_NavMoveTargetWithJumpWater_027846f4(void* self, void* param_b) {
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x280u)), 0x0u));
    return 0x1u;
}

u32 helper_NavMoveTargetWithJumpWater_0278554c(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) != 0) {
        const u32 res = botw::abi::call<u32>(0x02784bd4u, self);
        if (res == 0) {
            const u32 res_2 = botw::abi::call<u32>(0x02783774u, self);
            return res_2;
        } else {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
            const u32 res_4 = botw::abi::call<u32>(
                0x02b67ffcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_3, 0x0u, 3.0f);
            return res_4;
        }
    } else {
        return 0x0u;
    }
}

void helper_NearCreateSelect_02787a8c(void* self) {
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x2du) = static_cast<u8>(0x0u);
}

void helper_NewRangeSelect_02787c3c(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_NewRangeSelect_02787ef0(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_4 != 0) {
                if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0)) {
                    botw::abi::call<void>(0x02787d48u, self, 0x0u);
                }
            }
        }
    }
}

void helper_NewRangeSelect_02787fa4(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1012c81cu>("WeaponIdx"));
        botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1012c814u>("FarDist"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1012c828u>("IsSelectEveryFrame"));
        botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                              key_0.ptr());
    }
}

f32 helper_NewRangeSelect_02788038(void* self) {
    const f32 val = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) +
            val);
}

u32 helper_NormalHumanEquipableShield_027885dc(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294df04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        return 0x0u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if ((((res_2 >> 0x1fu) & 0x1u) ^ 0x1u) == 0) {
            const u32 res_3 = botw::abi::call<u32>(
                0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
            return ((res_3 == 0u ? 32u : static_cast<u32>(__builtin_clz(res_3))) >> 0x5u);
        } else {
            return 0x0u;
        }
    }
}

void helper_NPCAttack_0278cc44(void* self) {
    botw::abi::call<void>(
        0x03713060u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x9u,
        180.0f, 0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012d2f4u>("\xe5\xbe\x8c\xe9\x80\x80"),
                          0x0u);
}

void helper_NPCAttack_0278ce30(void* self) {
    fieldAt<u8>(self, 0x4eu) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u)) |
         0x1000u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012d318u>("\xe6\x94\xbb\xe6\x92\x83"),
                          0x0u);
}

void helper_NPCAvoid_02790b20(void* self) {
    botw::abi::call<void>(0x02b41780u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012d7b8u>("\xe5\xb1\x88\xe3\x82\x80"),
                          0x0u);
}

void helper_NPCAvoid_02793984(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_NPCClerkRoot_02796e24(void* self, void* param_b) {
    return (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x0u)), 0x0u)) ^
              static_cast<u32>(fieldAt<be<u32>>(self, 0xcu))) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(param_b, 0x0u)), 0x0u)) ^
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0xcu)))))) >>
            0x5u);
}

void helper_NPCClerkRoot_02796ed4(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_NPCConfrontEnemy_0279bc90(void* self) {
    botw::abi::call<void>(0x0339bf38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(fieldAt<u8>(self, 0x4cu) != 0)) {
        if (!(fieldAt<u8>(self, 0x4du) != 0)) {
            if (fieldAt<u8>(self, 0x4fu) == 0) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0xb7cu) = 0x1u;
                botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x1u);
            } else {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0xb7cu) = 0x0u;
                botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x0u);
            }
        }
    }
    const u32 res =
        botw::abi::call<u32>(0x02950df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02950df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x030ea2ccu, self);
            return;
        } else {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x1012e740u>("\xe7\xb4\x8d\xe5\x88\x80"), 0x0u);
            return;
        }
    } else {
        if (fieldAt<u8>(self, 0x4cu) != 0) {
            const u32 res_3 = botw::abi::call<u32>(
                0x02950df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
            if (res_3 != 0) {
                botw::abi::call<void>(0x030ea2ccu, self);
                return;
            } else {
                botw::abi::call<void>(0x037b8284u, self,
                                      rodataStr<0x1012e740u>("\xe7\xb4\x8d\xe5\x88\x80"), 0x0u);
                return;
            }
        } else {
            if (fieldAt<u8>(self, 0x4du) != 0) {
                const u32 res_4 = botw::abi::call<u32>(
                    0x02950df8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                if (res_4 != 0) {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                } else {
                    botw::abi::call<void>(0x037b8284u, self,
                                          rodataStr<0x1012e740u>("\xe7\xb4\x8d\xe5\x88\x80"), 0x0u);
                    return;
                }
            } else {
                botw::abi::call<void>(0x0279b948u, self);
                return;
            }
        }
    }
}

void helper_NPCConfrontEnemy_0279cafc(void* self) {
    fieldAt<be<f32>>(self, 0x60u) = 600.0f;
    fieldAt<be<f32>>(self, 0x68u) = -1.0f;
    fieldAt<be<f32>>(self, 0x64u) = 600.0f;
    botw::abi::call<void>(0x0294c7ecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x0339c020u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0xb7cu) = 0x2u;
    botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0xb6cu) = 0x0u;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012e7c8u>("\xe6\xb0\x97\xe7\xb5\xb6"),
                          0x0u);
}

void helper_NPCConfrontEnemy_0279f084(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_NpcDemoRoot_027a08b4(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x18u), 0x2u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_NPCMamonoShopRoot_027a8160(void* self, u32 param_b) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)) ==
          0)) {
        const u32 res = aiCallWithName<u32>(
            0x03171cd8u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)),
            rodataStr<0x1012f890u>("Awake"));
        if (res != 0) {
            botw::abi::call<void>(0x031707e4u, res, param_b);
        }
        const u32 res_2 = aiCallWithName<u32>(
            0x03171cd8u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3d0u)),
            rodataStr<0x1012f898u>("AwakeLockOn"));
        if (res_2 != 0) {
            botw::abi::call<void>(0x031707e4u, res_2, param_b);
        }
    }
}

void helper_NPCMamonoShopRoot_027a8c50(void* self, u32 param_b, u32 param_c) {
    if (param_c == 0) {
        if (param_b == 0) {
            const u32 res =
                botw::abi::call<u32>(0x02b4166cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x9cu)));
            botw::abi::call<void>(
                0x0370ee34u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x3bu, res, 0x0u);
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x02b4166cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x98u)));
            botw::abi::call<void>(
                0x0370ee34u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x3bu, res_2, 0x0u);
        }
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x02b4166cu, static_cast<u32>(fieldAt<be<u32>>(self, 0xa0u)));
        botw::abi::call<void>(
            0x0370ee34u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x3bu, res_3, 0x0u);
    }
}

void helper_NPCMamonoShopRoot_027aa8cc(void* self) {
    botw::abi::call<void>(0x027a80d8u, self, 0x0u);
    botw::abi::call<void>(0x0294c5ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x194u)), 0xb34u)) &
         0x200000u) == 0) {
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x1012fa68u>("\xe8\xb5\xb7\xe3\x81\x8d\xe3\x82\x8b"), 0x0u);
    } else {
        botw::abi::call<void>(0x02b16f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x1012fa74u>("\xe3\x83\x99\xe3\x83\x83\xe3\x83\x89\xe3\x81\x8b\xe3\x82\x89"
                                   "\xe8\xb5\xb7\xe3\x81\x8d\xe3\x82\x8b"),
            0x0u);
    }
}

void helper_NPCMamonoShopRoot_027ab61c(void* self) {
    const f32 result = botw::abi::call<f32>(0x027aa94cu, self);
    botw::abi::call<void>(
        0x03713060u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x9u,
        result, 0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012fad0u>(
            "\xe8\xba\xab\xe4\xbd\x93\xe3\x82\x92\xe8\xb5\xb7\xe3\x81\x93\xe3\x81\x99"),
        0x0u);
}

void* helper_NPCMamonoShopRoot_027b04d8(void* self, void* param_b) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (self == nullptr)
            return nullptr;
    }
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
    fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
    return self;
}

u32 helper_NPCMamonoShopRoot_027b0528(void* self) {
    return (((fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x0u) ^
              botw::global_at<u8, 0x10263a00u>()) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x0u) ^
                                      botw::global_at<u8, 0x10263a00u>())))) >>
            0x5u);
}

u32 helper_NPCRoot_027bebb4(void* self) {
    virtualCall<void>(self, 0x4u, 2u);
    return static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
}

void* helper_NPCRoot_027bebf0(void* self, void* param_b) {
    if (self == nullptr) {
        self = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (self == nullptr)
            return nullptr;
    }
    fieldAt<gptr<void>>(self, 0x0u) = param_b;
    fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
    return self;
}

void helper_NPCRoot_027c0220(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_NPCRoot_027c047c(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_NPCRoot_027c0e38(void* self) {
    botw::abi::call<void>(0x02b41780u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10131580u>("\xe9\xa9\x9a\xe3\x81\x8f"),
                          0x0u);
}

void helper_NPCRoot_027c1744(void* self) {
    botw::abi::call<void>(0x02b41780u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    fieldAt<be<f32>>(self, 0x7cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x74u) = -1.0f;
    fieldAt<be<f32>>(self, 0x78u) = -1.0f;
    botw::abi::call<void>(0x0294c72cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1013159cu>(
            "\xe8\xbf\xbd\xe3\x81\x84\xe8\xa9\xb0\xe3\x82\x81\xe3\x82\x89\xe3\x82\x8c\xe3\x82\x8b"),
        0x0u);
}

u32 helper_NPCRoot_027c18bc(void* self) {
    return (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) ^
              0x3u) == 0u
                 ? 32u
                 : static_cast<u32>(
                       __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) ^
                                      0x3u)))) >>
            0x5u);
}

void helper_NPCRoot_027c212c(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) == 0)) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0xb7cu) = 0x2u;
        botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u);
    }
    fieldAt<be<f32>>(self, 0x8cu) = 600.0f;
    fieldAt<be<f32>>(self, 0x94u) = -1.0f;
    fieldAt<be<f32>>(self, 0x90u) = 600.0f;
    botw::abi::call<void>(0x0294c72cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x0294c7ecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10131654u>("\xe6\xb0\x97\xe7\xb5\xb6"),
                          0x0u);
}

void helper_NPCRoot_027c42d4(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_NPCSurprised_027c77a4(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_NPCTravelerRoot_027d1b60(void* self, void* param_b) {
    if (fieldAt<u8>(param_b, 0x81u) == 0) {
        auto* res = botw::abi::call<void*>(
            0x033a6198u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x84u)) + 0x20u);
        fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
        fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
        fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
        return;
    } else {
        if (fieldAt<u8>(param_b, 0x80u) == 0) {
            auto* res_2 = botw::abi::call<void*>(
                0x033a6198u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x84u)) + 0x20u);
            fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u));
            fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x4u));
            fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x8u));
            return;
        } else {
            void* res_3;
            {
                botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10133384u>(""));
                res_3 = botw::abi::call<void*>(
                    0x0339a630u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                    (reinterpret_cast<u8*>(param_b) + 0x58u), key_0.ptr(), 0x0u);
            }
            if (res_3 == 0) {
                auto* res_4 = botw::abi::call<void*>(
                    0x033a6198u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x84u)) + 0x20u);
                fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res_4, 0x0u));
                fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res_4, 0x4u));
                fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res_4, 0x8u));
                return;
            } else {
                fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res_3, 0x38u));
                fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res_3, 0x3cu));
                fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res_3, 0x40u));
                return;
            }
        }
    }
}

void helper_NPCTravelerRoot_027d1d68(void* self) {
    botw::abi::call<void>(0x0294c5ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x027c4f78u, self, 0x0u);
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0xb34u)) &
         0x200000u) == 0) {
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x10133398u>("\xe8\xb5\xb7\xe3\x81\x8d\xe3\x82\x8b"), 0x0u);
    } else {
        botw::abi::call<void>(0x02b16f58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x101333a4u>("\xe3\x83\x99\xe3\x83\x83\xe3\x83\x89\xe3\x81\x8b\xe3\x82\x89"
                                   "\xe8\xb5\xb7\xe3\x81\x8d\xe3\x82\x8b"),
            0x0u);
    }
}

void helper_NPCTravelerRoot_027d259c(void* self, void* param_b) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10133450u>(""));
        res = botw::abi::call<u32>(0x0339a630u, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                                   (reinterpret_cast<u8*>(param_b) + 0x58u), key_0.ptr(), 0x0u);
    }
    if (res == 0) {
        fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
        fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
        fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
        return;
    } else {
        botw::abi::call<void>(0x031380f0u, self, res);
        return;
    }
}

u32 helper_OctarockBattle_027d8720(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_OctarockReaction_027db260(void* self, u32 param_b) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) == 0)) {
        botw::abi::call<void>(0x027db084u, self);
    }
    botw::abi::call<void>(0x025a1ed0u, self, param_b);
}

void helper_OctarockRoot_027dc598(void* self) {
    auto* res = botw::abi::call<void*>(0x02c19614u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x101348d8u>("HeadBody"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x0348799cu, res_2);
    }
}

void helper_OctarockRoot_027dce18(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x101346d8u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101346e0u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_OctarockRoot_027dce8c(void* self) {
    auto* res = botw::abi::call<void*>(0x02c19614u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x101349d8u>("HeadBody"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x03487920u, res_2);
    }
}

void helper_OctarockRoot_027dd170(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(self, 0x0u) = 0x10263a00u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(res, 0x0u) = 0x10263a00u;
        }
    }
}

void helper_OctarockRoot_027dd38c(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_OctarockRoot_027dd5a0(void* self, u32 param_b) {
    if (self != 0) {
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_OctarockServiceHideWait_027dd9b8(void* self) {
    if (!(fieldAt<u8>(self, 0x38u) == 0)) {
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x10134be8u>("AutoAimHidden"));
    }
    if (!(fieldAt<u8>(self, 0x39u) != 0)) {
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x10134be0u>("AutoAim"));
    }
}

void helper_OctarockServiceHideWait_027ddb68(void* self) {
    aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x10134c28u>("AutoAimHidden"));
    aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x10134c20u>("AutoAim"));
}

void helper_OctarockServiceHideWait_027ddbd8(u32 self) {
    botw::abi::call<void>(0x027ddb68u, self);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10134c38u>("\xe9\xa3\x9b\xe3\x81\xb3\xe5\x87\xba\xe3\x81\x99"), 0x0u);
}

void helper_OctarockServiceHideWait_027ddcb8(u32 self) {
    botw::abi::call<void>(0x027ddc70u, self, 0x0u);
    botw::abi::call<void>(0x027ddca0u, self);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10134c58u>("\xe9\x9a\xa0\xe3\x82\x8c\xe3\x82\x8b"), 0x0u);
}

void helper_OctarockWaterWait_027deec8(void* self) {
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10134ea8u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

u32 helper_OneMemoryMagicBattle_027e3bc8(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_OnEnterEventModeSelect_027e4124(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10135ca0u>("\xe3\x83\x8a\xe3\x83\x93\xe3\x83\xa1\xe3\x83\x83\xe3\x82\xb7\xe3"
                               "\x83\xa5\xe7\x84\xa1\xe3\x81\x97"),
        param_b);
}

void helper_OnEnterEventModeSelect_027e4134(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10135cbcu>("\xe3\x83\x8a\xe3\x83\x93\xe3\x83\xa1\xe3\x83\x83\xe3\x82\xb7\xe3"
                               "\x83\xa5\xe6\x9c\x89\xe3\x82\x8a"),
        param_b);
}

void helper_PartHaveSelect_027e568c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1013629cu>("\xe3\x83\x91\xe3\x83\xbc\xe3\x83\x84\xe7\x84\xa1"), param_b);
}

void helper_PartHaveSelect_027e569c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101362acu>("\xe3\x83\x91\xe3\x83\xbc\xe3\x83\x84\xe6\x9c\x89"), param_b);
}

void helper_PartsSleepSelect_027e6e38(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x101368a8u>("\xe9\x80\x9a\xe5\xb8\xb8\xe5\xbe\x85\xe6\xa9\x9f"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (!((res ^ 0x1u) == 0)) {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x101368a8u>("\xe9\x80\x9a\xe5\xb8\xb8\xe5\xbe\x85\xe6\xa9\x9f"), 0x0u);
    }
}

void helper_PickShootItemRoot_027e7984(void* self) {
    botw::abi::call<void>(0x0339d744u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xffffffdfu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10136a44u>("\xe6\x89\x80\xe6\x8c\x81"),
                          0x0u);
}

void helper_PrevSomeASSelect_027ec76c(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(self, 0x0u) = 0x10263a00u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(res, 0x0u) = 0x10263a00u;
        }
    }
}

void helper_PreyDropItemRoot_027ef02c(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10138868u>("\xe5\xbc\xb7\xe5\x88\xb6\xe6\xb6\x88\xe5\x8e\xbb"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x027fd0b0u, self);
    }
}

void helper_PreyDropItemRoot_027ef084(void* self) {
    if (!(fieldAt<u8>(self, 0x164u) == 0)) {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x168u))) >=
              static_cast<s32>(static_cast<u32>(
                  fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x14cu)), 0x0u))))) {
            botw::abi::call<void>(0x033a01f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            fieldAt<be<u32>>(self, 0x168u) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x168u)) + 0x1u);
            if (!(static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x168u)) + 1)) >=
                  static_cast<s32>(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x14cu)), 0x0u))))) {
                botw::abi::call<void>(0x027eed00u, self);
            }
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) ==
          0)) {
        botw::abi::call<void>(
            0x0313bb18u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)),
            0x11u, 0x1u);
    }
    botw::abi::call<void>(0x027fd550u, self);
}

u32 helper_PreyNormal_027f0d18(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x0378da88u, param_b);
    if (res == 0) {
        return 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x03396c90u, param_b);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x033969b8u, param_b);
            if (res_3 == 0) {
                const u32 res_4 = botw::abi::call<u32>(0x0339843cu, param_b);
                if (res_4 == 0) {
                    const u32 res_5 = botw::abi::call<u32>(0x03396390u, param_b);
                    if (res_5 == 0) {
                        const u32 res_6 = botw::abi::call<u32>(0x03396670u, param_b);
                        if (res_6 == 0) {
                            const u32 res_7 = botw::abi::call<u32>(0x0339822cu, param_b);
                            if (res_7 == 0) {
                                return 0x3u;
                            } else {
                                return 0x1u;
                            }
                        } else {
                            return 0x2u;
                        }
                    } else {
                        return 0x4u;
                    }
                } else {
                    return 0x5u;
                }
            } else {
                return 0x6u;
            }
        } else {
            return 0x7u;
        }
    }
}

u32 helper_PreyNormal_027f0e4c(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) == 0) {
        return 0x1057f3c4u;
    } else {
        return (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) + 0x844u);
    }
}

void helper_PreyNormal_027f15c4(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) == 0)) {
        botw::abi::call<void>(0x0378da14u,
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) + 0x844u));
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x8b0u) = 0x0u;
        fieldAt<be<u32>>(self, 0x94u) = 0x0u;
        fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
        fieldAt<be<u32>>(self, 0x88u) = 0xffffffffu;
        fieldAt<be<u32>>(self, 0x90u) = 0x0u;
    }
}

u32 helper_PreyNormal_027f2f28(u32 self, void* param_b) {
    if (param_b != 0) {
        const u32 res =
            botw::abi::call<u32>(0x027f0d18u, self, (reinterpret_cast<u8*>(param_b) + 0x4u));
        return res;
    } else {
        return 0x0u;
    }
}

u32 helper_PreyNormal_027f7388(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x8000000u) != 0) {
        return 0x0u;
    } else {
        if (fieldAt<u8>(self, 0x10au) == 0) {
            const u32 res = botw::abi::call<u32>(0x027f6e2cu, self);
            if (res == 0) {
                const u32 res_2 = botw::abi::call<u32>(0x027f6f20u, self);
                if (res_2 == 0) {
                    const u32 res_3 = botw::abi::call<u32>(0x027f70dcu, self);
                    if (res_3 == 0) {
                        const u32 res_4 = botw::abi::call<u32>(0x027f7128u, self);
                        if (res_4 == 0) {
                            const u32 res_5 = virtualCall<u32>(self, 0xcu, 41u);
                            if (res_5 == 0) {
                                return 0x0u;
                            } else {
                                fieldAt<be<u32>>(self, 0x98u) = 0x6u;
                                return 0x1u;
                            }
                        } else {
                            fieldAt<be<u32>>(self, 0x98u) = 0x5u;
                            return 0x1u;
                        }
                    } else {
                        fieldAt<be<u32>>(self, 0x98u) = 0x4u;
                        return 0x1u;
                    }
                } else {
                    fieldAt<be<u32>>(self, 0x98u) = 0x3u;
                    return 0x1u;
                }
            } else {
                fieldAt<be<u32>>(self, 0x98u) = 0x2u;
                return 0x1u;
            }
        } else {
            const u32 res_6 = botw::abi::call<u32>(0x027f662cu, self);
            if (res_6 != 0) {
                fieldAt<be<u32>>(self, 0x98u) = 0x1u;
                return 0x1u;
            } else {
                const u32 res_7 = botw::abi::call<u32>(0x027f6cf4u, self);
                if (res_7 == 0) {
                    const u32 res_8 = botw::abi::call<u32>(0x027f6e2cu, self);
                    if (res_8 == 0) {
                        const u32 res_9 = botw::abi::call<u32>(0x027f6f20u, self);
                        if (res_9 == 0) {
                            const u32 res_10 = botw::abi::call<u32>(0x027f70dcu, self);
                            if (res_10 == 0) {
                                const u32 res_11 = botw::abi::call<u32>(0x027f7128u, self);
                                if (res_11 == 0) {
                                    const u32 res_12 = virtualCall<u32>(self, 0xcu, 41u);
                                    if (res_12 == 0) {
                                        return 0x0u;
                                    } else {
                                        fieldAt<be<u32>>(self, 0x98u) = 0x6u;
                                        return 0x1u;
                                    }
                                } else {
                                    fieldAt<be<u32>>(self, 0x98u) = 0x5u;
                                    return 0x1u;
                                }
                            } else {
                                fieldAt<be<u32>>(self, 0x98u) = 0x4u;
                                return 0x1u;
                            }
                        } else {
                            fieldAt<be<u32>>(self, 0x98u) = 0x3u;
                            return 0x1u;
                        }
                    } else {
                        fieldAt<be<u32>>(self, 0x98u) = 0x2u;
                        return 0x1u;
                    }
                } else {
                    fieldAt<be<u32>>(self, 0x98u) = 0x1u;
                    return 0x1u;
                }
            }
        }
    }
}

void helper_PreyReaction_027f9b40(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    if (res != 0) {
        fieldAt<be<u32>>(res, 0x0u) = 0x0u;
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101394d8u>("\xe6\xad\xbb\xe4\xba\xa1"),
                          0x0u);
}

void helper_PreyRoot_027fc090(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 134u);
    if (res != 0) {
        fieldAt<be<u32>>(res, 0x4u) = 0x0u;
    }
    botw::abi::call<void>(0x03797a04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u, 0x0u,
                          0x0u);
}

void helper_PreyRoot_027fc504(void* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x7cu));
}

u32 helper_PreyRoot_027fcb98(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    if (res == 0) {
        return 0x0u;
    } else {
        auto* res_2 =
            botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            return 0x0u;
        } else {
            if ((static_cast<u16>(fieldAt<be<u16>>(res_2, 0xe6u)) & 0x4u) == 0) {
                if ((static_cast<u16>(fieldAt<be<u16>>(res_2, 0xe6u)) & 0x10u) == 0) {
                    return 0x0u;
                } else {
                    if ((static_cast<u16>(fieldAt<be<u16>>(res_2, 0xe6u)) & 0x4u) != 0) {
                        return 0x0u;
                    } else {
                        return 0x1u;
                    }
                }
            } else {
                if (static_cast<s32>(fieldAt<u8>((reinterpret_cast<u8*>(res_2) + 0x14cu), 0xcu)) ==
                    1) {
                    return 0x1u;
                } else {
                    if ((static_cast<u16>(fieldAt<be<u16>>(res_2, 0xe6u)) & 0x10u) == 0) {
                        return 0x0u;
                    } else {
                        if ((static_cast<u16>(fieldAt<be<u16>>(res_2, 0xe6u)) & 0x4u) != 0) {
                            return 0x0u;
                        } else {
                            return 0x1u;
                        }
                    }
                }
            }
        }
    }
}

void helper_PreyRoot_027fcf04(void* self, u32 param_b, u32 param_c) {
    if (param_c == 0) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0xa0cu) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0xa0cu)) &
             (~param_b));
        return;
    } else {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0xa0cu) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0xa0cu)) |
             param_b);
        return;
    }
}

void helper_PreyRoot_027fcfc8(void* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xf7ffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10139a28u>("\xe6\x89\x80\xe6\x8c\x81"),
                          0x0u);
}

void helper_PreyRoot_027fd4d0(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    if (res == 0) {
        botw::abi::call<void>(0x027fc0f0u, self);
        return;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res, 0x0u))) > 0) {
            botw::abi::call<void>(0x027fc0f0u, self);
            return;
        } else {
            virtualCall<void>(self, 0xcu, 44u);
            return;
        }
    }
}

void helper_PriestBossActorEnemyRoot_027ffab4(void* self) {
    const u32 res = botw::abi::call<u32>(0x027ff7a4u, self);
    if (res != 0) {
        auto* res_2 = botw::abi::call<void*>(0x027ff7a4u, self);
        fieldAt<be<u32>>(self, 0x138u) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x28u));
        fieldAt<be<u32>>(self, 0x164u) =
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x164u)) & (~0x2u));
    }
}

void helper_PriestBossActorEnemyRoot_027ffb14(void* self, u32 param_b) {
    fieldAt<be<u32>>(self, 0x164u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x164u)) & (~0x4u));
    const u32 res = botw::abi::call<u32>(0x027ff7a4u, self);
    if (res == 0) {
        botw::abi::call<void>(0x025e8908u, self, param_b);
        return;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 44u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x025e8908u, self, param_b);
            return;
        } else {
            auto* res_3 = botw::abi::call<void*>(0x027ff7a4u, self);
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x138u)) ==
                static_cast<u32>(fieldAt<be<u32>>(res_3, 0x28u))) {
                botw::abi::call<void>(0x025e8908u, self, param_b);
                return;
            } else {
                botw::abi::call<void>(0x027ffab4u, self);
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1013a368u>(
                        "\xe3\x83\x95\xe3\x82\xa7\xe3\x82\xa4\xe3\x82\xba\xe9\x96\x8b\xe5\xa7\x8b"),
                    0x0u);
                return;
            }
        }
    }
}

u32 helper_PriestBossActorEnemyRoot_027ffbe4(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x130u)), 0x0u) == 0) {
        const u32 res = botw::abi::call<u32>(0x027ff7a4u, self);
        const u32 res_2 =
            botw::abi::call<u32>(0x02b51108u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res);
        return res_2;
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0x4000000u) != 0) {
            return 0x1u;
        } else {
            auto* res_3 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
            if (res_3 == 0) {
                const u32 res_4 = botw::abi::call<u32>(0x027ff7a4u, self);
                const u32 res_5 = botw::abi::call<u32>(
                    0x02b51108u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_4);
                return res_5;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_3, 0x0u))) > 0) {
                    const u32 res_6 = botw::abi::call<u32>(0x027ff7a4u, self);
                    const u32 res_7 = botw::abi::call<u32>(
                        0x02b51108u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_6);
                    return res_7;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

u32 helper_PriestBossActorEnemyRoot_027ffc7c(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1013a37cu>(
            "\xe3\x83\x95\xe3\x82\xa7\xe3\x82\xa4\xe3\x82\xba\xe9\x96\x8b\xe5\xa7\x8b"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        return 0x0u;
    } else {
        auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 44u);
        if (res_3 != 0) {
            botw::abi::call<void>(0x030ea2ccu, res_2);
            return 0x0u;
        } else {
            const u32 res_4 = virtualCall<u32>(res_2, 0xcu, 4u);
            if (res_4 != 0) {
                botw::abi::call<void>(0x030ea2ccu, res_2);
                return 0x0u;
            } else {
                const u32 res_5 = virtualCall<u32>(res_2, 0xcu, 3u);
                if (res_5 != 0) {
                    botw::abi::call<void>(0x030ea2ccu, res_2);
                    return 0x0u;
                } else {
                    const u32 res_6 = virtualCall<u32>(res_2, 0xcu, 5u);
                    if (res_6 == 0) {
                        return 0x1u;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, res_2);
                        return 0x0u;
                    }
                }
            }
        }
    }
}

void helper_PriestBossActorEnemyRoot_02800a08(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1013a248u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1013a250u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_PriestBossActorGiantFouthRoot_02801620(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x14u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossActorGiantRoot_0280292c(void* self, u32 param_b) {
    botw::abi::call<void>(
        0x02b50dacu, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)));
}

void helper_PriestBossActorGiantRoot_02804eb0(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

u32 helper_PriestBossActorNormalMode_02805bfc(void* self) {
    const u32 res = botw::abi::call<u32>(0x027fe888u, self);
    if (res != 0) {
        return botw::abi::call<u32>(0x02b489f4u, res,
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    return 1u;
}

f32 helper_PriestBossActorNormalMode_02805fa8(void* self) {
    const u32 res = botw::abi::call<u32>(0x02805864u, self);
    if (res != 0) {
        return 0.0f;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0xd0u))) == 9) {
            return 0.0f;
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x02805f2cu, self);
            if (res_2 == 0) {
                return 0.0f;
            } else {
                return 1.0f;
            }
        }
    }
}

void helper_PriestBossActorNormalMode_028070ac(void* self) {
    const u32 res = botw::abi::call<u32>(0x027fe888u, self);
    if (res != 0) {
        botw::abi::call<void>(0x02b48c44u, res, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
}

void helper_PriestBossActorPhaseSecondStart_0280bccc(void* self) {
    const u32 res = botw::abi::call<u32>(0x0280bc48u, self);
    if (res != 0) {
        botw::abi::call<void>(0x02b48c44u, res, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
}

u32 helper_PriestBossActorPhaseSecondStart_0280bd08(void* self) {
    const u32 res = botw::abi::call<u32>(0x0280bc48u, self);
    if (res != 0) {
        return botw::abi::call<u32>(0x02b489f4u, res,
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    return 1u;
}

u32 helper_PriestBossCircleFormationRush_02810e0c(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1013c714u>("\xe9\x99\xa3\xe5\xbd\xa2\xe4\xbd\x9c\xe6\x88\x90\xe5\xbe\x8c"
                                   "\xe5\xbe\x85\xe6\xa9\x9f"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    return res == 0 ? botw::abi::call<u32>(0x0281c318u, self) : 0u;
}

u32 helper_PriestBossCircleFormationShoot_02811fa0(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1013c9bcu>("\xe9\x99\xa3\xe5\xbd\xa2\xe4\xbd\x9c\xe6\x88\x90\xe5\xbe\x8c"
                                   "\xe5\xbe\x85\xe6\xa9\x9f"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    return res == 0 ? botw::abi::call<u32>(0x0281c318u, self) : 0u;
}

void helper_PriestBossCloneBulletRoot_028149f0(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x14u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_PriestBossEyeBeam_028175d0(void* self) {
    if (fieldAt<u8>(self, 0x5cu) == 0) {
        return 0x0u;
    } else {
        fieldAt<u8>(self, 0x5cu) = static_cast<u8>(0x0u);
        return 0x1u;
    }
}

void helper_PriestBossEyeBeam_028175f8(u32 self, void* param_b) {
    if (param_b != 0) {
        fieldAt<be<u32>>(param_b, 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(param_b, 0x0u) = 0x1013d238u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(res, 0x0u) = 0x1013d238u;
        }
    }
}

void helper_PriestBossEyeBeamFourth_02817770(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344ae90u, res, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res, 0x10549dd0u);
    }
}

u32 helper_PriestBossEyeBeamFourth_02818bb0(void* self) {
    if (fieldAt<u8>(self, 0x5cu) == 0) {
        return 0x0u;
    } else {
        fieldAt<u8>(self, 0x5cu) = static_cast<u8>(0x0u);
        return 0x1u;
    }
}

void helper_PriestBossEyeBeamFourth_02818cd4(u32 self, void* param_b) {
    if (param_b != 0) {
        fieldAt<be<u32>>(param_b, 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(param_b, 0x0u) = 0x1013d690u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(res, 0x0u) = 0x1013d690u;
        }
    }
}

void helper_PriestBossEyeBeamStandAim_02818e0c(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344ae90u, res, 0x10549dd0u);
        botw::abi::call<void>(0x0344afc8u, res, 0x10549dd0u);
    }
}

u32 helper_PriestBossEyeBeamThird_0281a9b8(void* self) {
    if (fieldAt<u8>(self, 0x5cu) == 0) {
        return 0x0u;
    } else {
        fieldAt<u8>(self, 0x5cu) = static_cast<u8>(0x0u);
        return 0x1u;
    }
}

void helper_PriestBossEyeBeamThird_0281aadc(u32 self, void* param_b) {
    if (param_b != 0) {
        fieldAt<be<u32>>(param_b, 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(param_b, 0x0u) = 0x1013dbd8u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(res, 0x0u) = 0x1013dbd8u;
        }
    }
}

void helper_PriestBossFastWarpAttack_0281b388(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_PriestBossFastWarpAttack_0281b544(void* self, void* param_b) {
    fieldAt<be<f32>>(param_b, 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u));
    fieldAt<be<f32>>(param_b, 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x4u));
    fieldAt<be<f32>>(param_b, 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x8u));
}

void helper_PriestBossGiantDeadSelector_0281d0a0(void* self) {
    auto* res = botw::abi::call<void*>(0x02c19610u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 =
        botw::abi::call<u32>(0x037a7ef0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)));
    if (res_2 != 0) {
        botw::abi::call<void>(0x034a9b38u, res_2);
    }
}

void helper_PriestBossGiantEnemyRoot_0281eaf4(void* self) {
    if (fieldAt<u8>(self, 0x120u) != 0) {
        botw::abi::call<void>(0x02800024u, self);
        return;
    } else {
        const u32 res = botw::abi::call<u32>(0x027ff7a4u, self);
        if (res == 0) {
            botw::abi::call<void>(0x02800024u, self);
            return;
        } else {
            auto* res_2 = botw::abi::call<void*>(0x027ff7a4u, self);
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_2, 0x28u))) != 3) {
                botw::abi::call<void>(0x02800024u, self);
                return;
            } else {
                const u32 res_3 = virtualCall<u32>(self, 0xcu, 51u);
                if (res_3 != 0) {
                    botw::abi::call<void>(0x02800024u, self);
                    return;
                } else {
                    virtualCall<void>(self, 0xcu, 44u);
                    return;
                }
            }
        }
    }
}

u32 helper_PriestBossGiantEnemyRoot_0281eb98(void* self) {
    if (fieldAt<u8>(self, 0x120u) != 0) {
        return 0x1u;
    } else {
        const u32 res = botw::abi::call<u32>(0x027ff7a4u, self);
        if (res == 0) {
            return 0x0u;
        } else {
            auto* res_2 = botw::abi::call<void*>(0x027ff7a4u, self);
            if (static_cast<u32>(fieldAt<be<u32>>(res_2, 0x28u)) == 0x2u) {
                return 0x1u;
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(res_2, 0x28u)) != 0x3u) {
                    return 0x0u;
                } else {
                    auto* res_3 =
                        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
                    if (res_3 == 0) {
                        return 0x0u;
                    } else {
                        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_3, 0x0u))) > 0) {
                            return 0x0u;
                        } else {
                            return 0x1u;
                        }
                    }
                }
            }
        }
    }
}

void helper_PriestBossGiantEnemyRoot_0281ec80(void* self) {
    if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x20u) == 0) {
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1013e930u>("LockOn"));
        return;
    } else {
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1013e930u>("LockOn"));
        return;
    }
}

void helper_PriestBossGiantEnemyRoot_0281ed88(void* self, void* param_b, void* param_c) {
    fieldAt<gptr<void>>(self, 0x30u) = param_b;
    fieldAt<be<u32>>(self, 0x34u) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
    fieldAt<be<u32>>(self, 0x38u) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
}

void helper_PriestBossGiantEnemyRoot_0281eda0(void* self, void* param_b, void* param_c) {
    fieldAt<gptr<void>>(self, 0x40u) = param_b;
    fieldAt<be<u32>>(self, 0x44u) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
    fieldAt<be<u32>>(self, 0x48u) = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
}

void helper_PriestBossGiantEnemyRoot_0281f524(void* self) {
    const u32 res = botw::abi::call<u32>(0x027ff7a4u, self);
    botw::abi::call<void>(0x02b512f8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res);
}

void helper_PriestBossGiantEnemyRoot_02820920(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1013e72cu>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1013e734u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_PriestBossGiantReaction_02820cd4(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1013ec70u>(
            "\xe3\x82\xa6\xe3\x83\xab\xe3\x83\x9c\xe3\x82\xb6\xe3\x81\xae\xe6\x80\x92\xe3\x82\x8a"),
        param_b);
}

void helper_PriestBossGiantReaction_02820ce4(void* self) {
    if (fieldAt<u8>(self, 0x50u) == 0) {
        const u32 res = botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x40u));
        if (res != 0) {
            botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x40u));
        }
        return;
    } else {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) == 0) {
            const u32 res_2 =
                botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x40u));
            if (res_2 != 0) {
                botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x40u));
            }
            return;
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x40u));
            if (res_3 != 0)
                return;
            botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x1013ec88u, 0x2u, (reinterpret_cast<u8*>(self) + 0x40u));
            return;
        }
    }
}

void helper_PriestBossGiantStageRotRoot_02823310(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x36cu)) == 0x1u) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x358u));
        if (static_cast<f32>(fieldAt<be<f32>>(self, 0x358u)) > 1.1920929e-07f) {
            botw::abi::call<void>(0x02822f5cu, self);
            return;
        } else {
            fieldAt<be<u32>>(self, 0x36cu) = 0x2u;
            return;
        }
    } else {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x36cu)) == 0x2u))
            return;
        const u32 res = botw::abi::call<u32>(0x028231c8u, self);
        if (res != 0) {
            fieldAt<be<u32>>(self, 0x36cu) = 0x3u;
        }
        return;
    }
}

void helper_PriestBossGiantStageRotRoot_02823f08(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1cu));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossIronBallRoot_02827524(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossIronBallRoot_02827574(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x1cu));
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossIronBallRoot_02829c34(void* self) {
    auto* res = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x1013fc20u>("AtkBody"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x02c19bfcu, res_2);
        botw::abi::call<void>(0x02c1a140u, res_2, 0x0u);
    }
}

void helper_PriestBossIronBallRoot_02829df0(void* self) {
    auto* res = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x1013fc30u>("AtkBodyPlayer"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x02c19bfcu, res_2);
        botw::abi::call<void>(0x02c1a140u, res_2, 0x0u);
    }
}

void helper_PriestBossIronBallRoot_02829fb8(void* self) {
    botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          static_cast<u32>(botw::global_at<be<u32>, 0x10463308u>()), 0x2u, 0x0u);
    botw::abi::call<void>(0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x0282818cu, self);
}

void helper_PriestBossIronBallRoot_0282a00c(void* self) {
    botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          static_cast<u32>(botw::global_at<be<u32>, 0x1046330cu>()), 0x2u, 0x0u);
    botw::abi::call<void>(0x0378a24cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x0282818cu, self);
}

void helper_PriestBossLineFormationFall_0282c6a4(u32 self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x101402fcu>("\xe6\x94\xbb\xe6\x92\x83"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res == 0) {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10140304u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                              0x0u);
    }
}

void helper_PriestBossLineFormationFall_0282c708(void* self, u32 param_b) {
    if (param_b != 0) {
        botw::abi::call<void>(0x02b482e0u, param_b, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(0x0281c000u, self, param_b);
    }
}

void helper_PriestBossMakeClone_0282fcc8(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x14u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossMeta_0283020c(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0420cd64u, self, 0x5u, 0x8u, 0x28301f8u, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossNormalReaction_0283342c(u32 self, u32 param_b) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10141358u>(
            "\xe3\x82\xa6\xe3\x83\xab\xe3\x83\x9c\xe3\x82\xb6\xe3\x81\xae\xe6\x80\x92\xe3\x82\x8a"),
        param_b);
}

void helper_PriestBossNormalReaction_0283343c(void* self) {
    if (fieldAt<u8>(self, 0x6cu) == 0) {
        const u32 res = botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x5cu));
        if (res != 0) {
            botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x5cu));
        }
        return;
    } else {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u) == 0) {
            const u32 res_2 =
                botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x5cu));
            if (res_2 != 0) {
                botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x5cu));
            }
            return;
        } else {
            const u32 res_3 =
                botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x5cu));
            if (res_3 != 0)
                return;
            botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x10141370u, 0x2u, (reinterpret_cast<u8*>(self) + 0x5cu));
            return;
        }
    }
}

void helper_PriestBossPhase_02834c08(void* self, u32 param_b) {
    if (param_b == 0) {
        fieldAt<be<u16>>(self, 0x34u) =
            static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x34u)) & (~0x10u)));
        return;
    } else {
        fieldAt<be<u16>>(self, 0x34u) =
            static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x34u)) | 0x10u));
        return;
    }
}

void helper_PriestBossPhaseFinish_02836530(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_PriestBossPhaseFinish_02836670() {
    const u32 res = botw::abi::call<u32>(0x0351a68cu);
    if (res != 0) {
        botw::abi::call<void>(0x03531d94u, res);
    }
}

void helper_PriestBossPhaseFinish_028366e0() {
    const u32 res = botw::abi::call<u32>(0x02e18010u, 0x0u);
    if (res == 0) {
        botw::abi::call<void>(0x02e18020u, 0x1u, 0x0u);
    }
}

void helper_PriestBossPhaseFirst_02837620(void* self) {
    if (self != 0) {
        fieldAt<be<u32>>(self, 0x4u) = 0x0u;
        fieldAt<be<u32>>(self, 0x0u) = 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x8u);
        if (res != 0) {
            fieldAt<be<u32>>(res, 0x4u) = 0x0u;
            fieldAt<be<u32>>(res, 0x0u) = 0x0u;
        }
    }
}

void helper_PriestBossPhaseSecond_0283a9b8(void* self) {
    auto* res = botw::abi::call<void*>(0x02b62a40u);
    fieldAt<be<f32>>(self, 0xd8u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x0u));
    fieldAt<be<f32>>(self, 0xdcu) = static_cast<f32>(fieldAt<be<f32>>(res, 0x4u));
    fieldAt<be<u32>>(self, 0x368u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x368u)) | 0x1u);
    fieldAt<be<f32>>(self, 0xe0u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x8u));
    botw::abi::call<void>(0x02b50928u, (reinterpret_cast<u8*>(self) + 0xd4u));
    botw::abi::call<void>(0x02b4e4b0u, (reinterpret_cast<u8*>(self) + 0x370u));
}

void helper_PriestBossShadowCloneEnemyRoot_0283c3fc(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x14u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossShadowCloneEnemyRoot_0283c488(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10142a50u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10142a58u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_PriestBossShadowCloneThrow_0283ec28(void* self, u32 param_b) {
    if (self != 0) {
        if (!((reinterpret_cast<u8*>(self) + 0x10u) == 0)) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x14u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossShadowCloneThrow_0283ec90(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x14u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_PriestBossSlowWarpMove_02840020(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_RailMoveObject_0284610c(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    fieldAt<be<u32>>(self, 0x34u) = res;
    if (res != 0) {
        fieldAt<u8>(self, 0x44u) = static_cast<u8>(0x0u);
        const u32 res_2 =
            botw::abi::call<u32>(0x0314dae8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
        fieldAt<be<u32>>(self, 0x38u) = res_2;
    }
}

void helper_RailMoveObject_02846ecc(void* self) {
    auto* res = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x1014431cu>("AtkBody"));
    if (res_2 == 0)
        return;
    const u32 res_3 = botw::abi::call<u32>(0x03485c18u, res_2);
    if (res_3 == 0) {
        botw::abi::call<void>(0x03486cd4u, res_2,
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0x1u);
        return;
    } else {
        botw::abi::call<void>(0x03489a80u, res_2,
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u),
                              1.1920929e-07f);
        return;
    }
}

void helper_RailMoveObject_02847630(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x033aafe8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    fieldAt<be<u32>>(self, 0x30u) = res;
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0314dae8u, res);
        fieldAt<be<u32>>(self, 0x34u) = res_2;
    }
}

void helper_RailMoveRemains_0284aeb8(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x02848cb0u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_RailMoveRemains_0284af88(void* self) {
    botw::abi::call<void>(0x02849d20u, self);
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10144b7cu>("IsAllowRotAxisX"));
        botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x50u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10144b8cu>("DungeonName"));
        botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x54u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10144b98u>("RailName"));
        botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x5cu),
                              key_0.ptr());
    }
}

void helper_RailMoveRndIgnrStopPlayAS_0284b4d8(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_RandomSelectThreeAction_0284cb04(void* self, u32 param_b) {
    fieldAt<be<u32>>(self, 0x2cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) + 0x1u);
    fieldAt<be<u32>>(self, 0x34u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) + 0x1u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101453a0u>("\xe8\xa1\x8c\xe5\x8b\x95\xef\xbc\xa1"), param_b);
}

void helper_RandomSelectThreeAction_0284cb34(void* self, u32 param_b) {
    fieldAt<be<u32>>(self, 0x30u) = 0x0u;
    fieldAt<be<u32>>(self, 0x2cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0x1u);
    fieldAt<be<u32>>(self, 0x34u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) + 0x1u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101453acu>("\xe8\xa1\x8c\xe5\x8b\x95\xef\xbc\xa2"), param_b);
}

void helper_RandomSelectThreeAction_0284cb64(void* self, u32 param_b) {
    fieldAt<be<u32>>(self, 0x2cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0x1u);
    fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    fieldAt<be<u32>>(self, 0x30u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) + 0x1u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101453b8u>("\xe8\xa1\x8c\xe5\x8b\x95\xef\xbc\xa3"), param_b);
}

void helper_RandomSelectThreeAction_0284d504(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 == 0) {
        auto* res_3 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_4 = virtualCall<u32>(res_3, 0xcu, 3u);
        if (res_4 != 0) {
            botw::abi::call<void>(0x030ea2e0u, self);
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2ccu, self);
        return;
    }
}

void helper_RandomSelectThreeAction_0284d618(void* self, u32 param_b) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u))) > 0) {
        fieldAt<be<u32>>(self, 0x28u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x101456ecu>("\xe8\xa1\x8c\xe5\x8b\x95\xef\xbc\xa1"),
                              param_b);
        return;
    } else {
        fieldAt<be<u32>>(self, 0x28u) = 0x1u;
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x101456ecu>("\xe8\xa1\x8c\xe5\x8b\x95\xef\xbc\xa1"),
                              param_b);
        return;
    }
}

void helper_RandomSelectThreeAction_0284d650(void* self, u32 param_b) {
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u))) < 0) {
        fieldAt<be<u32>>(self, 0x28u) =
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x101456f8u>("\xe8\xa1\x8c\xe5\x8b\x95\xef\xbc\xa2"),
                              param_b);
        return;
    } else {
        fieldAt<be<u32>>(self, 0x28u) = 0xffffffffu;
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x101456f8u>("\xe8\xa1\x8c\xe5\x8b\x95\xef\xbc\xa2"),
                              param_b);
        return;
    }
}

f32 helper_RangeObstacleCheck_02850bac(void* self) {
    return botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
}

void helper_ReflectableThrown_028583e0(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_ReflectableThrown_02858520(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10147434u>("RegistedActorUnit"));
        botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
}

void helper_RemainsFireBattleMove_0285cdd4(void* self) {
    auto* res = botw::abi::call<void*>(0x02b62a40u);
    fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
}

void helper_RemainsFireBattleMove_0285d8f0(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_RemainsFireBattleStepSelector_02861534(void* self) {
    fieldAt<be<u16>>(self, 0x1eu) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u16>>(self, 0x1cu) = static_cast<u16>(0xffffffffu);
}

void helper_RemainsFireRoot_028616c4(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x1cu), 0x2u);
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_RemainsFireRoot_0286173c(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_RemainsFireRoot_02861890(void* self, u32 param_b) {
    const u32 result = botw::abi::call<u32>(0x02c19624u);
    const u32 res_2 = botw::abi::call<u32>(
        0x034bcbbcu,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
        result);
    if (res_2 == 0)
        return;
    if (param_b == 0) {
        botw::abi::call<void>(0x034a9b38u, res_2);
        return;
    } else {
        botw::abi::call<void>(0x034a9ae0u, res_2);
        return;
    }
}

void helper_RemainsFireRoot_02861db0(void* self) {
    botw::abi::call<void>(0x02861d20u, self, 0x1u);
    botw::abi::call<void>(0x02c1a484u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101489bcu>("\xe9\x81\xba\xe7\x89\xa9\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xac\xe3"
                               "\x83\xb3\xe3\x82\xb8\xe4\xb8\xad"),
        0x0u);
}

void helper_RemainsFireRoot_02861dfc(void* self) {
    botw::abi::call<void>(0x02861d20u, self, 0x0u);
    botw::abi::call<void>(0x02c1a5fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101489d8u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_RemainsFireRoot_028623f0(void* self) {
    botw::abi::call<void>(0x02861d20u, self, 0x1u);
    botw::abi::call<void>(0x02c1a5fcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02863374u, self);
}

void helper_RemainsRoot_028632f8(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x033aa78cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res != 0) {
        if (!(fieldAt<u8>(self, 0x28u) == 0)) {
            botw::abi::call<void>(
                0x0247e790u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)),
                res, fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        }
    }
}

void helper_RemainsRoot_02863374(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(0x0348799cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10148db0u>("\xe9\x80\x9a\xe5\xb8\xb8\xe8\xa1\x8c\xe5\x8b\x95"), 0x0u);
}

void helper_RemainsWaterBattleRoot_028639a4(u32 self) {
    auto* res = botw::abi::call<void*>(0x028638fcu, self);
    if (res == 0)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(res, 0x20u)) < 0x1u) {
        u32 res_2;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x10148f5cu>("\xe7\x94\x9f\xe6\x88\x90\xe4\xb8\xad"));
            res_2 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (!((res_2 ^ 0x1u) == 0)) {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x10148f5cu>("\xe7\x94\x9f\xe6\x88\x90\xe4\xb8\xad"),
                                  0x0u);
        }
        return;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(res, 0x20u)) == 0x1u) {
            u32 res_3;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x10148f50u>("\xe6\x94\xbb\xe6\x92\x83\xe4\xb8\xad"));
                res_3 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (!((res_3 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x10148f50u>("\xe6\x94\xbb\xe6\x92\x83\xe4\xb8\xad"), 0x0u);
            }
            return;
        } else {
            if (!(static_cast<u32>(fieldAt<be<u32>>(res, 0x20u)) == 0x2u))
                return;
            u32 res_4;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x10148f68u>("\xe3\x81\xb8\xe3\x81\x9f\xe3\x82\x8c\xe4\xb8\xad"));
                res_4 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (!((res_4 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x10148f68u>("\xe3\x81\xb8\xe3\x81\x9f\xe3\x82\x8c\xe4\xb8\xad"),
                    0x0u);
            }
            return;
        }
    }
}

void helper_RemainsWaterBattleRoot_02863d04(void* self) {
    fieldAt<u8>(self, 0x71u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x54u) = -1.0f;
    fieldAt<be<f32>>(self, 0x4cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<f32>>(self, 0x50u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10148f8cu>("\xe6\xad\xa3\xe5\xb8\xb8\xe5\x8c\x96"), 0x0u);
}

void helper_RemainsWaterBattleRoot_02863fdc(void* self) {
    fieldAt<u8>(self, 0x71u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x72u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10148fb8u>("\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"), 0x0u);
}

void helper_RemainsWaterBulletController_02865a98(u32 self) {
    botw::abi::call<void>(0x0286507cu, self);
    botw::abi::call<void>(0x02e1aefcu, 0x1u, 0x0u);
    auto* res = botw::abi::call<void*>(0x02864fd4u, self);
    if (res != 0) {
        fieldAt<be<u32>>(res, 0x20u) = 0x2u;
    }
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101492f0u>("\xe5\x86\xb7\xe5\x8d\xb4\xe4\xb8\xad"), 0x0u);
}

void helper_RemainsWaterBulletController_02865afc(u32 self) {
    botw::abi::call<void>(0x0286507cu, self);
    botw::abi::call<void>(0x02e1aefcu, 0x0u, 0x0u);
    auto* res = botw::abi::call<void*>(0x02864fd4u, self);
    if (res != 0) {
        fieldAt<be<u32>>(res, 0x20u) = 0x0u;
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101492fcu>("\xe5\xb0\x84\xe5\x87\xba\xe5\x89\x8d\xe5\xbe\x85\xe6\xa9\x9f"),
        0x0u);
}

void helper_RemainsWaterBulletController_028682c0(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x10u));
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_RemainsWaterBulletController_02868454(void* self, u32 param_b) {
    if (self != 0) {
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_RemainsWaterChaseBulletRoot_028687fc(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) == 0) {
        return 0x0u;
    } else {
        const u32 result = botw::abi::call<u32>(0x02c19628u);
        const u32 res_2 = botw::abi::call<u32>(
            0x034bcbbcu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
            result);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            const u32 res_3 =
                aiCallWithName<u32>(0x034a9a10u, res_2, rodataStr<0x10149650u>("PlayerSensor"));
            return res_3;
        }
    }
}

void helper_RemainsWaterChaseBulletRoot_02868880(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10149660u>("BulletAtk"));
        botw::abi::call<void>(0x02c19ac4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr(), 0x0u);
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1014966cu>("BulletTgt"));
        botw::abi::call<void>(0x02c1a410u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr());
    }
    const u32 res = botw::abi::call<u32>(0x028687fcu, self);
    if (res != 0) {
        botw::abi::call<void>(0x03485e4cu, res);
    }
}

void helper_RemainsWaterChaseBulletRoot_02868914(void* self) {
    botw::abi::call<void>(0x02868880u, self);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfffeffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10149678u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
}

void helper_RemainsWaterChaseBulletRoot_02868b0c(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10149690u>("BulletAtk"));
        botw::abi::call<void>(0x02c19c50u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1014969cu>("BulletTgt"));
        botw::abi::call<void>(0x02c1a588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr());
    }
    const u32 res = botw::abi::call<u32>(0x028687fcu, self);
    if (res != 0) {
        botw::abi::call<void>(0x03485f68u, res);
    }
}

void helper_RemainsWaterChaseBulletRoot_02868ca8(void* self) {
    fieldAt<u8>(self, 0x21u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x02868b0cu, self);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101496b4u>("\xe6\xb6\x88\xe6\xbb\x85"),
                          0x0u);
}

void helper_RemainsWaterChaseBulletRoot_0286955c(void* self) {
    fieldAt<u8>(self, 0x23u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101496c8u>("\xe3\x83\x80\xe3\x83\xa1\xe3\x83\xbc\xe3\x82\xb8"), 0x0u);
}

void helper_RemainsWaterNormal_0286af00(void* self) {
    if (self != 0) {
        fieldAt<be<f32>>(self, 0x4u) = 3.40282347e+38f;
        fieldAt<be<f32>>(self, 0xcu) = -3.40282347e+38f;
        fieldAt<be<f32>>(self, 0x0u) = 3.40282347e+38f;
        fieldAt<be<f32>>(self, 0x10u) = -3.40282347e+38f;
        fieldAt<be<f32>>(self, 0x8u) = 3.40282347e+38f;
        fieldAt<be<f32>>(self, 0x14u) = -3.40282347e+38f;
    } else {
        auto* res = botw::abi::call<void*>(0x0308e578u, 0x18u);
        if (res != 0) {
            fieldAt<be<f32>>(res, 0x4u) = 3.40282347e+38f;
            fieldAt<be<f32>>(res, 0xcu) = -3.40282347e+38f;
            fieldAt<be<f32>>(res, 0x0u) = 3.40282347e+38f;
            fieldAt<be<f32>>(res, 0x10u) = -3.40282347e+38f;
            fieldAt<be<f32>>(res, 0x8u) = 3.40282347e+38f;
            fieldAt<be<f32>>(res, 0x14u) = -3.40282347e+38f;
        }
    }
}

void helper_RemainsWaterRoot_0286bad4(void* self) {
    botw::abi::call<void>(0x0383ec68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x19u, 0x1u,
                          0x0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10149bc0u>("\xe9\x80\x9a\xe5\xb8\xb8\xe8\xa1\x8c\xe5\x8b\x95"), 0x0u);
}

void helper_RemainsWaterWeakPointRoot_0286c4bc(void* self) {
    botw::abi::call<void>(0x0339a080u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10149d94u>("\xe6\xa0\xbc\xe7\xb4\x8d\xe4\xb8\xad"), 0x0u);
}

void helper_RemainsWindBatteryAttack_0286d5a8(u32 self) {
    const u32 res = botw::abi::call<u32>(0x0286d22cu, self);
    if (res == 0) {
        botw::abi::call<void>(0x0286d010u, self);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10149ff4u>("\xe7\x99\xba\xe5\xb0\x84"),
                              0x0u);
        return;
    }
}

void helper_RemainsWindBatteryAttack_0286dd30(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_RemainsWindBatteryRoot_0286e3c4(void* self) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014a1f8u>("\xe5\xbe\x85\xe6\xa9\x9f"),
                          0x0u);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(self, 0x20u) = 0x3u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
}

void helper_RemainsWindBatteryRoot_0286fc2c(void* self) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1014a264u>("\xe9\x9f\xb3\xe5\x8f\x8d\xe5\xbf\x9c"), 0x0u);
    fieldAt<be<u32>>(self, 0x20u) = 0x1u;
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
}

void helper_RemainsWindBatteryRoot_0286fd30(void* self) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1014a284u>("\xe8\xa6\x8b\xe5\x9b\x9e\xe3\x81\x99"), 0x0u);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(self, 0x20u) = 0x2u;
    fieldAt<be<f32>>(self, 0x24u) = 0.0f;
}

void helper_RemainsWindBatteryRoot_0286fd84(void* self) {
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014a290u>("\xe8\xa6\x96\xe8\xa6\x9a\xe5\x8f\x8d\xe5\xbf\x9c"), 0x0u);
    fieldAt<be<u32>>(self, 0x20u) = 0x1u;
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
}

void helper_RemainsWindRoot_02870af4(u32 self) {
    const u32 res = botw::abi::call<u32>(0x02e1afccu, 0x0u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x037b7cacu, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x028632f8u, self);
        }
    }
}

void helper_RemainsWindRoot_02870b44(void* self, u32 param_b) {
    if (fieldAt<u8>(self, 0x29u) == 0) {
        const u32 res = botw::abi::call<u32>(0x02e1afccu, 0x0u);
        if (res == 0) {
            if (param_b != 0) {
                virtualCall<void>(self, 0xcu, 35u);
            } else {
                if (!(fieldAt<u8>(self, 0x40u) == 0)) {
                    virtualCall<void>(self, 0xcu, 35u);
                }
            }
            return;
        } else {
            if (param_b != 0) {
                virtualCall<void>(self, 0xcu, 36u);
                return;
            } else {
                if (fieldAt<u8>(self, 0x40u) != 0)
                    return;
                virtualCall<void>(self, 0xcu, 36u);
                return;
            }
        }
    } else {
        u32 res_2;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x1014a47cu>("\xe9\x80\x9a\xe5\xb8\xb8\xe8\xa1\x8c\xe5\x8b\x95"));
            res_2 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if ((res_2 ^ 0x1u) == 0)
            return;
        virtualCall<void>(self, 0xcu, 35u);
        return;
    }
}

void helper_RemainsWindRoot_02870c64(void* self) {
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014a48cu>("\xe9\x81\xba\xe7\x89\xa9\xe3\x83\x81\xe3\x83\xa3\xe3\x83\xac\xe3"
                               "\x83\xb3\xe3\x82\xb8\xe4\xb8\xad"),
        0x0u);
}

void helper_RememberMesOneActorEnemyRoot_028715d8(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1014a5f0u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014a5f8u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

u32 helper_RemoteBomb_02871cfc(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)) != 0) {
        u32 res;
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1014a8ccu>("bomb"));
            res = botw::abi::call<u32>(
                0x032a1ea0u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)),
                key_0.ptr());
        }
        return res;
    } else {
        return 0x0u;
    }
}

void helper_RemoteBomb_02871eb4(void* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014a8ecu>("\xe6\x8a\x95\xe6\x93\xb2\xe7\x94\x9f\xe6\x88\x90"), 0x0u);
}

void helper_RepeatByLargeDamage_028731c4(u32 self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x0287314cu, self);
    if (res == 0) {
        u32 res_2;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x1014ac3cu>("\xe5\x85\x83\xe6\xb0\x97"));
            res_2 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (!((res_2 ^ 0x1u) == 0)) {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x1014ac3cu>("\xe5\x85\x83\xe6\xb0\x97"), param_b);
        }
    } else {
        u32 res_3;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x1014ac34u>("\xe7\x80\x95\xe6\xad\xbb"));
            res_3 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (!((res_3 ^ 0x1u) == 0)) {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x1014ac34u>("\xe7\x80\x95\xe6\xad\xbb"), param_b);
        }
    }
}

void helper_RodRoot_028789a4(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_RupeeRabbitNormal_028798a0(void* self) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x260u)), 0x0u) == 0) {
        return 0x0u;
    } else {
        const u32 res = botw::abi::call<u32>(0x02e164b8u, 0x0u);
        if (res != 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x264u));
            if (static_cast<f32>(fieldAt<be<f32>>(self, 0x264u)) > 1.1920929e-07f) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

u32 helper_SandwormBattle_0287db5c(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0)
        return res;
    return botw::abi::call<u32>(0x037b4dd0u);
}

u32 helper_SandwormBattle_0287deb8(void* self) {
    if (static_cast<f32>(fieldAt<be<f32>>(self, 0x34u)) > 1.1920929e-07f) {
        return 0x0u;
    } else {
        const u32 res = botw::abi::call<u32>(0x0287db9cu, self);
        if (res != 0) {
            return 0x0u;
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x0287de0cu, self);
            return res_2;
        }
    }
}

void helper_SandwormBattle_0287dfd8(void* self) {
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x48u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<f32>>(self, 0x44u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
}

void helper_SandwormCircleMoveTarget_028810d8(void* self) {
    fieldAt<u8>(self, 0x54u) = static_cast<u8>(fieldAt<u8>(self, 0x55u));
    const u32 res =
        botw::abi::call<u32>(0x02b67270u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x55u) = static_cast<u8>(res);
}

void helper_SandwormCircleMoveTarget_0288141c(void* self) {
    if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu)) > 1.1920929e-07f)) {
        botw::abi::call<void>(0x02880238u, self, 0x0u);
        fieldAt<be<f32>>(self, 0x4cu) = (-static_cast<f32>(fieldAt<be<f32>>(self, 0x4cu)));
    }
}

void helper_SandwormLost_02883954(void* self) {
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014d190u>("\xe6\xbd\x9c\xe3\x82\x8b"),
                          0x0u);
}

void helper_SandwormLost_0288396c(void* self) {
    if (fieldAt<u8>(self, 0x38u) != 0) {
        fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x1u);
        botw::abi::call<void>(0x025bac18u, self);
        return;
    } else {
        const u32 res = botw::abi::call<u32>(0x02883894u, self);
        if (res == 0) {
            fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x1u);
            botw::abi::call<void>(0x025bac18u, self);
            return;
        } else {
            botw::abi::call<void>(0x02883954u, self);
            return;
        }
    }
}

u32 helper_SandwormNoticeSound_02885f68(void* self, u32 param_b) {
    return botw::abi::call<u32>(0x0378daccu, param_b,
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
}

u32 helper_SandwormRoam_028881ec(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        return 0x0u;
    } else {
        const u32 res = botw::abi::call<u32>(
            0x0313834cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
        if (res == 0) {
            return 0x0u;
        } else {
            auto* res_2 = botw::abi::call<void*>(
                0x0313834cu, static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
            if (static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u)) == 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

void helper_SandwormRoot_02888fb4(void* self, u32 param_b, void* param_c) {
    if (param_b == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x19cu)) == 0)) {
            botw::abi::call<void>(0x02b54020u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            botw::abi::call<void>(0x02b54ce0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
        fieldAt<gptr<void>>(self, 0x19cu) = param_c;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x19cu)) != 0) {
            fieldAt<gptr<void>>(self, 0x19cu) = param_c;
        } else {
            botw::abi::call<void>(0x02b53f98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            botw::abi::call<void>(0x02b54ca4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            fieldAt<gptr<void>>(self, 0x19cu) = param_c;
        }
    }
}

void helper_SandwormRoot_0288a454(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1014e090u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014e098u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_SandwormRRoot_0288ac9c(void* self, u32 param_b, void* param_c) {
    if (param_b == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1a0u)) == 0)) {
            botw::abi::call<void>(0x02b54020u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            botw::abi::call<void>(0x02b54ce0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
        fieldAt<gptr<void>>(self, 0x1a0u) = param_c;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x1a0u)) != 0) {
            fieldAt<gptr<void>>(self, 0x1a0u) = param_c;
        } else {
            botw::abi::call<void>(0x02b53f98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            botw::abi::call<void>(0x02b54ca4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            fieldAt<gptr<void>>(self, 0x1a0u) = param_c;
        }
    }
}

void helper_SandwormRRoot_0288c460(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x1014e418u>("\xe6\xb0\xb4\xe4\xb8\xad"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014e420u>("\xe9\x80\x9a\xe5\xb8\xb8"),
                          0x0u);
}

void helper_SeqHiddenOctarockSearch_028916b8(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1014fa44u>("\xe3\x82\xb5\xe3\x83\xbc\xe3\x83\x81"), param_b);
}

u32 helper_SeqPursuit_02894d18(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        u32 res_3;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x10150654u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            res_3 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        return res_3;
    } else {
        const u32 res_4 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_4 != 0) {
            u32 res_5;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x10150654u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                res_5 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            return res_5;
        } else {
            return 0x0u;
        }
    }
}

void helper_SeqRandomRepeat_02895364(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101507ccu>("\xe8\xa1\x8c\xe5\x8b\x95"),
                          param_b);
}

void helper_SeqTimeredTwoAction_028976bc(void* self) {
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x2cu));
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x38u));
    auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_3 = virtualCall<u32>(res_2, 0xcu, 4u);
    if (res_3 != 0) {
        u32 res_4;
        {
            botw::GuestLocal<sead::SafeString> key_0(
                rodataStr<0x10151128u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
            res_4 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
        }
        if (res_4 == 0) {
            botw::abi::call<void>(0x030ea2ccu, self);
            return;
        } else {
            botw::abi::call<void>(0x02897620u, self);
            return;
        }
    } else {
        const u32 res_5 = virtualCall<u32>(res_2, 0xcu, 3u);
        if (res_5 == 0) {
            const u32 res_6 = virtualCall<u32>(res_2, 0xcu, 5u);
            if (res_6 == 0)
                return;
            const u32 res_7 = virtualCall<u32>(self, 0xcu, 35u);
            if (static_cast<s32>(res_7) <= 0) {
                if (fieldAt<u8>(self, 0x44u) == 0)
                    return;
                if (static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu)) > 1.1920929e-07f)
                    return;
                u32 res_8;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x10151128u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                    res_8 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if (res_8 == 0) {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                } else {
                    botw::abi::call<void>(0x02897620u, self);
                    return;
                }
            } else {
                if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x38u)) > 1.1920929e-07f)) {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                } else {
                    if (fieldAt<u8>(self, 0x44u) == 0)
                        return;
                    if (static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu)) > 1.1920929e-07f)
                        return;
                    u32 res_9;
                    {
                        botw::GuestLocal<sead::SafeString> key_0(
                            rodataStr<0x10151128u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                        res_9 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                    }
                    if (res_9 == 0) {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x02897620u, self);
                        return;
                    }
                }
            }
        } else {
            u32 res_10;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x10151128u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                res_10 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (res_10 == 0) {
                botw::abi::call<void>(0x030ea2ccu, self);
                return;
            } else {
                botw::abi::call<void>(0x02897620u, self);
                return;
            }
        }
    }
}

void helper_SeqTwoLineReachableTarget_02898cc8(void* self) {
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 != 0) {
            botw::abi::call<void>(0x030ea2e0u, self);
            return;
        } else {
            u32 res_4;
            {
                botw::GuestLocal<sead::SafeString> key_0(
                    rodataStr<0x101516e4u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                res_4 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
            }
            if (res_4 == 0) {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0) {
                    const u32 res_5 = virtualCall<u32>(self, 0xcu, 35u);
                    const u32 res_6 = botw::abi::call<u32>(
                        0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_5, 0x0u,
                        0xffffffffu);
                    if (res_6 == 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) != 2) {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    } else {
                        const u32 res_7 = virtualCall<u32>(self, 0xcu, 35u);
                        const u32 res_8 = botw::abi::call<u32>(
                            0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_7,
                            0x0u, 0xffffffffu);
                        if (res_8 == 0) {
                            botw::abi::call<void>(0x030ea2e0u, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x030ea2ccu, self);
                            return;
                        }
                    }
                }
            } else {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0) {
                    const u32 res_9 = virtualCall<u32>(self, 0xcu, 35u);
                    const u32 res_10 = botw::abi::call<u32>(
                        0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_9, 0x0u,
                        0xffffffffu);
                    if (res_10 == 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        virtualCall<void>(self, 0xcu, 34u);
                        return;
                    }
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) != 2) {
                        virtualCall<void>(self, 0xcu, 34u);
                        return;
                    } else {
                        const u32 res_11 = virtualCall<u32>(self, 0xcu, 35u);
                        const u32 res_12 = botw::abi::call<u32>(
                            0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_11,
                            0x0u, 0xffffffffu);
                        if (res_12 == 0) {
                            botw::abi::call<void>(0x030ea2e0u, self);
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 34u);
                            return;
                        }
                    }
                }
            }
        }
    } else {
        const u32 res_13 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_13 == 0) {
            const u32 res_14 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_14 != 0) {
                u32 res_15;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x101516e4u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                    res_15 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if (res_15 == 0) {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) != 0)) {
                        const u32 res_16 = virtualCall<u32>(self, 0xcu, 35u);
                        const u32 res_17 = botw::abi::call<u32>(
                            0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_16,
                            0x0u, 0xffffffffu);
                        if (res_17 == 0) {
                            botw::abi::call<void>(0x030ea2e0u, self);
                        }
                    }
                } else {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 0)) {
                        const u32 res_18 = virtualCall<u32>(self, 0xcu, 35u);
                        const u32 res_19 = botw::abi::call<u32>(
                            0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_18,
                            0x0u, 0xffffffffu);
                        if (res_19 == 0) {
                            botw::abi::call<void>(0x030ea2e0u, self);
                        }
                    }
                }
            }
            return;
        } else {
            const u32 res_20 = virtualCall<u32>(res, 0xcu, 3u);
            if (res_20 != 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                u32 res_21;
                {
                    botw::GuestLocal<sead::SafeString> key_0(
                        rodataStr<0x101516e4u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
                    res_21 = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
                }
                if (res_21 == 0) {
                    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)),
                                                          0x0u)) == 0) {
                        const u32 res_22 = virtualCall<u32>(self, 0xcu, 35u);
                        const u32 res_23 = botw::abi::call<u32>(
                            0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_22,
                            0x0u, 0xffffffffu);
                        if (res_23 == 0) {
                            botw::abi::call<void>(0x030ea2e0u, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x030ea2ccu, self);
                            return;
                        }
                    } else {
                        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) != 2) {
                            botw::abi::call<void>(0x030ea2ccu, self);
                            return;
                        } else {
                            const u32 res_24 = virtualCall<u32>(self, 0xcu, 35u);
                            const u32 res_25 = botw::abi::call<u32>(
                                0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_24,
                                0x0u, 0xffffffffu);
                            if (res_25 == 0) {
                                botw::abi::call<void>(0x030ea2e0u, self);
                                return;
                            } else {
                                botw::abi::call<void>(0x030ea2ccu, self);
                                return;
                            }
                        }
                    }
                } else {
                    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)),
                                                          0x0u)) == 0) {
                        const u32 res_26 = virtualCall<u32>(self, 0xcu, 35u);
                        const u32 res_27 = botw::abi::call<u32>(
                            0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_26,
                            0x0u, 0xffffffffu);
                        if (res_27 == 0) {
                            botw::abi::call<void>(0x030ea2e0u, self);
                            return;
                        } else {
                            virtualCall<void>(self, 0xcu, 34u);
                            return;
                        }
                    } else {
                        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) != 2) {
                            virtualCall<void>(self, 0xcu, 34u);
                            return;
                        } else {
                            const u32 res_28 = virtualCall<u32>(self, 0xcu, 35u);
                            const u32 res_29 = botw::abi::call<u32>(
                                0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res_28,
                                0x0u, 0xffffffffu);
                            if (res_29 == 0) {
                                botw::abi::call<void>(0x030ea2e0u, self);
                                return;
                            } else {
                                virtualCall<void>(self, 0xcu, 34u);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}

void helper_SeqTwoLineReachableTarget_02898fc0(u32 self, u32 param_b) {
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10151718u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"), param_b);
}

u32 helper_ShootingEnemyBattle_0289e308(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 40u);
    return ((res ^ 0x1u) & 0xffu);
}

u32 helper_ShootingEnemyFindPlayer_0289ece4(void* self) {
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(
            rodataStr<0x10152840u>("\xe5\x8d\xb1\xe9\x99\xba\xe5\x9b\x9e\xe9\x81\xbf"));
        res = botw::abi::call<u32>(0x037b82e8u, self, key_0.ptr());
    }
    if (res != 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xdcu));
        const u32 res_2 = botw::abi::call<u32>(
            0x02954b60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
            (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc8u)), 0x0u)) +
             5.0f),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xccu)), 0x0u)),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd0u)), 0x0u)));
        const u32 res_3 = botw::abi::call<u32>(0x0378da88u, res_2);
        if (res_3 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0xdcu), res_2);
            botw::abi::call<void>(0x0289ec20u, self);
            return 0x1u;
        }
    }
}

void helper_SimpleASBridge_028a1f14(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x037b7d90u, self, 0x0u);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

u32 helper_SimpleASBridge_028a1f68(void* self) {
    fieldAt<be<u32>>(self, 0x28u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
    const u32 res =
        botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1015332cu>("Atk"), rodataStr<0x10153324u>("AtkBody"));
    fieldAt<be<u32>>(self, 0x2cu) = res;
    return 0x1u;
}

void helper_SimpleASBridge_028a24a0(void* self) {
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10153364u>("MaxDistance"));
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                              key_0.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10153370u>("IsDelete"));
        botw::abi::call<void>(0x030e9d18u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                              key_0.ptr());
    }
}

void helper_SimpleASBridge_028a2514(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
        const u32 res =
            botw::abi::call<u32>(0x03485c18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
        if (res != 0) {
            botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
            botw::abi::call<void>(0x03489708u, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)),
                                  0x10549dd0u, 1.1920929e-07f);
        }
    }
}

void helper_SimpleASBridge_028a2574(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
        const u32 res =
            botw::abi::call<u32>(0x03485c18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
        if (res != 0) {
            botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
            botw::abi::call<void>(0x03489708u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)),
                                  0x10549dd0u, 1.1920929e-07f);
        }
    }
}

void helper_SimpleASBridge_028a25d4(u32 self) {
    botw::abi::call<void>(0x028a2514u, self);
    botw::abi::call<void>(0x028a2574u, self);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10153380u>("\xe5\xbe\x8c\xe5\x87\xa6\xe7\x90\x86"), 0x0u);
}

void helper_SimpleKokkoRoot_028a400c(u32 self, u32 param_b) {
    if (param_b == 0) {
        botw::abi::call<void>(0x030ea2e0u, self);
        return;
    } else {
        botw::abi::call<void>(0x030ea2ccu, self);
        return;
    }
}

void helper_SimpleKokkoRoot_028a49a8(void* self, u32 param_b) {
    if (self != 0) {
        if (self != 0) {
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4u));
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_SimpleLiftable_028a5b34(void* self) {
    if (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u)) >
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) {
        if (!(fieldAt<u8>(self, 0x84u) == 0)) {
            fieldAt<u8>(self, 0x84u) = static_cast<u8>(0x0u);
            aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 rodataStr<0x10153ddcu>("Grab"));
        }
        return;
    } else {
        if (fieldAt<u8>(self, 0x84u) != 0)
            return;
        fieldAt<u8>(self, 0x84u) = static_cast<u8>(0x1u);
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x10153ddcu>("Grab"));
        return;
    }
}

f32 helper_SimpleShootingEnemyFindPlayer_028a6930(void* self) {
    const f32 val = botw::abi::call<f32>(
        0x02b6bce4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
    const f32 scale = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xc0u)), 0x0u);
    const f32 offset = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xbcu)), 0x0u);
    return std::fma(val, scale, offset);
}

void helper_SiteBossApproachRoot_028a91b8(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_SiteBossApproachRoot_028a9dd0(u32 self, void* param_b) {
    botw::abi::call<void>(0x028c442cu, self, param_b);
    fieldAt<be<f32>>(param_b, 0x4u) = (static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)) - 0.5f);
}

void helper_SiteBossAttackRoot_028ab1ec(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378c734u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_SiteBossAttackRoot_028ab390(u32 self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x0378da14u, self);
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
}

void helper_SiteBossBigFlameBall_028abc3c(void* self) {
    fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e00u>());
    fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e04u>());
    fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e08u>());
}

u32 helper_SiteBossBigFlameBall_028abd40(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 54u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_SiteBossFlameBall_028b1e18(void* self, void* param_b) {
    fieldAt<be<u32>>(self, 0x0u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x128u)), 0x0u));
    fieldAt<be<u32>>(self, 0x4u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x128u)), 0x4u));
    fieldAt<be<u32>>(self, 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(param_b, 0x128u)), 0x8u));
}

u32 helper_SiteBossFlameBall_028b22a8(void* self) {
    if (fieldAt<u8>(self, 0x134u) != 0) {
        return 0x1u;
    } else {
        const u32 res =
            botw::abi::call<u32>(0x02c19788u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res == 0) {
            if (fieldAt<u8>(self, 0x134u) == 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        } else {
            fieldAt<u8>(self, 0x134u) = static_cast<u8>(0x1u);
            return 0x0u;
        }
    }
}

void helper_SiteBossFlameBall_028b26c4(void* self) {
    fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e00u>());
    fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e04u>());
    fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e08u>());
}

u32 helper_SiteBossFlameBall_028b27d0(void* self) {
    const u32 res = virtualCall<u32>(self, 0xcu, 54u);
    return ((res ^ 0x1u) & 0xffu);
}

void helper_SiteBossIceSplinterRoot_028b603c(u32 self) {
    if (self == 0) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
}

void helper_SiteBossIceSplinterRoot_028b62a8(void* self) {
    fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e00u>());
    fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e04u>());
    fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(botw::global_at<be<u32>, 0x10549e08u>());
}

BOTW_EXPORT(0x0274a98c, &helper_LynelRecognizeTarget_0274a98c);
BOTW_EXPORT(0x0274a9e4, &helper_LynelRecognizeTarget_0274a9e4);
BOTW_EXPORT(0x0274d12c, &helper_LynelRepeatAttack_0274d12c);
BOTW_EXPORT(0x0274d1a8, &helper_LynelRepeatAttack_0274d1a8);
BOTW_EXPORT(0x0274d1c4, &helper_LynelRepeatAttack_0274d1c4);
BOTW_EXPORT(0x0274e8a0, &helper_LynelRepeatAttack_0274e8a0);
BOTW_EXPORT(0x02752d74, &helper_LynelRoot_02752d74);
BOTW_EXPORT(0x02752f00, &helper_LynelRoot_02752f00);
BOTW_EXPORT(0x02755cfc, &helper_LynelWarp_02755cfc);
BOTW_EXPORT(0x02755d5c, &helper_LynelWarp_02755d5c);
BOTW_EXPORT(0x027579c4, &helper_MagicBattle_027579c4);
BOTW_EXPORT(0x02759100, &helper_MagneGrabSelect_02759100);
BOTW_EXPORT(0x0275913c, &helper_MagneGrabSelect_0275913c);
BOTW_EXPORT(0x02759198, &helper_MagneGrabSelect_02759198);
BOTW_EXPORT(0x02759f30, &helper_MagneSliderBlockRootThunder_02759f30);
BOTW_EXPORT(0x0275c9ec, &helper_Magnetglove_0275c9ec);
BOTW_EXPORT(0x0275df40, &helper_MasquaradeSubTargetSelect_0275df40);
BOTW_EXPORT(0x0275ec00, &helper_MasquaradeSubTargetSelect_0275ec00);
BOTW_EXPORT(0x0275f780, &helper_MasquaradeSubTargetSelect_0275f780);
BOTW_EXPORT(0x027602cc, &helper_MasterSwordRoot_027602cc);
BOTW_EXPORT(0x0276086c, &helper_MasterSwordRoot_0276086c);
BOTW_EXPORT(0x02761a60, &helper_MergedDungeonPartsRoot_02761a60);
BOTW_EXPORT(0x02761cc4, &helper_MessageReceiveCheckBasic_02761cc4);
BOTW_EXPORT(0x02761de0, &helper_MessageReceiveCheckBasic_02761de0);
BOTW_EXPORT(0x02761e64, &helper_MessageReceiveCheckBasic_02761e64);
BOTW_EXPORT(0x02762408, &helper_MessageReceiveCheckEveryFrame_02762408);
BOTW_EXPORT(0x02762898, &helper_MetalObjectBuried_02762898);
BOTW_EXPORT(0x02763bf4, &helper_MetalObjectFixed_02763bf4);
BOTW_EXPORT(0x0276413c, &helper_MimicCliffStopEnemyNormal_0276413c);
BOTW_EXPORT(0x02764d94, &helper_MimicEnemyFindPlayer_02764d94);
BOTW_EXPORT(0x027667bc, &helper_MimicEnemyFindPlayer_027667bc);
BOTW_EXPORT(0x02768e5c, &helper_MiniGolemRoot_02768e5c);
BOTW_EXPORT(0x02768e7c, &helper_MiniGolemRoot_02768e7c);
BOTW_EXPORT(0x02768e9c, &helper_MiniGolemRoot_02768e9c);
BOTW_EXPORT(0x0276ad28, &helper_MoriblinSpearBattle_0276ad28);
BOTW_EXPORT(0x0276e3bc, &helper_MoriblinSpearNearBattle_0276e3bc);
BOTW_EXPORT(0x0277021c, &helper_MotorcycleRoot_0277021c);
BOTW_EXPORT(0x02770390, &helper_MotorcycleRoot_02770390);
BOTW_EXPORT(0x02772cac, &helper_MoveAndFreeFallGondola_02772cac);
BOTW_EXPORT(0x02772ee0, &helper_MoveAndFreeFallGondola_02772ee0);
BOTW_EXPORT(0x0277373c, &helper_MoveAndFreeFallGondola_0277373c);
BOTW_EXPORT(0x02777d68, &helper_MoveRemainsElectric_02777d68);
BOTW_EXPORT(0x027798e0, &helper_MoveRemainsElectric_027798e0);
BOTW_EXPORT(0x0277a06c, &helper_MoveToCameraFrontXZ_0277a06c);
BOTW_EXPORT(0x0277e850, &helper_NavMove_0277e850);
BOTW_EXPORT(0x0277e918, &helper_NavMove_0277e918);
BOTW_EXPORT(0x0277e9b8, &helper_NavMove_0277e9b8);
BOTW_EXPORT(0x0277eed4, &helper_NavMove_0277eed4);
BOTW_EXPORT(0x0277f994, &helper_NavMove_0277f994);
BOTW_EXPORT(0x02783b08, &helper_NavMoveTarget_02783b08);
BOTW_EXPORT(0x027846f4, &helper_NavMoveTargetWithJumpWater_027846f4);
BOTW_EXPORT(0x0278554c, &helper_NavMoveTargetWithJumpWater_0278554c);
BOTW_EXPORT(0x02787a8c, &helper_NearCreateSelect_02787a8c);
BOTW_EXPORT(0x02787c3c, &helper_NewRangeSelect_02787c3c);
BOTW_EXPORT(0x02787ef0, &helper_NewRangeSelect_02787ef0);
BOTW_EXPORT(0x02787fa4, &helper_NewRangeSelect_02787fa4);
BOTW_EXPORT(0x02788038, &helper_NewRangeSelect_02788038);
BOTW_EXPORT(0x027885dc, &helper_NormalHumanEquipableShield_027885dc);
BOTW_EXPORT(0x0278cc44, &helper_NPCAttack_0278cc44);
BOTW_EXPORT(0x0278ce30, &helper_NPCAttack_0278ce30);
BOTW_EXPORT(0x02790b20, &helper_NPCAvoid_02790b20);
BOTW_EXPORT(0x02793984, &helper_NPCAvoid_02793984);
BOTW_EXPORT(0x02796e24, &helper_NPCClerkRoot_02796e24);
BOTW_EXPORT(0x02796ed4, &helper_NPCClerkRoot_02796ed4);
BOTW_EXPORT(0x0279bc90, &helper_NPCConfrontEnemy_0279bc90);
BOTW_EXPORT(0x0279cafc, &helper_NPCConfrontEnemy_0279cafc);
BOTW_EXPORT(0x0279f084, &helper_NPCConfrontEnemy_0279f084);
BOTW_EXPORT(0x027a08b4, &helper_NpcDemoRoot_027a08b4);
BOTW_EXPORT(0x027a8160, &helper_NPCMamonoShopRoot_027a8160);
BOTW_EXPORT(0x027a8c50, &helper_NPCMamonoShopRoot_027a8c50);
BOTW_EXPORT(0x027aa8cc, &helper_NPCMamonoShopRoot_027aa8cc);
BOTW_EXPORT(0x027ab61c, &helper_NPCMamonoShopRoot_027ab61c);
BOTW_EXPORT(0x027b04d8, &helper_NPCMamonoShopRoot_027b04d8);
BOTW_EXPORT(0x027b0528, &helper_NPCMamonoShopRoot_027b0528);
BOTW_EXPORT(0x027bebb4, &helper_NPCRoot_027bebb4);
BOTW_EXPORT(0x027bebf0, &helper_NPCRoot_027bebf0);
BOTW_EXPORT(0x027c0220, &helper_NPCRoot_027c0220);
BOTW_EXPORT(0x027c047c, &helper_NPCRoot_027c047c);
BOTW_EXPORT(0x027c0e38, &helper_NPCRoot_027c0e38);
BOTW_EXPORT(0x027c1744, &helper_NPCRoot_027c1744);
BOTW_EXPORT(0x027c18bc, &helper_NPCRoot_027c18bc);
BOTW_EXPORT(0x027c212c, &helper_NPCRoot_027c212c);
BOTW_EXPORT(0x027c42d4, &helper_NPCRoot_027c42d4);
BOTW_EXPORT(0x027c77a4, &helper_NPCSurprised_027c77a4);
BOTW_EXPORT(0x027d1b60, &helper_NPCTravelerRoot_027d1b60);
BOTW_EXPORT(0x027d1d68, &helper_NPCTravelerRoot_027d1d68);
BOTW_EXPORT(0x027d259c, &helper_NPCTravelerRoot_027d259c);
BOTW_EXPORT(0x027d8720, &helper_OctarockBattle_027d8720);
BOTW_EXPORT(0x027db260, &helper_OctarockReaction_027db260);
BOTW_EXPORT(0x027dc598, &helper_OctarockRoot_027dc598);
BOTW_EXPORT(0x027dce18, &helper_OctarockRoot_027dce18);
BOTW_EXPORT(0x027dce8c, &helper_OctarockRoot_027dce8c);
BOTW_EXPORT(0x027dd170, &helper_OctarockRoot_027dd170);
BOTW_EXPORT(0x027dd38c, &helper_OctarockRoot_027dd38c);
BOTW_EXPORT(0x027dd5a0, &helper_OctarockRoot_027dd5a0);
BOTW_EXPORT(0x027dd9b8, &helper_OctarockServiceHideWait_027dd9b8);
BOTW_EXPORT(0x027ddb68, &helper_OctarockServiceHideWait_027ddb68);
BOTW_EXPORT(0x027ddbd8, &helper_OctarockServiceHideWait_027ddbd8);
BOTW_EXPORT(0x027ddcb8, &helper_OctarockServiceHideWait_027ddcb8);
BOTW_EXPORT(0x027deec8, &helper_OctarockWaterWait_027deec8);
BOTW_EXPORT(0x027e3bc8, &helper_OneMemoryMagicBattle_027e3bc8);
BOTW_EXPORT(0x027e4124, &helper_OnEnterEventModeSelect_027e4124);
BOTW_EXPORT(0x027e4134, &helper_OnEnterEventModeSelect_027e4134);
BOTW_EXPORT(0x027e568c, &helper_PartHaveSelect_027e568c);
BOTW_EXPORT(0x027e569c, &helper_PartHaveSelect_027e569c);
BOTW_EXPORT(0x027e6e38, &helper_PartsSleepSelect_027e6e38);
BOTW_EXPORT(0x027e7984, &helper_PickShootItemRoot_027e7984);
BOTW_EXPORT(0x027ec76c, &helper_PrevSomeASSelect_027ec76c);
BOTW_EXPORT(0x027ef02c, &helper_PreyDropItemRoot_027ef02c);
BOTW_EXPORT(0x027ef084, &helper_PreyDropItemRoot_027ef084);
BOTW_EXPORT(0x027f0d18, &helper_PreyNormal_027f0d18);
BOTW_EXPORT(0x027f0e4c, &helper_PreyNormal_027f0e4c);
BOTW_EXPORT(0x027f15c4, &helper_PreyNormal_027f15c4);
BOTW_EXPORT(0x027f2f28, &helper_PreyNormal_027f2f28);
BOTW_EXPORT(0x027f7388, &helper_PreyNormal_027f7388);
BOTW_EXPORT(0x027f9b40, &helper_PreyReaction_027f9b40);
BOTW_EXPORT(0x027fc090, &helper_PreyRoot_027fc090);
BOTW_EXPORT(0x027fc504, &helper_PreyRoot_027fc504);
BOTW_EXPORT(0x027fcb98, &helper_PreyRoot_027fcb98);
BOTW_EXPORT(0x027fcf04, &helper_PreyRoot_027fcf04);
BOTW_EXPORT(0x027fcfc8, &helper_PreyRoot_027fcfc8);
BOTW_EXPORT(0x027fd4d0, &helper_PreyRoot_027fd4d0);
BOTW_EXPORT(0x027ffab4, &helper_PriestBossActorEnemyRoot_027ffab4);
BOTW_EXPORT(0x027ffb14, &helper_PriestBossActorEnemyRoot_027ffb14);
BOTW_EXPORT(0x027ffbe4, &helper_PriestBossActorEnemyRoot_027ffbe4);
BOTW_EXPORT(0x027ffc7c, &helper_PriestBossActorEnemyRoot_027ffc7c);
BOTW_EXPORT(0x02800a08, &helper_PriestBossActorEnemyRoot_02800a08);
BOTW_EXPORT(0x02801620, &helper_PriestBossActorGiantFouthRoot_02801620);
BOTW_EXPORT(0x0280292c, &helper_PriestBossActorGiantRoot_0280292c);
BOTW_EXPORT(0x02804eb0, &helper_PriestBossActorGiantRoot_02804eb0);
BOTW_EXPORT(0x02805bfc, &helper_PriestBossActorNormalMode_02805bfc);
BOTW_EXPORT(0x02805fa8, &helper_PriestBossActorNormalMode_02805fa8);
BOTW_EXPORT(0x028070ac, &helper_PriestBossActorNormalMode_028070ac);
BOTW_EXPORT(0x0280bccc, &helper_PriestBossActorPhaseSecondStart_0280bccc);
BOTW_EXPORT(0x0280bd08, &helper_PriestBossActorPhaseSecondStart_0280bd08);
BOTW_EXPORT(0x02810e0c, &helper_PriestBossCircleFormationRush_02810e0c);
BOTW_EXPORT(0x02811fa0, &helper_PriestBossCircleFormationShoot_02811fa0);
BOTW_EXPORT(0x028149f0, &helper_PriestBossCloneBulletRoot_028149f0);
BOTW_EXPORT(0x028175d0, &helper_PriestBossEyeBeam_028175d0);
BOTW_EXPORT(0x028175f8, &helper_PriestBossEyeBeam_028175f8);
BOTW_EXPORT(0x02817770, &helper_PriestBossEyeBeamFourth_02817770);
BOTW_EXPORT(0x02818bb0, &helper_PriestBossEyeBeamFourth_02818bb0);
BOTW_EXPORT(0x02818cd4, &helper_PriestBossEyeBeamFourth_02818cd4);
BOTW_EXPORT(0x02818e0c, &helper_PriestBossEyeBeamStandAim_02818e0c);
BOTW_EXPORT(0x0281a9b8, &helper_PriestBossEyeBeamThird_0281a9b8);
BOTW_EXPORT(0x0281aadc, &helper_PriestBossEyeBeamThird_0281aadc);
BOTW_EXPORT(0x0281b388, &helper_PriestBossFastWarpAttack_0281b388);
BOTW_EXPORT(0x0281b544, &helper_PriestBossFastWarpAttack_0281b544);
BOTW_EXPORT(0x0281d0a0, &helper_PriestBossGiantDeadSelector_0281d0a0);
BOTW_EXPORT(0x0281eaf4, &helper_PriestBossGiantEnemyRoot_0281eaf4);
BOTW_EXPORT(0x0281eb98, &helper_PriestBossGiantEnemyRoot_0281eb98);
BOTW_EXPORT(0x0281ec80, &helper_PriestBossGiantEnemyRoot_0281ec80);
BOTW_EXPORT(0x0281ed88, &helper_PriestBossGiantEnemyRoot_0281ed88);
BOTW_EXPORT(0x0281eda0, &helper_PriestBossGiantEnemyRoot_0281eda0);
BOTW_EXPORT(0x0281f524, &helper_PriestBossGiantEnemyRoot_0281f524);
BOTW_EXPORT(0x02820920, &helper_PriestBossGiantEnemyRoot_02820920);
BOTW_EXPORT(0x02820cd4, &helper_PriestBossGiantReaction_02820cd4);
BOTW_EXPORT(0x02820ce4, &helper_PriestBossGiantReaction_02820ce4);
BOTW_EXPORT(0x02823310, &helper_PriestBossGiantStageRotRoot_02823310);
BOTW_EXPORT(0x02823f08, &helper_PriestBossGiantStageRotRoot_02823f08);
BOTW_EXPORT(0x02827524, &helper_PriestBossIronBallRoot_02827524);
BOTW_EXPORT(0x02827574, &helper_PriestBossIronBallRoot_02827574);
BOTW_EXPORT(0x02829c34, &helper_PriestBossIronBallRoot_02829c34);
BOTW_EXPORT(0x02829df0, &helper_PriestBossIronBallRoot_02829df0);
BOTW_EXPORT(0x02829fb8, &helper_PriestBossIronBallRoot_02829fb8);
BOTW_EXPORT(0x0282a00c, &helper_PriestBossIronBallRoot_0282a00c);
BOTW_EXPORT(0x0282c6a4, &helper_PriestBossLineFormationFall_0282c6a4);
BOTW_EXPORT(0x0282c708, &helper_PriestBossLineFormationFall_0282c708);
BOTW_EXPORT(0x0282fcc8, &helper_PriestBossMakeClone_0282fcc8);
BOTW_EXPORT(0x0283020c, &helper_PriestBossMeta_0283020c);
BOTW_EXPORT(0x0283342c, &helper_PriestBossNormalReaction_0283342c);
BOTW_EXPORT(0x0283343c, &helper_PriestBossNormalReaction_0283343c);
BOTW_EXPORT(0x02834c08, &helper_PriestBossPhase_02834c08);
BOTW_EXPORT(0x02836530, &helper_PriestBossPhaseFinish_02836530);
BOTW_EXPORT(0x02836670, &helper_PriestBossPhaseFinish_02836670);
BOTW_EXPORT(0x028366e0, &helper_PriestBossPhaseFinish_028366e0);
BOTW_EXPORT(0x02837620, &helper_PriestBossPhaseFirst_02837620);
BOTW_EXPORT(0x0283a9b8, &helper_PriestBossPhaseSecond_0283a9b8);
BOTW_EXPORT(0x0283c3fc, &helper_PriestBossShadowCloneEnemyRoot_0283c3fc);
BOTW_EXPORT(0x0283c488, &helper_PriestBossShadowCloneEnemyRoot_0283c488);
BOTW_EXPORT(0x0283ec28, &helper_PriestBossShadowCloneThrow_0283ec28);
BOTW_EXPORT(0x0283ec90, &helper_PriestBossShadowCloneThrow_0283ec90);
BOTW_EXPORT(0x02840020, &helper_PriestBossSlowWarpMove_02840020);
BOTW_EXPORT(0x0284610c, &helper_RailMoveObject_0284610c);
BOTW_EXPORT(0x02846ecc, &helper_RailMoveObject_02846ecc);
BOTW_EXPORT(0x02847630, &helper_RailMoveObject_02847630);
BOTW_EXPORT(0x0284aeb8, &helper_RailMoveRemains_0284aeb8);
BOTW_EXPORT(0x0284af88, &helper_RailMoveRemains_0284af88);
BOTW_EXPORT(0x0284b4d8, &helper_RailMoveRndIgnrStopPlayAS_0284b4d8);
BOTW_EXPORT(0x0284cb04, &helper_RandomSelectThreeAction_0284cb04);
BOTW_EXPORT(0x0284cb34, &helper_RandomSelectThreeAction_0284cb34);
BOTW_EXPORT(0x0284cb64, &helper_RandomSelectThreeAction_0284cb64);
BOTW_EXPORT(0x0284d504, &helper_RandomSelectThreeAction_0284d504);
BOTW_EXPORT(0x0284d618, &helper_RandomSelectThreeAction_0284d618);
BOTW_EXPORT(0x0284d650, &helper_RandomSelectThreeAction_0284d650);
BOTW_EXPORT(0x02850bac, &helper_RangeObstacleCheck_02850bac);
BOTW_EXPORT(0x028583e0, &helper_ReflectableThrown_028583e0);
BOTW_EXPORT(0x02858520, &helper_ReflectableThrown_02858520);
BOTW_EXPORT(0x0285cdd4, &helper_RemainsFireBattleMove_0285cdd4);
BOTW_EXPORT(0x0285d8f0, &helper_RemainsFireBattleMove_0285d8f0);
BOTW_EXPORT(0x02861534, &helper_RemainsFireBattleStepSelector_02861534);
BOTW_EXPORT(0x028616c4, &helper_RemainsFireRoot_028616c4);
BOTW_EXPORT(0x0286173c, &helper_RemainsFireRoot_0286173c);
BOTW_EXPORT(0x02861890, &helper_RemainsFireRoot_02861890);
BOTW_EXPORT(0x02861db0, &helper_RemainsFireRoot_02861db0);
BOTW_EXPORT(0x02861dfc, &helper_RemainsFireRoot_02861dfc);
BOTW_EXPORT(0x028623f0, &helper_RemainsFireRoot_028623f0);
BOTW_EXPORT(0x028632f8, &helper_RemainsRoot_028632f8);
BOTW_EXPORT(0x02863374, &helper_RemainsRoot_02863374);
BOTW_EXPORT(0x028639a4, &helper_RemainsWaterBattleRoot_028639a4);
BOTW_EXPORT(0x02863d04, &helper_RemainsWaterBattleRoot_02863d04);
BOTW_EXPORT(0x02863fdc, &helper_RemainsWaterBattleRoot_02863fdc);
BOTW_EXPORT(0x02865a98, &helper_RemainsWaterBulletController_02865a98);
BOTW_EXPORT(0x02865afc, &helper_RemainsWaterBulletController_02865afc);
BOTW_EXPORT(0x028682c0, &helper_RemainsWaterBulletController_028682c0);
BOTW_EXPORT(0x02868454, &helper_RemainsWaterBulletController_02868454);
BOTW_EXPORT(0x028687fc, &helper_RemainsWaterChaseBulletRoot_028687fc);
BOTW_EXPORT(0x02868880, &helper_RemainsWaterChaseBulletRoot_02868880);
BOTW_EXPORT(0x02868914, &helper_RemainsWaterChaseBulletRoot_02868914);
BOTW_EXPORT(0x02868b0c, &helper_RemainsWaterChaseBulletRoot_02868b0c);
BOTW_EXPORT(0x02868ca8, &helper_RemainsWaterChaseBulletRoot_02868ca8);
BOTW_EXPORT(0x0286955c, &helper_RemainsWaterChaseBulletRoot_0286955c);
BOTW_EXPORT(0x0286af00, &helper_RemainsWaterNormal_0286af00);
BOTW_EXPORT(0x0286bad4, &helper_RemainsWaterRoot_0286bad4);
BOTW_EXPORT(0x0286c4bc, &helper_RemainsWaterWeakPointRoot_0286c4bc);
BOTW_EXPORT(0x0286d5a8, &helper_RemainsWindBatteryAttack_0286d5a8);
BOTW_EXPORT(0x0286dd30, &helper_RemainsWindBatteryAttack_0286dd30);
BOTW_EXPORT(0x0286e3c4, &helper_RemainsWindBatteryRoot_0286e3c4);
BOTW_EXPORT(0x0286fc2c, &helper_RemainsWindBatteryRoot_0286fc2c);
BOTW_EXPORT(0x0286fd30, &helper_RemainsWindBatteryRoot_0286fd30);
BOTW_EXPORT(0x0286fd84, &helper_RemainsWindBatteryRoot_0286fd84);
BOTW_EXPORT(0x02870af4, &helper_RemainsWindRoot_02870af4);
BOTW_EXPORT(0x02870b44, &helper_RemainsWindRoot_02870b44);
BOTW_EXPORT(0x02870c64, &helper_RemainsWindRoot_02870c64);
BOTW_EXPORT(0x028715d8, &helper_RememberMesOneActorEnemyRoot_028715d8);
BOTW_EXPORT(0x02871cfc, &helper_RemoteBomb_02871cfc);
BOTW_EXPORT(0x02871eb4, &helper_RemoteBomb_02871eb4);
BOTW_EXPORT(0x028731c4, &helper_RepeatByLargeDamage_028731c4);
BOTW_EXPORT(0x028789a4, &helper_RodRoot_028789a4);
BOTW_EXPORT(0x028798a0, &helper_RupeeRabbitNormal_028798a0);
BOTW_EXPORT(0x0287db5c, &helper_SandwormBattle_0287db5c);
BOTW_EXPORT(0x0287deb8, &helper_SandwormBattle_0287deb8);
BOTW_EXPORT(0x0287dfd8, &helper_SandwormBattle_0287dfd8);
BOTW_EXPORT(0x028810d8, &helper_SandwormCircleMoveTarget_028810d8);
BOTW_EXPORT(0x0288141c, &helper_SandwormCircleMoveTarget_0288141c);
BOTW_EXPORT(0x02883954, &helper_SandwormLost_02883954);
BOTW_EXPORT(0x0288396c, &helper_SandwormLost_0288396c);
BOTW_EXPORT(0x02885f68, &helper_SandwormNoticeSound_02885f68);
BOTW_EXPORT(0x028881ec, &helper_SandwormRoam_028881ec);
BOTW_EXPORT(0x02888fb4, &helper_SandwormRoot_02888fb4);
BOTW_EXPORT(0x0288a454, &helper_SandwormRoot_0288a454);
BOTW_EXPORT(0x0288ac9c, &helper_SandwormRRoot_0288ac9c);
BOTW_EXPORT(0x0288c460, &helper_SandwormRRoot_0288c460);
BOTW_EXPORT(0x028916b8, &helper_SeqHiddenOctarockSearch_028916b8);
BOTW_EXPORT(0x02894d18, &helper_SeqPursuit_02894d18);
BOTW_EXPORT(0x02895364, &helper_SeqRandomRepeat_02895364);
BOTW_EXPORT(0x028976bc, &helper_SeqTimeredTwoAction_028976bc);
BOTW_EXPORT(0x02898cc8, &helper_SeqTwoLineReachableTarget_02898cc8);
BOTW_EXPORT(0x02898fc0, &helper_SeqTwoLineReachableTarget_02898fc0);
BOTW_EXPORT(0x0289e308, &helper_ShootingEnemyBattle_0289e308);
BOTW_EXPORT(0x0289ece4, &helper_ShootingEnemyFindPlayer_0289ece4);
BOTW_EXPORT(0x028a1f14, &helper_SimpleASBridge_028a1f14);
BOTW_EXPORT(0x028a1f68, &helper_SimpleASBridge_028a1f68);
BOTW_EXPORT(0x028a24a0, &helper_SimpleASBridge_028a24a0);
BOTW_EXPORT(0x028a2514, &helper_SimpleASBridge_028a2514);
BOTW_EXPORT(0x028a2574, &helper_SimpleASBridge_028a2574);
BOTW_EXPORT(0x028a25d4, &helper_SimpleASBridge_028a25d4);
BOTW_EXPORT(0x028a400c, &helper_SimpleKokkoRoot_028a400c);
BOTW_EXPORT(0x028a49a8, &helper_SimpleKokkoRoot_028a49a8);
BOTW_EXPORT(0x028a5b34, &helper_SimpleLiftable_028a5b34);
BOTW_EXPORT(0x028a6930, &helper_SimpleShootingEnemyFindPlayer_028a6930);
BOTW_EXPORT(0x028a91b8, &helper_SiteBossApproachRoot_028a91b8);
BOTW_EXPORT(0x028a9dd0, &helper_SiteBossApproachRoot_028a9dd0);
BOTW_EXPORT(0x028ab1ec, &helper_SiteBossAttackRoot_028ab1ec);
BOTW_EXPORT(0x028ab390, &helper_SiteBossAttackRoot_028ab390);
BOTW_EXPORT(0x028abc3c, &helper_SiteBossBigFlameBall_028abc3c);
BOTW_EXPORT(0x028abd40, &helper_SiteBossBigFlameBall_028abd40);
BOTW_EXPORT(0x028b1e18, &helper_SiteBossFlameBall_028b1e18);
BOTW_EXPORT(0x028b22a8, &helper_SiteBossFlameBall_028b22a8);
BOTW_EXPORT(0x028b26c4, &helper_SiteBossFlameBall_028b26c4);
BOTW_EXPORT(0x028b27d0, &helper_SiteBossFlameBall_028b27d0);
BOTW_EXPORT(0x028b603c, &helper_SiteBossIceSplinterRoot_028b603c);
BOTW_EXPORT(0x028b62a8, &helper_SiteBossIceSplinterRoot_028b62a8);

} // namespace uking::ai
