// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool init_AddCarriedBase(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) == 0) {
        return true;
    } else {
        const u32 res =
            botw::abi::call<u32>(0x02b1b0a0u, (reinterpret_cast<u8*>(self) + 0x38u), heap);
        if (res != 0) {
            return true;
        } else {
            return false;
        }
    }
}

bool init_AirOctaState(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x025e7548u, self, heap);
    if (res != 0) {
        botw::abi::call<void>(0x02b7f998u, (reinterpret_cast<u8*>(self) + 0x174u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return true;
    } else {
        return false;
    }
}

bool init_AnimalTimelineAI(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x03276d5cu, self);
    if (res != 0) {
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) =
            static_cast<u8>(botw::global_at<u8, 0x10263a00u>());
        botw::abi::call<void>(0x0379c1b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x33u,
                              0x1u);
        return true;
    } else {
        return false;
    }
}

bool init_AssassinBossFirstRangeKeepMove(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x025d7ca0u, self, heap);
    if (res != 0) {
        botw::abi::call<void>(0x024f0460u, self);
        return true;
    } else {
        return false;
    }
}

bool init_AssassinMiddleAzitoRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x0267301cu, self);
    if (res != 0) {
        fieldAt<u8>(self, 0x3b8u) = static_cast<u8>(0x0u);
        return true;
    } else {
        return false;
    }
}

bool init_BirdEscape(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)) == 0) {
        fieldAt<u8>(self, 0x48u) =
            static_cast<u8>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
        return true;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
                0xacu))) != 4) {
            fieldAt<u8>(self, 0x48u) =
                static_cast<u8>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
            return true;
        } else {
            fieldAt<u8>(self, 0x48u) = static_cast<u8>(0x1u);
            return true;
        }
    }
}

bool init_CarryBox(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x02a07930u, (reinterpret_cast<u8*>(self) + 0x54u), heap, 0x0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104636b0u>()) == 0)) {
        botw::abi::call<void>(
            0x02a11afcu, static_cast<u32>(botw::global_at<be<u32>, 0x104636b0u>()),
            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), (reinterpret_cast<u8*>(self) + 0x54u));
    }
    return true;
}

bool init_DgnObj_DLC_DungeonRotateTag(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10463748u>()) == 0)) {
        botw::abi::call<void>(
            0x02a192f0u, static_cast<u32>(botw::global_at<be<u32>, 0x10463748u>()),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    }
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0)) {
        virtualCall<void>(self, 0xcu, 33u);
    }
    return true;
}

bool init_DoorRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u) = static_cast<u8>(0x0u);
    return true;
}

bool init_DragonFireRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x02579490u, self, heap);
    if (res != 0) {
        botw::abi::call<void>(0x0256dff0u, self);
        return true;
    } else {
        return false;
    }
}

bool init_DungeonRotateTag3D(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x40u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b8u));
    u32 res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100e590cu>("FieldBodyGroup"));
        res = botw::abi::call<u32>(0x03420b1cu,
                                   (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x40cu),
                                   (reinterpret_cast<u8*>(self) + 0xb0u), key_0.ptr());
    }
    if (!((res ^ 0x1u) == 0)) {
        fieldAt<be<u32>>(self, 0xb0u) = 0xffffffffu;
    }
    fieldAt<be<u32>>(self, 0xb4u) = 0x0u;
    fieldAt<be<f32>>(self, 0xbcu) =
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) *
         0.0174532924f);
    auto* res_2 = botw::abi::call<void*>(0x0308e5a0u, 0x8u, heap, 0x4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(res_2, 0x4u) = 0x0u;
        fieldAt<be<u32>>(res_2, 0x0u) = 0x0u;
    }
    fieldAt<gptr<void>>(self, 0xc8u) = res_2;
    return true;
}

bool init_DungeonRotateTag4WaterApp(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u) = 0.0f;
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u) = 0.0f;
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u) = 0.0f;
    return true;
}

bool init_ElectricCable(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100e7538u>("ElectricCable"));
        res = botw::abi::call<void*>(0x03be3d94u, key_0.ptr(), heap);
    }
    fieldAt<gptr<void>>(self, 0x48u) = res;
    fieldAt<u8>(res, 0x68u) = static_cast<u8>((fieldAt<u8>(res, 0x68u) & 0xfffffffeu));
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x68u) = static_cast<u8>(
        (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x68u) & 0xfffffffdu));
    return true;
}

bool init_EnemyBaseFindPlayer(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x02591abcu, self);
    botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return true;
}

bool init_EnemyChaseShield(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return true;
}

bool init_EnemyEscapeMove(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return true;
}

bool init_EnemyFortressMgrTag(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u) =
        (reinterpret_cast<u8*>(self) + 0x2cu);
    fieldAt<be<u32>>(self, 0x250u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x30u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
    return true;
}

bool init_EnemyFortressWatchKeepingWait(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x02603380u, self);
    if (res == 0) {
        return false;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x025afe40u, (reinterpret_cast<u8*>(self) + 0x50u));
        if (res_2 != 0) {
            return true;
        } else {
            return false;
        }
    }
}

bool init_EnemyHide(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return true;
}

bool init_EnemyNormal(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x28cu) =
        ((static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) | 0x2u) & 0xfffffffbu);
    return true;
}

bool init_ForestGiantFindPlayer(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x02653024u, self);
    if (res != 0) {
        botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        return true;
    } else {
        return false;
    }
}

bool init_GambleTreasureBoxRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) = static_cast<u8>(0x0u);
    return true;
}

bool init_GanonApproachOnFloorRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0) {
        fieldAt<be<u16>>(self, 0x1e2u) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u16>>(self, 0x1e0u) = static_cast<u16>(0xffffffffu);
    } else {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x100fb5acu>("Head"));
            botw::abi::call<void>(
                0x0398863cu, (reinterpret_cast<u8*>(self) + 0x1e4u),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                key_0.ptr());
        }
    }
    return true;
}

bool init_GanonGrudgeNormal(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x025c2384u, self);
    if (res != 0) {
        fieldAt<be<f32>>(self, 0x2a4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(self, 0x2a8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(self, 0x2acu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        return true;
    } else {
        return false;
    }
}

bool init_GiantEscapeFromDamageWater(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return true;
}

bool init_GiantNavMoveTarget(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return true;
}

bool init_GolemWeakPointRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x0296df0cu, self);
    if (res != 0) {
        virtualCall<void>(self, 0xcu, 35u);
        fieldAt<be<u32>>(self, 0x140u) = 0x0u;
        return true;
    } else {
        return false;
    }
}

bool init_GoronHeroDescendentRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(
        0x0398749cu,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
        (reinterpret_cast<u8*>(self) + 0xb0u));
    return true;
}

bool init_GuardianBeam(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<be<u32>>(self, 0x24u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
    const u32 res =
        botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x10106730u>("Atk"), rodataStr<0x10106728u>("AtkBody"));
    fieldAt<be<u32>>(self, 0x28u) = res;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0) {
        return false;
    } else {
        if (res != 0) {
            return true;
        } else {
            return false;
        }
    }
}

bool init_GuardianBeamAttack(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x0267ac60u);
    if (res != 0) {
        auto* res_2 = botw::abi::call<void*>(0x0308e5a0u, 0x74u, heap, 0x4u);
        if (res_2 == 0) {
            fieldAt<be<u32>>(self, 0x48u) = 0x0u;
        } else {
            botw::abi::call<void>(0x0312534cu, res_2);
            fieldAt<gptr<void>>(res_2, 0x70u) = self;
            fieldAt<be<u32>>(res_2, 0x14u) = 0x10106940u;
            fieldAt<gptr<void>>(self, 0x48u) = res_2;
        }
        return true;
    } else {
        return false;
    }
}

bool init_GuardianMiniRollingAttackMove(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x025d7ca0u, self, heap);
    if (res == 0) {
        return false;
    } else {
        auto* res_2 = botw::abi::call<void*>(0x0308e5a0u, 0x28u, heap, 0x4u);
        if (res_2 == 0) {
            fieldAt<be<u32>>(self, 0x17cu) = 0x0u;
            return false;
        } else {
            if (res_2 != 0) {
                fieldAt<u8>(res_2, 0x8u) = static_cast<u8>(0x0u);
                fieldAt<be<u32>>(res_2, 0x0u) =
                    (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
                fieldAt<be<u32>>(res_2, 0xcu) = 0x1010b3c0u;
                fieldAt<be<u32>>(res_2, 0x4u) = 0x8000021u;
            } else {
                auto* res_3 = botw::abi::call<void*>(0x0308e578u, 0x10u);
                if (res_3 != 0) {
                    fieldAt<u8>(res_3, 0x8u) = static_cast<u8>(0x0u);
                    fieldAt<be<u32>>(res_3, 0x0u) =
                        (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
                    fieldAt<be<u32>>(res_3, 0xcu) = 0x1010b3c0u;
                    fieldAt<be<u32>>(res_3, 0x4u) = 0x8000021u;
                }
            }
            fieldAt<be<u32>>(res_2, 0xcu) = 0x1010b3d8u;
            if ((reinterpret_cast<u8*>(res_2) + 0x10u) != 0) {
                fieldAt<be<u32>>((reinterpret_cast<u8*>(res_2) + 0x10u), 0x0u) =
                    static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
                fieldAt<be<u32>>((reinterpret_cast<u8*>(res_2) + 0x10u), 0x4u) =
                    static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
                fieldAt<u8>((reinterpret_cast<u8*>(res_2) + 0x10u), 0x10u) = static_cast<u8>(0x0u);
                fieldAt<be<u32>>((reinterpret_cast<u8*>(res_2) + 0x10u), 0x8u) =
                    static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
                fieldAt<be<f32>>((reinterpret_cast<u8*>(res_2) + 0x10u), 0xcu) = 0.0f;
                if ((reinterpret_cast<u8*>(res_2) + 0x24u) != 0) {
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(res_2) + 0x24u), 0x0u) = 0x0u;
                } else {
                    auto* res_4 = botw::abi::call<void*>(0x0308e578u, 0x4u);
                    if (res_4 != 0) {
                        fieldAt<be<u32>>(res_4, 0x0u) = 0x0u;
                    }
                }
            } else {
                auto* res_5 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                if (res_5 != 0) {
                    fieldAt<be<u32>>(res_5, 0x0u) =
                        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
                    fieldAt<be<u32>>(res_5, 0x4u) =
                        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
                    fieldAt<u8>(res_5, 0x10u) = static_cast<u8>(0x0u);
                    fieldAt<be<u32>>(res_5, 0x8u) =
                        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
                    fieldAt<be<f32>>(res_5, 0xcu) = 0.0f;
                    if ((reinterpret_cast<u8*>(res_5) + 0x14u) != 0) {
                        fieldAt<be<u32>>((reinterpret_cast<u8*>(res_5) + 0x14u), 0x0u) = 0x0u;
                    } else {
                        auto* res_6 = botw::abi::call<void*>(0x0308e578u, 0x4u);
                        if (res_6 != 0) {
                            fieldAt<be<u32>>(res_6, 0x0u) = 0x0u;
                        }
                    }
                }
            }
            fieldAt<gptr<void>>(self, 0x17cu) = res_2;
            if (res_2 == 0) {
                return false;
            } else {
                return true;
            }
        }
    }
}

bool init_KakarikoKokkoTimeline(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x024de9a4u, self);
    if (res == 0) {
        return false;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) !=
            0) {
            fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)),
                0x1c0u) =
                (static_cast<u32>(fieldAt<be<u32>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)),
                     0x1c0u)) |
                 0x2u);
            botw::abi::call<void>(0x026ddcdcu, self);
            return true;
        } else {
            return false;
        }
    }
}

bool init_KeepBackSelect(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u) ==
          botw::global_at<u8, 0x10263a00u>())) {
        botw::abi::call<void>(
            0x0398863cu, (reinterpret_cast<u8*>(self) + 0x40u),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
            (reinterpret_cast<u8*>(self) + 0x30u));
    }
    return true;
}

bool init_LandingChemicalBall(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x0294ba8cu);
    if (res != 0) {
        return true;
    } else {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u) ==
            botw::global_at<u8, 0x10263a00u>()) {
            return true;
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x02714290u, self);
            if (res_2 != 0) {
                return true;
            } else {
                return false;
            }
        }
    }
}

bool init_LastBossRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104637acu>()) == 0)) {
        botw::abi::call<void>(0x02a2fcdcu,
                              static_cast<u32>(botw::global_at<be<u32>, 0x104637acu>()),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    }
    fieldAt<u8>(self, 0x60u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x61u) = static_cast<u8>(0x0u);
    return true;
}

bool init_MasterSwordRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0xacu)), 0x0u) =
        (reinterpret_cast<u8*>(self) + 0xb0u);
    const bool res = botw::abi::call<bool>(0x0327a894u, self);
    return res;
}

bool init_NavMove(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::abi::call<void>(0x0295ab5cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return true;
}

bool init_NPCAttentionAI(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0) {
        fieldAt<be<f32>>(self, 0x44u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
        return true;
    } else {
        fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(fieldAt<be<f32>>(
            rawPtr(fieldAt<gptr<void>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x39cu)),
                0x9cu)),
            0x400u));
        return true;
    }
}

bool init_NPCClerkRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x027b83f0u, self);
    if (res != 0) {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1012e148u>("ClerkAsk"));
            botw::abi::call<void>(0x02b271d4u, (reinterpret_cast<u8*>(self) + 0x1a4u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x4u),
                                  key_0.ptr());
        }
        return true;
    } else {
        return false;
    }
}

bool init_PriestBossActorEnemyRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x025e7548u, self, heap);
    if (res == 0) {
        return false;
    } else {
        const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        if (res_2 != 0) {
            auto* res_3 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
            botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(res_3) + 0x34u));
            fieldAt<be<u32>>(res_3, 0x2cu) = 0x1050ba84u;
            botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(res_3) + 0x34u));
            return true;
        } else {
            return false;
        }
    }
}

bool init_PriestBossActorNormalRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x0280c420u, self, heap);
    if (res != 0) {
        fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0x0u);
        return true;
    } else {
        return false;
    }
}

bool init_PriestBossGiantEnemyRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x0280034cu, self, heap);
    if (res != 0) {
        fieldAt<be<u32>>(self, 0x188u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
        return true;
    } else {
        return false;
    }
}

bool init_RemainsWindBatteryRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
          0)) {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1014a1e8u>("Head"));
            botw::abi::call<void>(
                0x0398863cu, (reinterpret_cast<u8*>(self) + 0x30u),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                key_0.ptr());
        }
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1014a1f0u>("Neck"));
            botw::abi::call<void>(
                0x0398863cu, (reinterpret_cast<u8*>(self) + 0x50u),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                key_0.ptr());
        }
    }
    return true;
}

bool init_RodRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0xa8u)), 0x0u) =
        (reinterpret_cast<u8*>(self) + 0xc4u);
    const bool res = botw::abi::call<bool>(0x0327a894u, self);
    return res;
}

bool init_SandfallWithSound(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1014c418u>("Sandfall"));
        res = botw::abi::call<void*>(0x03be3d94u, key_0.ptr(), heap);
    }
    fieldAt<gptr<void>>(self, 0x20u) = res;
    if (res != 0) {
        fieldAt<u8>(res, 0x68u) = static_cast<u8>((fieldAt<u8>(res, 0x68u) & 0xfffffffeu));
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x68u) = static_cast<u8>(
            (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x68u) & 0xfffffffdu));
        botw::abi::call<void>(0x0287bbbcu, self);
    }
    return true;
}

bool init_SimpleKokkoRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) =
        (reinterpret_cast<u8*>(self) + 0x28u);
    return true;
}

bool init_SiteBossApproachRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0) {
        fieldAt<be<u16>>(self, 0x1a6u) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u16>>(self, 0x1a4u) = static_cast<u16>(0xffffffffu);
    } else {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10154408u>("Head"));
            botw::abi::call<void>(
                0x0398863cu, (reinterpret_cast<u8*>(self) + 0x1a8u),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                key_0.ptr());
        }
    }
    return true;
}

bool init_SiteBossLswordAttackRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0) {
        fieldAt<be<u16>>(self, 0x6eu) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u16>>(self, 0x6cu) = static_cast<u16>(0xffffffffu);
        fieldAt<u8>(self, 0x52u) = static_cast<u8>(0x0u);
        botw::abi::call<void>(0x028b67c8u, self);
    } else {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101560f8u>("Head"));
            botw::abi::call<void>(
                0x0398863cu, (reinterpret_cast<u8*>(self) + 0x70u),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                key_0.ptr());
        }
        fieldAt<u8>(self, 0x52u) = static_cast<u8>(0x0u);
        botw::abi::call<void>(0x028b67c8u, self);
    }
    return true;
}

bool init_SiteBossLswordFireBallRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0) {
        fieldAt<be<u16>>(self, 0x9eu) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u16>>(self, 0x9cu) = static_cast<u16>(0xffffffffu);
    } else {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101565f8u>("Eyeball"));
            botw::abi::call<void>(
                0x0398863cu, (reinterpret_cast<u8*>(self) + 0xa0u),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                key_0.ptr());
        }
    }
    return true;
}

bool init_SiteBossSpearAttackRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0) {
        fieldAt<be<u16>>(self, 0x84u) = static_cast<u16>(0xffffffffu);
        fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
        fieldAt<be<u16>>(self, 0x86u) = static_cast<u16>(0xffffffffu);
        fieldAt<u8>(self, 0x72u) = static_cast<u8>(0x0u);
        fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    } else {
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x101592ccu>("Head"));
            botw::abi::call<void>(
                0x0398863cu, (reinterpret_cast<u8*>(self) + 0x88u),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                key_0.ptr());
        }
        fieldAt<be<u32>>(self, 0x80u) = 0x0u;
        fieldAt<u8>(self, 0x72u) = static_cast<u8>(0x0u);
        fieldAt<be<u32>>(self, 0x7cu) = 0x0u;
    }
    return true;
}

bool init_SiteBossSwordRailApproach(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x028da54cu, self);
    if (res != 0) {
        fieldAt<be<u32>>(self, 0x8cu) = 0xffffffffu;
        fieldAt<u8>(self, 0x90u) = static_cast<u8>(0x0u);
        return true;
    } else {
        return false;
    }
}

bool init_SunazarashiRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x027fb15cu, self);
    if (res != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
              0)) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                      0x7cu)) == 0)) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                                     0x7cu)),
                                 0x4cu) =
                    (static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                              rawPtr(fieldAt<gptr<void>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                                              0x7cu)),
                                          0x4cu)) |
                     0x10000u);
            }
        }
        if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x15cu)), 0x0u) == 0)) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                (static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                 0x2000u);
        }
        return true;
    } else {
        return false;
    }
}

bool init_TreasureBoxRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u) == 0)) {
        fieldAt<u8>(self, 0x41u) = static_cast<u8>(0x0u);
    }
    return true;
}

bool init_ViewWaitEndWhenAimed(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x02935a38u);
    if (res != 0) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u) ==
            botw::global_at<u8, 0x10263a00u>()) {
            fieldAt<be<u16>>(self, 0x5eu) = static_cast<u16>(0xffffffffu);
            fieldAt<be<u16>>(self, 0x5cu) = static_cast<u16>(0xffffffffu);
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0) {
                fieldAt<be<u16>>(self, 0x5eu) = static_cast<u16>(0xffffffffu);
                fieldAt<be<u16>>(self, 0x5cu) = static_cast<u16>(0xffffffffu);
            } else {
                botw::abi::call<void>(0x0398863cu, (reinterpret_cast<u8*>(self) + 0x60u),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                                      (reinterpret_cast<u8*>(self) + 0x54u));
            }
        }
        return true;
    } else {
        return false;
    }
}

bool init_WaitForCloseOrWaterSide(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x02965424u, self);
    if (res != 0) {
        u32 res_2;
        {
            botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x1016f178u>("water_distance"));
            res_2 = botw::abi::call<u32>(0x032965b8u,
                                         static_cast<u32>(botw::global_at<be<u32>, 0x1046d688u>()),
                                         key_0.ptr());
        }
        fieldAt<be<u32>>(self, 0x34u) = res_2;
        return true;
    } else {
        return false;
    }
}

bool init_WaterFallWithSound(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* res;
    {
        botw::GuestLocal<sead::SafeString> key_0(rodataStr<0x10170184u>("WaterFall"));
        res = botw::abi::call<void*>(0x03be1e94u, key_0.ptr(), heap);
    }
    fieldAt<gptr<void>>(self, 0x20u) = res;
    if (res != 0) {
        fieldAt<u8>(res, 0x68u) = static_cast<u8>((fieldAt<u8>(res, 0x68u) & 0xfffffffeu));
        fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x68u) = static_cast<u8>(
            (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x68u) & 0xfffffffdu));
        botw::abi::call<void>(0x0296b2b0u, self);
    }
    return true;
}

bool init_WizzrobeRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res = botw::abi::call<u32>(0x025e7548u, self, heap);
    if (res != 0) {
        botw::abi::call<void>(
            0x02b82b84u, (reinterpret_cast<u8*>(self) + 0x148u),
            (reinterpret_cast<u8*>(self) + 0x134u), (reinterpret_cast<u8*>(self) + 0x13cu),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x130u)), 0x0u)));
        fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x144u)), 0x0u) =
            (reinterpret_cast<u8*>(self) + 0x148u);
        return true;
    } else {
        return false;
    }
}

bool init_CameraEditRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    return true;
}

bool init_HorseRiddenByNPCBase(ksys::act::ai::Ai* self, sead::Heap* heap) { return true; }

bool init_HorseEscapeRouteRailAI(ksys::act::ai::Ai* self, sead::Heap* heap) { return true; }

BOTW_EXPORT(0x024be03c, &init_AddCarriedBase);
BOTW_EXPORT(0x024c695c, &init_AirOctaState);
BOTW_EXPORT(0x024de9a4, &init_AnimalTimelineAI);
BOTW_EXPORT(0x024f062c, &init_AssassinBossFirstRangeKeepMove);
BOTW_EXPORT(0x024fb288, &init_AssassinMiddleAzitoRoot);
BOTW_EXPORT(0x02513fd8, &init_BirdEscape);
BOTW_EXPORT(0x02536410, &init_CarryBox);
BOTW_EXPORT(0x02561af0, &init_DgnObj_DLC_DungeonRotateTag);
BOTW_EXPORT(0x0256b8d0, &init_DoorRoot);
BOTW_EXPORT(0x0256e064, &init_DragonFireRoot);
BOTW_EXPORT(0x02586534, &init_DungeonRotateTag3D);
BOTW_EXPORT(0x02588964, &init_DungeonRotateTag4WaterApp);
BOTW_EXPORT(0x0258dcc8, &init_ElectricCable);
BOTW_EXPORT(0x02591bd4, &init_EnemyBaseFindPlayer);
BOTW_EXPORT(0x02598fd0, &init_EnemyChaseShield);
BOTW_EXPORT(0x025a69e4, &init_EnemyEscapeMove);
BOTW_EXPORT(0x025ada78, &init_EnemyFortressMgrTag);
BOTW_EXPORT(0x025b33b8, &init_EnemyFortressWatchKeepingWait);
BOTW_EXPORT(0x025b4920, &init_EnemyHide);
BOTW_EXPORT(0x025c2384, &init_EnemyNormal);
BOTW_EXPORT(0x02620044, &init_ForestGiantFindPlayer);
BOTW_EXPORT(0x0262b1b4, &init_GambleTreasureBoxRoot);
BOTW_EXPORT(0x0262c460, &init_GanonApproachOnFloorRoot);
BOTW_EXPORT(0x0264209c, &init_GanonGrudgeNormal);
BOTW_EXPORT(0x02653538, &init_GiantEscapeFromDamageWater);
BOTW_EXPORT(0x02654800, &init_GiantNavMoveTarget);
BOTW_EXPORT(0x026664fc, &init_GolemWeakPointRoot);
BOTW_EXPORT(0x0266a664, &init_GoronHeroDescendentRoot);
BOTW_EXPORT(0x026758e8, &init_GuardianBeam);
BOTW_EXPORT(0x0267736c, &init_GuardianBeamAttack);
BOTW_EXPORT(0x02693978, &init_GuardianMiniRollingAttackMove);
BOTW_EXPORT(0x026dde60, &init_KakarikoKokkoTimeline);
BOTW_EXPORT(0x026de3c4, &init_KeepBackSelect);
BOTW_EXPORT(0x027144fc, &init_LandingChemicalBall);
BOTW_EXPORT(0x0271edc4, &init_LastBossRoot);
BOTW_EXPORT(0x0275f9b8, &init_MasterSwordRoot);
BOTW_EXPORT(0x0277e8e0, &init_NavMove);
BOTW_EXPORT(0x0278fe2c, &init_NPCAttentionAI);
BOTW_EXPORT(0x02795c0c, &init_NPCClerkRoot);
BOTW_EXPORT(0x0280034c, &init_PriestBossActorEnemyRoot);
BOTW_EXPORT(0x0280b220, &init_PriestBossActorNormalRoot);
BOTW_EXPORT(0x0281ed24, &init_PriestBossGiantEnemyRoot);
BOTW_EXPORT(0x0286e330, &init_RemainsWindBatteryRoot);
BOTW_EXPORT(0x0287715c, &init_RodRoot);
BOTW_EXPORT(0x0287bcec, &init_SandfallWithSound);
BOTW_EXPORT(0x028a4170, &init_SimpleKokkoRoot);
BOTW_EXPORT(0x028a72dc, &init_SiteBossApproachRoot);
BOTW_EXPORT(0x028b67fc, &init_SiteBossLswordAttackRoot);
BOTW_EXPORT(0x028b8d74, &init_SiteBossLswordFireBallRoot);
BOTW_EXPORT(0x028cf658, &init_SiteBossSpearAttackRoot);
BOTW_EXPORT(0x028e2aa4, &init_SiteBossSwordRailApproach);
BOTW_EXPORT(0x0290851c, &init_SunazarashiRoot);
BOTW_EXPORT(0x0293df90, &init_TreasureBoxRoot);
BOTW_EXPORT(0x02960a3c, &init_ViewWaitEndWhenAimed);
BOTW_EXPORT(0x02964fcc, &init_WaitForCloseOrWaterSide);
BOTW_EXPORT(0x0296b3e4, &init_WaterFallWithSound);
BOTW_EXPORT(0x02988528, &init_WizzrobeRoot);
BOTW_EXPORT(0x02bfb650, &init_CameraEditRoot);
BOTW_EXPORT(0x032c15c0, &init_HorseRiddenByNPCBase);
BOTW_EXPORT(0x032d6818, &init_HorseEscapeRouteRailAI);

} // namespace uking::ai
