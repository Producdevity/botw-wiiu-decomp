// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_SandwormNoticeSound_02885abc(void* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x4u, 0.0f);
    fieldAt<be<f32>>(self, 0x34u) = 15.0f;
    fieldAt<be<f32>>(self, 0x3cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x38u) = 15.0f;
    return;
}

void helper_SandwormNoticeSound_02885b20(void* self) {
    botw::abi::call<void>(0x02885abcu, self);
    fieldAt<u8>(self, 0x41u) = static_cast<u8>(0x1u);
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x50u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<be<f32>>(self, 0x54u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u));
    fieldAt<be<f32>>(self, 0x58u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u));
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x68u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
    return;
}

u32 helper_SiteBossBowChildDeviceRoot_028af368(u32 self, void* param_b, u32 param_c) {
    auto* res = botw::abi::call<void*>(0x030ec10cu, self, param_c, 0x2u, 0x1u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        fieldAt<be<f32>>(res, 0x0u) = static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u));
        phi_2 = 0x1u;
    }
    return phi_2;
}

u32 helper_SiteBossSpearLifeSelector_028d7728(void* self, void* param_b) {
    const u32 res = botw::abi::call<u32>(0x028c6888u, self, param_b);
    if (res != 0) {
        return res;
    } else {
        if ((static_cast<u16>(fieldAt<be<u16>>(param_b, 0xea4u)) & 0x200u) != 0) {
            return res;
        } else {
            auto* res_2 =
                botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_2 == 0) {
                return res;
            } else {
                const u32 res_3 = virtualCall<u32>(res_2, 0x1cu, 8u, 0x1u);
                if (res_3 != 0) {
                    const u32 res_4 = virtualCall<u32>(res_2, 0x1cu, 6u);
                    if (static_cast<s32>(res_4) != 3) {
                        return res;
                    } else {
                        return 0x1u;
                    }
                } else {
                    const u32 res_5 = virtualCall<u32>(res_2, 0x1cu, 8u, 0x0u);
                    if (res_5 == 0) {
                        return res;
                    } else {
                        const u32 res_6 = virtualCall<u32>(res_2, 0x1cu, 6u);
                        if (static_cast<s32>(res_6) != 3) {
                            return res;
                        } else {
                            return 0x1u;
                        }
                    }
                }
            }
        }
    }
}

u32 helper_StalEnemyRoot_028f5b10(u32 self, void* param_b, u32 param_c) {
    auto* res = botw::abi::call<void*>(0x030ec10cu, self, param_c, 0x4u, 0x1u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        fieldAt<u8>(res, 0x0u) = static_cast<u8>(fieldAt<u8>(param_b, 0x0u));
        phi_2 = 0x1u;
    }
    return phi_2;
}

void helper_TargetAngerSelect_0291990c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2919be8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    virtualCall<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101649e4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101649dcu>("\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2919c84u, 0x0u);
    return;
}

void helper_TargetDirLRSelect_0291ebbc(void* self, u32 param_b) {
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    if (res != 0) {
        if (static_cast<s32>(res) != 1) {
            botw::abi::call<void>(0x0291eb9cu, self, param_b);
            botw::abi::call<void>(0x030ea2e0u, self);
            return;
        } else {
            botw::abi::call<void>(0x0291ebacu, self, param_b);
            return;
        }
    } else {
        botw::abi::call<void>(0x0291eb9cu, self, param_b);
        return;
    }
}

void helper_ViewMove_0295fc4c(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x296029cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016e420u;
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    virtualCall<void>(self, 0xcu, 38u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016e418u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2960338u, 0x0u);
    return;
}

void helper_ViewMove_0295fd2c(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x296029cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016e434u;
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    virtualCall<void>(self, 0xcu, 38u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016e42cu>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2960338u, 0x0u);
    return;
}

u32 helper_ViewWaitRiskAvoid_0296241c(void* self, void* param_b) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x39cu)),
                0x90u)) == 0) {
            return 0x0u;
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(
                                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                           0x39cu)),
                                0x90u)),
                            0x5fcu) == 0) {
                return 0x0u;
            } else {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(res, 0x5cu)), 0x0u)) == 0) {
                    return 0x0u;
                } else {
                    auto* res_2 = botw::abi::call<void*>(
                        0x03193370u, static_cast<u32>(fieldAt<be<u32>>(
                                         rawPtr(fieldAt<gptr<void>>(res, 0x5cu)), 0x0u)));
                    fieldAt<be<f32>>(param_b, 0x0u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_2, 0x0u));
                    fieldAt<be<f32>>(param_b, 0x4u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_2, 0x4u));
                    fieldAt<be<f32>>(param_b, 0x8u) =
                        static_cast<f32>(fieldAt<be<f32>>(res_2, 0x8u));
                    return 0x1u;
                }
            }
        }
    }
}

u32 helper_ViewWaitRiskAvoid_02962528(u32 self, void* param_b, u32 param_c) {
    auto* res = botw::abi::call<void*>(0x030ec10cu, self, param_c, 0x1u, 0x1u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        fieldAt<be<u32>>(res, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
        phi_2 = 0x1u;
    }
    return phi_2;
}

void helper_WizzrobeCombatMove_02985f28(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u, 0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29868ecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174328u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10174320u>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2986988u, 0x0u);
    return;
}

void helper_WizzrobeCombatMove_02986004(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x4u, 0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29868ecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174334u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10174340u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2986988u, 0x0u);
    return;
}

u32 helper_WolfLinkNormalRoot_0299999c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x299a4c4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x120u))) != 7) {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x120u))) != 4) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x850u));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x854u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x858u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101761e0u;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                static_cast<u32>(fieldAt<be<u32>>(self, 0x110u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101761e0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                static_cast<u32>(fieldAt<be<u32>>(self, 0x114u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
                static_cast<u32>(fieldAt<be<u32>>(self, 0x118u));
        }
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(self, 0xf0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(self, 0xecu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101761e0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(self, 0xf4u));
    }
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    u32 phi = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x120u))) != 10) {
        phi = 0x101761ecu;
    } else {
        phi = 0x101761d0u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x299a560u, 0x0u);
    return 0x1u;
}

void helper_ZokuchoSunazarashi_029a5004(void* self, u32 param_b) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res != 0) {
        botw::abi::call<void>(0x034676b4u, res, param_b);
    }
    fieldAt<be<f32>>(self, 0x68u) = 15.0f;
    fieldAt<be<f32>>(self, 0x6cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x64u) = 15.0f;
    return;
}

u32 helper_PlayerZoraRide_02d34af8(void* self) {
    const u32 res = virtualCall<u32>(self, 0xe8u, 192u);
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02d340e0u, self);
        phi_3 = res_2;
    }
    return phi_3;
}

u32 helper_PlayerZoraRide_02d34b54(void* self) {
    const u32 res = virtualCall<u32>(self, 0xe8u, 192u);
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02d340e0u, self);
        phi_3 = res_2;
    }
    return phi_3;
}

u32 helper_PlayerZoraRide_02d359c0(void* self) {
    const u32 res = botw::abi::call<u32>(0x03076dccu);
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(
            0x02de4280u, static_cast<u32>(fieldAt<be<u32>>(self, 0x1298u)), 0x1cu);
        phi_3 = res_2;
    }
    return phi_3;
}

void helper_EventTagRootAI_03271cbc(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b8u)) ==
          0)) {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u);
        botw::abi::call<void>(0x037985e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              local_buf.ptr());
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 84u, local_buf.ptr(),
                          0x1u, 0x1u);
        botw::abi::call<void>(0x037b4ddcu);
    }
    return;
}

void helper_SoundTriggerTag_03276ff0(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 33u);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(res, 0x0u)), 0x0u) ==
          botw::global_at<u8, 0x10263a00u>())) {
        virtualCall<void>(self, 0xcu, 25u);
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, res);
        if (res_2 == 0) {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 34u, res);
            if (res_3 != 0) {
                virtualCall<void>(res, 0x4u, 2u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x32772acu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
                virtualCall<void>(self, 0xcu, 35u, local_buf.ptr(),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                virtualCall<void>(local_buf.ptr(), 0x4u, 2u);
                botw::abi::call<void>(0x037b8284u, self,
                                      static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x3277348u, 0x0u);
                const u32 res_5 = virtualCall<u32>(self, 0xcu, 25u);
                if (res_5 == 0) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1029d81cu;
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                                          0x34u, 0x32772acu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
                    virtualCall<void>(self, 0xcu, 35u,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    virtualCall<void>(local_buf.ptr(), 0xcu, 2u);
                    botw::abi::call<void>(0x037b8284u, self,
                                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                                          0x34u, 0x3277348u, 0x0u);
                } else {
                    auto* res_6 = virtualCall<void*>(self, 0xcu, 25u);
                    const u32 res_7 = virtualCall<u32>(res_6, 0xcu, 3u);
                    if (res_7 != 0) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1029d81cu;
                        botw::abi::call<void>(0x0420cbd8u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                              0x20u, 0x34u, 0x32772acu);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
                        virtualCall<void>(self, 0xcu, 35u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        virtualCall<void>(local_buf.ptr(), 0xcu, 2u);
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)),
                            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                        botw::abi::call<void>(0x0420cd64u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                              0x20u, 0x34u, 0x3277348u, 0x0u);
                    }
                }
            }
        }
    }
    return;
}

u32 helper_DefWanderAI_032c2c94(void* self) {
    const u32 res = botw::abi::call<u32>(0x037e71a0u, (reinterpret_cast<u8*>(self) + 0x18u));
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x1u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x037e72a8u, (reinterpret_cast<u8*>(self) + 0x18u));
        phi_3 = res_2;
    }
    return phi_3;
}

u32 helper_NPCTerrorAI_0332ab2c(u32 self, void* param_b, u32 param_c) {
    auto* res = botw::abi::call<void*>(0x030ec10cu, self, param_c, 0x1u, 0x1u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x0u;
    } else {
        fieldAt<be<u32>>(res, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
        phi_2 = 0x1u;
    }
    return phi_2;
}

BOTW_EXPORT(0x02885abc, &helper_SandwormNoticeSound_02885abc);
BOTW_EXPORT(0x02885b20, &helper_SandwormNoticeSound_02885b20);
BOTW_EXPORT(0x028af368, &helper_SiteBossBowChildDeviceRoot_028af368);
BOTW_EXPORT(0x028d7728, &helper_SiteBossSpearLifeSelector_028d7728);
BOTW_EXPORT(0x028f5b10, &helper_StalEnemyRoot_028f5b10);
BOTW_EXPORT(0x0291990c, &helper_TargetAngerSelect_0291990c);
BOTW_EXPORT(0x0291ebbc, &helper_TargetDirLRSelect_0291ebbc);
BOTW_EXPORT(0x0295fc4c, &helper_ViewMove_0295fc4c);
BOTW_EXPORT(0x0295fd2c, &helper_ViewMove_0295fd2c);
BOTW_EXPORT(0x0296241c, &helper_ViewWaitRiskAvoid_0296241c);
BOTW_EXPORT(0x02962528, &helper_ViewWaitRiskAvoid_02962528);
BOTW_EXPORT(0x02985f28, &helper_WizzrobeCombatMove_02985f28);
BOTW_EXPORT(0x02986004, &helper_WizzrobeCombatMove_02986004);
BOTW_EXPORT(0x0299999c, &helper_WolfLinkNormalRoot_0299999c);
BOTW_EXPORT(0x029a5004, &helper_ZokuchoSunazarashi_029a5004);
BOTW_EXPORT(0x02d34af8, &helper_PlayerZoraRide_02d34af8);
BOTW_EXPORT(0x02d34b54, &helper_PlayerZoraRide_02d34b54);
BOTW_EXPORT(0x02d359c0, &helper_PlayerZoraRide_02d359c0);
BOTW_EXPORT(0x03271cbc, &helper_EventTagRootAI_03271cbc);
BOTW_EXPORT(0x03276ff0, &helper_SoundTriggerTag_03276ff0);
BOTW_EXPORT(0x032c2c94, &helper_DefWanderAI_032c2c94);
BOTW_EXPORT(0x0332ab2c, &helper_NPCTerrorAI_0332ab2c);

} // namespace uking::ai
