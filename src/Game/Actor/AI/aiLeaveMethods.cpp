// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void leave_AddPlayerLargeAttackJustGuard(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xefffffffu);
}

void leave_AmbushableWeaponShoot(ksys::act::ai::Ai* self) {
    auto* res = botw::abi::call<void*>(0x02c19610u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 =
        botw::abi::call<u32>(0x037a7ef0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)));
    if (res_2 != 0) {
        botw::abi::call<void>(
            0x034a9cb8u, res_2,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u)));
    }
}

void leave_AssassinBossFirstBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02596e60u, self);
    botw::abi::call<void>(0x024ee068u, self, 0x6u, 0x0u);
}

void leave_AssassinBossFirstRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x024f68d4u, self);
    fieldAt<u8>(self, 0x1ccu) = static_cast<u8>(0x0u);
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100ce4c8u>("TgtBarrier"));
        botw::abi::call<void>(0x02c1a8b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr());
    }
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1b4u));
}

void leave_AssassinBossRoot(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1c4u)) == 0)) {
        botw::abi::call<void>(0x024f3a30u, self);
    }
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1ecu));
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100cedccu>("TgtBarrier"));
        botw::abi::call<void>(0x02c1a8b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              key_0.ptr());
    }
    fieldAt<u8>(self, 0x294u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x200u) = static_cast<u8>(0x0u);
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344f3d8u, res, 0x0u, 0xffffffffu);
    }
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x204u));
    botw::abi::call<void>(0x024f68d4u, self);
}

void leave_AssassinMiddleMagicAfter(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x28u) != 0)) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x02921078u);
}

void leave_BalloonPlantNormal(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x2cu));
    if (res != 0) {
        botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x2cu));
    }
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) != 0) {
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x2cu));
    } else {
        if (!(fieldAt<u8>(self, 0x30u) == 0)) {
            botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x2cu));
        }
    }
}

void leave_BeeSwarmReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0250f23cu, self);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x80000000u);
}

void leave_BirdDead(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344a37cu, res, static_cast<f32>(fieldAt<be<f32>>(self, 0x24u)));
    }
}

void leave_BokoblinArrowBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x68u));
}

void leave_BokoblinRestraint(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x38u));
    botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_ChaseSound(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)) == 0)) {
        botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
        fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    }
}

void leave_ChuchuRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x154u));
    botw::abi::call<void>(0x025e83d8u, self);
}

void leave_CommonPickedItem(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_CookPotRoot(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x030ea310u, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x030ea31cu, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x02556270u, self);
        }
    }
    const u32 res_3 = botw::abi::call<u32>(0x030ea31cu, self);
    if (res_3 == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0)) {
            if (!(static_cast<const void*>(rawPtr(
                      fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) !=
                  static_cast<const void*>((reinterpret_cast<u8*>(self) + 0x1f0u)))) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) = 0x0u;
            }
        }
    }
}

void leave_DgnObj_DLC_CW_WithEntityBody00(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02560280u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) == 0)) {
        if (!((static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x24u)) &
               0x1u) == 0)) {
            botw::abi::call<void>(0x03458474u, static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)));
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        const u32 res = botw::abi::call<u32>(
            0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            rodataStr<0x100e00f8u>("BodyParts_00"), rodataStr<0x100e00ecu>("RigidBody_0"));
        if (res != 0) {
            botw::abi::call<void>(0x03485f68u, res);
        }
    }
}

void leave_DgnObj_DLC_SliderBlock(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0379884cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_EnemyBaseFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(self, 0x7cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) & 0xfffffffbu);
    botw::abi::call<void>(0x02592c40u, self);
}

void leave_EnemyCalledAppear(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f94cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            1.0f);
        botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
}

void leave_EnemyDefaultReaction(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x3au) == 0)) {
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x100e9a0cu>("Grab"));
    }
    fieldAt<be<u32>>(self, 0x30u) = 0xffffffffu;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xefffffffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x7fffffffu);
}

void leave_EnemyFindShootable(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    }
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_EnemyLiftShootItem(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    }
}

void leave_FishGoToAndNibble(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x03485c18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)));
    if (res != 0) {
        botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)));
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x03486c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)));
        if (res_2 != 0) {
            botw::abi::call<void>(0x03485f68u, static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)));
        }
    }
}

void leave_FishRoot(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x12cu)) == 0)) {
        botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x12cu)));
    }
    fieldAt<be<u32>>(self, 0x12cu) = 0x0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)) == 0)) {
        botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)));
    }
    fieldAt<be<u32>>(self, 0x130u) = 0x0u;
    botw::abi::call<void>(0x02534b38u, self);
}

void leave_FreezeInWaterSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026d8580u, self);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) = static_cast<u8>(0x0u);
}

void leave_GanonBeastReaction(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x7fffffffu);
}

void leave_GanonBeastRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b3d298u, (reinterpret_cast<u8*>(self) + 0x2cu));
    const u32 res = botw::abi::call<u32>(0x030ea310u, self);
    if (res != 0) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104637acu>()) == 0)) {
            botw::abi::call<void>(0x02a2fd84u,
                                  static_cast<u32>(botw::global_at<be<u32>, 0x104637acu>()),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
}

void leave_GolemReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b3277cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 200.0f);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x7fffffffu);
}

void leave_GolemWeakPointRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0296ed68u, self);
    botw::abi::call<void>(0x02c1b4c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x144u));
}

void leave_GuardianMiniBeamAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029509acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x026a5294u, self);
}

void leave_GuideBeamAttackEnemyBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0252e820u, self);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x74u)), 0x0u) == 0)) {
        botw::abi::call<void>(0x02b12dbcu, (reinterpret_cast<u8*>(self) + 0x88u));
    }
    botw::abi::call<void>(0x026a528cu, self);
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x12cu));
}

void leave_ItemAmiiboRoot(ksys::act::ai::Ai* self) {
    const bool flag = aiIsChildFinished(self);
    if (!(flag)) {
        const bool flag_2 = aiIsChildFailed(self);
        if (!(flag_2)) {
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu))) != 1)) {
                fieldAt<be<u32>>(rawPtr(botw::global_at<gptr<void>, 0x104634acu>()), 0x20cu) = 0x3u;
            }
        }
    }
}

void leave_KeeseHangOnCeil(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x1u);
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u);
    }
}

void leave_KokkoRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x174u));
    botw::abi::call<void>(0x027fc514u, self);
}

void leave_KorokTargetRailMove(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x8cu) != 0)) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x10119148u, 0x2u, (reinterpret_cast<u8*>(self) + 0x94u));
    }
    if (!(fieldAt<u8>(self, 0xa4u) == 0)) {
        botw::abi::call<void>(0x026ef160u);
    }
}

void leave_Arrow(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu)) != 0) {
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x11cu));
    } else {
        if (!(fieldAt<u8>(self, 0x120u) == 0)) {
            botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x11cu));
        }
    }
    botw::abi::call<void>(0x026fc8b8u, self);
}

void leave_LastBossDemoWarpRoot(ksys::act::ai::Ai* self) {
    virtualCall<void>(self, 0xcu, 36u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xffffffdfu);
}

void leave_LifeChangeDemoCaller(ksys::act::ai::Ai* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (res != 0) {
        fieldAt<u8>(res, 0x18u) = static_cast<u8>(0x0u);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1a8u)) == 0)) {
        botw::abi::call<void>(0x02b27174u, (reinterpret_cast<u8*>(self) + 0x3cu));
    }
}

void leave_Lifted(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378b1f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x02951d24u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0xbfffffffu);
    } else {
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1011f4b4u>("Catch"));
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1011f4bcu>("Pick"));
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1011f4d0u>("NoticeDo"));
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1011f4acu>("AutoAim"));
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1011f4c4u>("NameBalloon"));
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0xbfffffffu);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0)) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)), 0x10u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                 0x10u)) &
             0xfffff7ffu);
    }
}

void leave_LumberjackFallenTree(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02732a60u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) == 0)) {
        botw::abi::call<void>(0x02afc2e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)));
    }
}

void leave_LumberjackTree(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027360a4u, self);
    botw::abi::call<void>(0x02736044u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1f8u)) == 0)) {
        botw::abi::call<void>(0x03458474u, static_cast<u32>(fieldAt<be<u32>>(self, 0x1f8u)));
    }
}

void leave_LynelAttackThroughMove(ksys::act::ai::Ai* self) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res != 0) {
        botw::abi::call<void>(0x03471628u, res);
    }
}

void leave_LynelRodeo(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x7fffffffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) = 0x0u;
}

void leave_LynelRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025e83d8u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2e4u)) == 0)) {
        botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(self) + 0x2dcu));
    }
    botw::abi::call<void>(0x02b3a988u, (reinterpret_cast<u8*>(self) + 0x1a8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_LynelWarp(ksys::act::ai::Ai* self) {
    aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                         rodataStr<0x10124968u>("JumpRide"));
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x434u) = static_cast<u8>(0x0u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
          0)) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)), 0x90u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                 0x90u)) |
             0x80000u);
    }
}

void leave_MagneShaftRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027594c4u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) == 0)) {
        if (!((static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x24u)) &
               0x1u) == 0)) {
            botw::abi::call<void>(0x03458474u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)));
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        const u32 res = botw::abi::call<u32>(
            0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            rodataStr<0x10125524u>("BodyParts_00"), rodataStr<0x10125518u>("RigidBody_0"));
        if (res != 0) {
            botw::abi::call<void>(0x03485f68u, res);
        }
    }
}

void leave_MagneSliderBlockRootThunder(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027594c4u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) == 0)) {
        if (!((static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x24u)) &
               0x1u) == 0)) {
            botw::abi::call<void>(0x03458474u, static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)));
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        const u32 res = botw::abi::call<u32>(
            0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            rodataStr<0x101259bcu>("BodyParts_00"), rodataStr<0x101259b4u>("Body"));
        if (res != 0) {
            botw::abi::call<void>(0x03485f68u, res);
        }
    }
}

void leave_Magnetglove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0379884cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_MimicCliffStopEnemyNormal(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x029530a0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x144u));
    botw::abi::call<void>(0x0254d1fcu, self);
}

void leave_MimicEnemyFindPlayer(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02592d54u, self);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_MoriblinSpearBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x50u));
}

void leave_MoriblinUnarmedBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x50u));
}

void leave_NPCClerkRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027bd778u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x310u)) == 0)) {
        const u32 res = botw::abi::call<u32>(0x030ea310u, self);
        if (res != 0) {
            botw::abi::call<void>(0x02b27174u, (reinterpret_cast<u8*>(self) + 0x1a4u));
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x030ea31cu, self);
            if (res_2 == 0) {
                botw::abi::call<void>(0x02b27174u, (reinterpret_cast<u8*>(self) + 0x1a4u));
            }
        }
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10469a30u>()) == 0)) {
        botw::abi::call<void>(0x02ec8278u,
                              static_cast<u32>(botw::global_at<be<u32>, 0x10469a30u>()));
    }
}

void leave_NPCConfrontEnemy(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x8u) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x8u)) &
         0xffffffffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0xcu) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0xcu)) &
         0xfffbffffu);
    botw::abi::call<void>(0x0294c5ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
}

void leave_NPCGerudoQueenRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02e1cb18u, 0x0u, 0x104e4d50u, 0x0u);
    botw::abi::call<void>(0x02e1cb18u, 0x0u, 0x104e4d58u, 0x0u);
    fieldAt<u8>(self, 0x1a8u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x027bd778u, self);
}

void leave_NPCRunaway(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x8u) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x8u)) &
         0xffffffffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0xcu) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0xcu)) &
         0xfffbffffu);
    botw::abi::call<void>(0x0294c5ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
}

void leave_NPCSurprised(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294c5ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x0339bf38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_OutOfScreen(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x10u) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x10u)) &
         0xffffffbfu);
}

void leave_PillarCrack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x20u));
}

void leave_PreyDropItemRoot(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) ==
          0)) {
        botw::abi::call<void>(
            0x0313bb18u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)),
            0x11u, 0x1u);
    }
    botw::abi::call<void>(0x027fc514u, self);
}

void leave_PreyLookAtTarget(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        if (!(fieldAt<u8>(self, 0x38u) == 0)) {
            fieldAt<u8>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x26cu) =
                static_cast<u8>((fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                                             0x26cu) |
                                 0x2u));
        }
    }
}

void leave_PriestBossActorEnemyRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025e83d8u, self);
    botw::abi::call<void>(0x027ffe14u, self, 0x0u);
    botw::abi::call<void>(0x02b51bb8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          fieldAt<u8>(self, 0x168u));
}

void leave_PriestBossActorGiantRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0280c42cu, self);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u) = static_cast<u8>(0x0u);
}

void leave_PriestBossCircleFormationRush(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0281bdccu, self);
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344bafcu, res);
    }
}

void leave_PriestBossFastWarpAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028dab84u, self);
    const bool flag_2 = aiIsChildFinished(self);
    if (!(flag_2)) {
        botw::abi::call<void>(0x02b50a38u, 0x0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
}

void leave_PriestBossGiantReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025a1dd8u, self);
    const u32 res = botw::abi::call<u32>(0x0383f634u, (reinterpret_cast<u8*>(self) + 0x40u));
    if (res != 0) {
        botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x40u));
    }
}

void leave_PriestBossGiantStageRotRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027fea38u, self);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u) = static_cast<u8>(0x0u);
}

void leave_PriestBossIronBallRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x027fea38u, self);
    virtualCall<void>(self, 0xcu, 34u);
    fieldAt<be<u32>>(self, 0x1c4u) = 0x0u;
}

void leave_PriestBossIronBallStageRotate(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02826568u, self);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x558u)), 0x0u) = static_cast<u8>(0x0u);
}

void leave_PriestBossMetaAIRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028303d4u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)) == 0)) {
        botw::abi::call<void>(0x02b4b284u, static_cast<u32>(fieldAt<be<u32>>(self, 0xc4u)));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317cfe8u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
}

void leave_PriestBossWalkAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02c19cc4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_RangeAttackSelect(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x30u));
}

void leave_ReflectableThrown(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02c1a588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x28u));
}

void leave_RemainsFireBattleMove(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x10u) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x10u)) &
         0xffffffbfu);
}

void leave_RemainsWaterRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02863280u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
        if (!(static_cast<const void*>(
                  rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) !=
              static_cast<const void*>((reinterpret_cast<u8*>(self) + 0x30u)))) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) = 0x0u;
        }
    }
}

void leave_RestreintTired(ksys::act::ai::Ai* self) {
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) = static_cast<u8>(0x0u);
}

void leave_ReuseBulletPartsRoot(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x030ea310u, self);
    if (res == 0) {
        const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x03195b04u, res_2);
        }
    }
}

void leave_SandwormAttackMove(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x3cu));
}

void leave_SandwormFindTarget(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02c1a924u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_SandwormNoticeSound(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x68u));
    botw::abi::call<void>(0x02885a2cu, self);
    const u32 res =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0249901cu, res, 0x4u);
    }
}

void leave_SandwormReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025a1dd8u, self);
    botw::abi::call<void>(0x02c1a924u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_SandwormRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x17cu));
    botw::abi::call<void>(0x02888fb4u, self, 0x0u, 0x0u);
    botw::abi::call<void>(0x025e83d8u, self);
}

void leave_SandwormRRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x180u));
    botw::abi::call<void>(0x0288ac9cu, self, 0x0u, 0x0u);
    botw::abi::call<void>(0x025e83d8u, self);
}

void leave_SeqAnimalAttack(ksys::act::ai::Ai* self) {
    fieldAt<u8>(self, 0x34u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* res = botw::abi::call<void*>(0x02b757a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<f32>>(res, 0x70u) = static_cast<f32>(fieldAt<be<f32>>(res, 0x6cu));
    }
}

void leave_SeqHiddenOctarockSearch(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x20u) == 0)) {
        aiCallWithName<void>(0x0339bd18u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1014fa90u>("AutoAimHidden"));
    }
    if (!(fieldAt<u8>(self, 0x21u) != 0)) {
        aiCallWithName<void>(0x0339bd38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1014fa88u>("AutoAim"));
    }
}

void leave_SeqOctarockAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02892f64u, self, 0x0u);
    botw::abi::call<void>(0x028966acu);
}

void leave_SeqOctarockWigReaction(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0x7fffffffu);
    botw::abi::call<void>(0x028966acu);
}

void leave_SiteBossArrowRainAttack(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028c3be0u, self);
    if (!(fieldAt<u8>(self, 0x391u) != 0)) {
        virtualCall<void>(self, 0xcu, 41u);
    }
}

void leave_SiteBossShootNormalArrowRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028cbf98u, self);
    const u32 res =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0378a24cu, res, 0x0u);
        botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    }
    if (!(fieldAt<u8>(self, 0x214u) != 0)) {
        virtualCall<void>(self, 0xcu, 40u);
    }
}

void leave_SiteBossSwordSeqThreeAI(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(self, 0x3cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) + 0x1u);
}

void leave_StalEnemyGrabShootOwnPart(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
}

void leave_StalEnemyRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x20u));
}

void leave_StalGiantSleepNormal(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        botw::abi::call<void>(0x028fa8f8u, self);
        botw::abi::call<void>(0x02b7b744u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    } else {
        if (fieldAt<u8>(self, 0x70u) != 0) {
            botw::abi::call<void>(
                0x0317f700u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                0x0u);
            botw::abi::call<void>(0x028fa8f8u, self);
            botw::abi::call<void>(0x02b7b744u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        } else {
            botw::abi::call<void>(
                0x0317f94cu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                1.0f);
            botw::abi::call<void>(0x0317be7cu,
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
            botw::abi::call<void>(0x028fa8f8u, self);
            botw::abi::call<void>(0x02b7b744u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
}

void leave_StalPartNormal(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02b74ac8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(
            0x0348e0e0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            fieldAt<u8>(self, 0x9cu));
    }
    botw::abi::call<void>(0x028fd050u, self, 0x1u);
}

void leave_StalPartRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x028fec9cu, self);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x028fed24u, self, 0x0u);
    botw::abi::call<void>(0x0378b1f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x02951d24u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_StoneShootEnemyBattle(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02596e60u, self);
    botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x54u));
    botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
}

void leave_SwarmReaction(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0290d6e4u, self);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x80000000u);
}

void leave_SwarmStopTimerEscape(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x50u)) != 0) {
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x50u));
    } else {
        if (!(fieldAt<u8>(self, 0x54u) == 0)) {
            botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x50u));
        }
    }
    botw::abi::call<void>(0x0290c340u, self);
}

void leave_WillBallOperated(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfdffffffu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
}

void leave_WizzrobeBlownOff(ksys::act::ai::Ai* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344ba78u, res, 0x10549dd0u);
    }
}

void leave_WizzrobeCombat(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x318u) == 0)) {
        if (!((static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x5c0u) == 0)) {
            const u32 res = botw::abi::call<u32>(
                0x02a27ac4u, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x5c0u),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res != 0) {
                botw::abi::call<void>(
                    0x02a279dcu,
                    (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x5c0u),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            }
        }
    }
}

void leave_WizzrobeRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025e83d8u, self);
    if (!(fieldAt<u8>(self, 0x154u) == 0)) {
        botw::abi::call<void>(0x02b828b0u, (reinterpret_cast<u8*>(self) + 0x148u));
    }
}

void leave_WolfLinkFollowPlayerRoot(ksys::act::ai::Ai* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0xe8u, 131u);
    if (res != 0) {
        fieldAt<be<f32>>(res, 0xdcu) = 1.0f;
        botw::abi::call<void>(0x026b3da4u, self);
        return;
    } else {
        aiSetFailed(self);
        return;
    }
}

void leave_WolfLinkNormalRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02999cd8u, self);
    fieldAt<be<u32>>(self, 0x124u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu));
    fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1014u) = static_cast<u16>(
        (static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1014u)) &
         0xfffffbffu));
    fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1014u) = static_cast<u16>(
        (static_cast<u16>(fieldAt<be<u16>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x1014u)) &
         0xfffff7ffu));
}

void leave_WolfLinkSeqAttack(ksys::act::ai::Ai* self) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res != 0) {
        botw::abi::call<void>(0x03471628u, res);
        return;
    } else {
        aiSetFailed(self);
        return;
    }
}

void leave_ZoraHeroRelicBattleRoot(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0)) {
        if (!(static_cast<const void*>(
                  rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) !=
              static_cast<const void*>((reinterpret_cast<u8*>(self) + 0x2cu)))) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) = 0x0u;
        }
    }
    auto* res = botw::abi::call<void*>(0x02c19614u);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x101781d4u>("HeadSensor"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x03485f68u, res_2);
    }
}

void leave_ZoraHeroSoulGiftRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026a82acu, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0)) {
        botw::abi::call<void>(
            0x0370d910u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x0u, 0x0u, 0x0u);
    }
}

void leave_PlayerCamera(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02a2cc34u, static_cast<u32>(botw::global_at<be<u32>, 0x10463798u>()));
}

void leave_PlayerDead(ksys::act::ai::Ai* self) {
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x844u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x844u)) &
         0xfffffffeu);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xffffffefu);
    auto* res = botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(res, 0xe8u) = (static_cast<u32>(fieldAt<be<u32>>(res, 0xe8u)) | 0x8u);
    }
}

void leave_PlayerZoraRide(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x90u) == 0)) {
        botw::abi::call<void>(0x0379884cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    botw::abi::call<void>(0x0378b1f0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x02d75480u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

void leave_WeaponEquipedAI(ksys::act::ai::Ai* self) {
    if (!(fieldAt<u8>(self, 0x21u) == 0)) {
        botw::abi::call<void>(0x03277fccu, self, 0x1u);
    }
    botw::abi::call<void>(0x03278efcu, self);
    botw::abi::call<void>(0x03279734u, self);
    if (!(fieldAt<u8>(self, 0x20u) == 0)) {
        botw::abi::call<void>(0x03278960u, self);
        fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
    }
}

void leave_HorseEscapeRouteRailAI(ksys::act::ai::Ai* self) {}

void leave_NPCTerrorAI(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0339bf38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) ==
          0)) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)),
                    0xb0u) = static_cast<u8>(0x0u);
    }
}

BOTW_EXPORT(0x024c18e8, &leave_AddPlayerLargeAttackJustGuard);
BOTW_EXPORT(0x024cb850, &leave_AmbushableWeaponShoot);
BOTW_EXPORT(0x024ee3e4, &leave_AssassinBossFirstBattle);
BOTW_EXPORT(0x024f12b8, &leave_AssassinBossFirstRoot);
BOTW_EXPORT(0x024f3e48, &leave_AssassinBossRoot);
BOTW_EXPORT(0x02500378, &leave_AssassinMiddleMagicAfter);
BOTW_EXPORT(0x0250bc7c, &leave_BalloonPlantNormal);
BOTW_EXPORT(0x0250fc48, &leave_BeeSwarmReaction);
BOTW_EXPORT(0x02513c9c, &leave_BirdDead);
BOTW_EXPORT(0x0251a0e0, &leave_BokoblinArrowBattle);
BOTW_EXPORT(0x0251cb28, &leave_BokoblinRestraint);
BOTW_EXPORT(0x0253a014, &leave_ChaseSound);
BOTW_EXPORT(0x025451f4, &leave_ChuchuRoot);
BOTW_EXPORT(0x02551244, &leave_CommonPickedItem);
BOTW_EXPORT(0x0255631c, &leave_CookPotRoot);
BOTW_EXPORT(0x025617dc, &leave_DgnObj_DLC_CW_WithEntityBody00);
BOTW_EXPORT(0x02563190, &leave_DgnObj_DLC_SliderBlock);
BOTW_EXPORT(0x02592d54, &leave_EnemyBaseFindPlayer);
BOTW_EXPORT(0x02598958, &leave_EnemyCalledAppear);
BOTW_EXPORT(0x025a1dd8, &leave_EnemyDefaultReaction);
BOTW_EXPORT(0x025ac44c, &leave_EnemyFindShootable);
BOTW_EXPORT(0x025b9a90, &leave_EnemyLiftShootItem);
BOTW_EXPORT(0x0260c56c, &leave_FishGoToAndNibble);
BOTW_EXPORT(0x02610ad4, &leave_FishRoot);
BOTW_EXPORT(0x02629314, &leave_FreezeInWaterSelect);
BOTW_EXPORT(0x02637ae4, &leave_GanonBeastReaction);
BOTW_EXPORT(0x026388b8, &leave_GanonBeastRoot);
BOTW_EXPORT(0x0265fc48, &leave_GolemReaction);
BOTW_EXPORT(0x026669ac, &leave_GolemWeakPointRoot);
BOTW_EXPORT(0x02684548, &leave_GuardianMiniBeamAttack);
BOTW_EXPORT(0x026a5294, &leave_GuideBeamAttackEnemyBattle);
BOTW_EXPORT(0x026d9e58, &leave_ItemAmiiboRoot);
BOTW_EXPORT(0x026e08c4, &leave_KeeseHangOnCeil);
BOTW_EXPORT(0x026e7940, &leave_KokkoRoot);
BOTW_EXPORT(0x026f2a58, &leave_KorokTargetRailMove);
BOTW_EXPORT(0x02704f30, &leave_Arrow);
BOTW_EXPORT(0x0271a964, &leave_LastBossDemoWarpRoot);
BOTW_EXPORT(0x0272c87c, &leave_LifeChangeDemoCaller);
BOTW_EXPORT(0x0272de6c, &leave_Lifted);
BOTW_EXPORT(0x02733aa8, &leave_LumberjackFallenTree);
BOTW_EXPORT(0x02737db4, &leave_LumberjackTree);
BOTW_EXPORT(0x0273b304, &leave_LynelAttackThroughMove);
BOTW_EXPORT(0x027511b0, &leave_LynelRodeo);
BOTW_EXPORT(0x02752968, &leave_LynelRoot);
BOTW_EXPORT(0x02755ee4, &leave_LynelWarp);
BOTW_EXPORT(0x02759088, &leave_MagneShaftRoot);
BOTW_EXPORT(0x02759eb8, &leave_MagneSliderBlockRootThunder);
BOTW_EXPORT(0x0275ce68, &leave_Magnetglove);
BOTW_EXPORT(0x0276471c, &leave_MimicCliffStopEnemyNormal);
BOTW_EXPORT(0x02765408, &leave_MimicEnemyFindPlayer);
BOTW_EXPORT(0x0276bbc8, &leave_MoriblinSpearBattle);
BOTW_EXPORT(0x0276ec40, &leave_MoriblinUnarmedBattle);
BOTW_EXPORT(0x02795e20, &leave_NPCClerkRoot);
BOTW_EXPORT(0x0279e4b4, &leave_NPCConfrontEnemy);
BOTW_EXPORT(0x027a06d8, &leave_NPCGerudoQueenRoot);
BOTW_EXPORT(0x027c37cc, &leave_NPCRunaway);
BOTW_EXPORT(0x027c7d40, &leave_NPCSurprised);
BOTW_EXPORT(0x027e4fc0, &leave_OutOfScreen);
BOTW_EXPORT(0x027e7fc8, &leave_PillarCrack);
BOTW_EXPORT(0x027eef40, &leave_PreyDropItemRoot);
BOTW_EXPORT(0x027efcb8, &leave_PreyLookAtTarget);
BOTW_EXPORT(0x02800648, &leave_PriestBossActorEnemyRoot);
BOTW_EXPORT(0x02804a28, &leave_PriestBossActorGiantRoot);
BOTW_EXPORT(0x02810b5c, &leave_PriestBossCircleFormationRush);
BOTW_EXPORT(0x0281b2dc, &leave_PriestBossFastWarpAttack);
BOTW_EXPORT(0x02820f54, &leave_PriestBossGiantReaction);
BOTW_EXPORT(0x028238c4, &leave_PriestBossGiantStageRotRoot);
BOTW_EXPORT(0x02829468, &leave_PriestBossIronBallRoot);
BOTW_EXPORT(0x0282aff4, &leave_PriestBossIronBallStageRotate);
BOTW_EXPORT(0x02831628, &leave_PriestBossMetaAIRoot);
BOTW_EXPORT(0x028428e4, &leave_PriestBossWalkAttack);
BOTW_EXPORT(0x0284df4c, &leave_RangeAttackSelect);
BOTW_EXPORT(0x02857f48, &leave_ReflectableThrown);
BOTW_EXPORT(0x0285d4d0, &leave_RemainsFireBattleMove);
BOTW_EXPORT(0x0286b4f4, &leave_RemainsWaterRoot);
BOTW_EXPORT(0x02873b9c, &leave_RestreintTired);
BOTW_EXPORT(0x02875090, &leave_ReuseBulletPartsRoot);
BOTW_EXPORT(0x0287cbbc, &leave_SandwormAttackMove);
BOTW_EXPORT(0x0288312c, &leave_SandwormFindTarget);
BOTW_EXPORT(0x02886c3c, &leave_SandwormNoticeSound);
BOTW_EXPORT(0x02887a4c, &leave_SandwormReaction);
BOTW_EXPORT(0x028898e4, &leave_SandwormRoot);
BOTW_EXPORT(0x0288b6bc, &leave_SandwormRRoot);
BOTW_EXPORT(0x0288dfec, &leave_SeqAnimalAttack);
BOTW_EXPORT(0x028918c0, &leave_SeqHiddenOctarockSearch);
BOTW_EXPORT(0x028930b4, &leave_SeqOctarockAttack);
BOTW_EXPORT(0x02893470, &leave_SeqOctarockWigReaction);
BOTW_EXPORT(0x028a9c10, &leave_SiteBossArrowRainAttack);
BOTW_EXPORT(0x028bea58, &leave_SiteBossShootNormalArrowRoot);
BOTW_EXPORT(0x028e42e4, &leave_SiteBossSwordSeqThreeAI);
BOTW_EXPORT(0x028edbf4, &leave_StalEnemyGrabShootOwnPart);
BOTW_EXPORT(0x028f4c5c, &leave_StalEnemyRoot);
BOTW_EXPORT(0x028fa9dc, &leave_StalGiantSleepNormal);
BOTW_EXPORT(0x028fe258, &leave_StalPartNormal);
BOTW_EXPORT(0x028ff1ec, &leave_StalPartRoot);
BOTW_EXPORT(0x029024f8, &leave_StoneShootEnemyBattle);
BOTW_EXPORT(0x0290dacc, &leave_SwarmReaction);
BOTW_EXPORT(0x0290edc8, &leave_SwarmStopTimerEscape);
BOTW_EXPORT(0x02978b40, &leave_WillBallOperated);
BOTW_EXPORT(0x0297f180, &leave_WizzrobeBlownOff);
BOTW_EXPORT(0x02982d80, &leave_WizzrobeCombat);
BOTW_EXPORT(0x029885d4, &leave_WizzrobeRoot);
BOTW_EXPORT(0x029919c8, &leave_WolfLinkFollowPlayerRoot);
BOTW_EXPORT(0x02999d4c, &leave_WolfLinkNormalRoot);
BOTW_EXPORT(0x0299f54c, &leave_WolfLinkSeqAttack);
BOTW_EXPORT(0x029abbdc, &leave_ZoraHeroRelicBattleRoot);
BOTW_EXPORT(0x029ac2f8, &leave_ZoraHeroSoulGiftRoot);
BOTW_EXPORT(0x02d0112c, &leave_PlayerCamera);
BOTW_EXPORT(0x02d04894, &leave_PlayerDead);
BOTW_EXPORT(0x02d314d4, &leave_PlayerZoraRide);
BOTW_EXPORT(0x032797f4, &leave_WeaponEquipedAI);
BOTW_EXPORT(0x032d6e44, &leave_HorseEscapeRouteRailAI);
BOTW_EXPORT(0x0332a034, &leave_NPCTerrorAI);

} // namespace uking::ai
