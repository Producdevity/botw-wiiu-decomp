// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_EnemySyncAttack_025f6f44(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)) {
                const u32 mat_anims = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
                const u32 res =
                    botw::abi::call<u32>(0x03985f28u,
                                         static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                                         (reinterpret_cast<u8*>(self) + 0x28u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res;
                const u32 res_2 =
                    botw::abi::call<u32>(0x03985f28u,
                                         static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                                         param_b);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = res_2;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = res_2;
                if (!(static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0x0u))) ==
                      -1)) {
                    if (!(static_cast<s32>(
                              static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0x2u))) == -1)) {
                        if (!(static_cast<s32>(static_cast<s16>(
                                  fieldAt<be<s16>>(local_buf.ptr(), 0x4u))) == -1)) {
                            if (!(static_cast<s32>(static_cast<s16>(
                                      fieldAt<be<s16>>(local_buf.ptr(), 0x6u))) == -1)) {
                                botw::abi::call<void>(
                                    0x037114d0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
                                u32 phi_3 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) >=
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u))) {
                                    phi_3 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_3 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         (static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) *
                                          0x34u));
                                }
                                botw::abi::call<void>(0x03718858u, phi_3, local_buf.ptr(), 0x0u,
                                                      0x1u);
                                u32 phi_4 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) >=
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u))) {
                                    phi_4 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_4 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         (static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) *
                                          0x34u));
                                }
                                botw::abi::call<void>(
                                    0x03718858u, phi_4,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0x3u, 0x1u);
                                u32 phi_5 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) >=
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u))) {
                                    phi_5 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_5 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         (static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) *
                                          0x34u));
                                }
                                botw::abi::call<void>(0x03717e4cu, phi_5, 0x0u);
                                botw::abi::call<void>(
                                    0x037114d0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)));
                                u32 phi_6 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) >=
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u))) {
                                    phi_6 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_6 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         (static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) *
                                          0x34u));
                                }
                                botw::abi::call<void>(0x03718858u, phi_6, local_buf.ptr(), 0x3u,
                                                      0x1u);
                                u32 phi_7 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) >=
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u))) {
                                    phi_7 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_7 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         (static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) *
                                          0x34u));
                                }
                                botw::abi::call<void>(
                                    0x03718858u, phi_7,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0x0u, 0x1u);
                                u32 phi_8 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) >=
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u))) {
                                    phi_8 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_8 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         (static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) *
                                          0x34u));
                                }
                                botw::abi::call<void>(0x03717e4cu, phi_8, 0x0u);
                                const u32 res_9 = botw::abi::call<u32>(0x025f67ecu, self);
                                if (res_9 != 0) {
                                    botw::abi::call<void>(
                                        0x0370dcf8u, mat_anims,
                                        (reinterpret_cast<u8*>(self) + 0x40u),
                                        static_cast<u32>(fieldAt<be<u32>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)),
                                        0u, 1u, -1.0f, -1.0f);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void helper_EnemyTargetAction_025f7c28(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f86e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2f18u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f2f08u>("\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f8784u, 0x0u);
    return;
}

void helper_EquipHaveSelector_02604a70(void* self, u32 param_b) {
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    u32 phi_2 = 0u;
    if (res == 0) {
        phi_2 = 0x100f4e88u;
    } else {
        phi_2 = 0x100f4e90u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_2, param_b);
    return;
}

u32 helper_FishRoot_02612bfc(u32 self, void* param_b, u32 param_c) {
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

void helper_FlyingEnemyDistanceKeepMove_02616878(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26184acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f77d0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f77c8u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2618548u, 0x0u);
    return;
}

void helper_FlyingEnemyDistanceKeepMove_02616aa8(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26184acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f77f0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f77e8u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2618548u, 0x0u);
    return;
}

u32 helper_FlyingEnemyDistanceKeepMove_0261785c(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x26184acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100f7830u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f7828u>("\344\270\212\346\230\207"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x2618548u, 0x0u);
    return 0x1u;
}

u32 helper_FlyingEnemyDistanceKeepMove_026179d0(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x26184acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100f7844u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f783cu>("\344\270\213\351\231\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x2618548u, 0x0u);
    return 0x1u;
}

void helper_FlyMoveToTarget_0261b2e8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x261c924u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f820cu;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100f81fcu>("\347\265\214\347\224\261\347\202\271\347\247\273\345\213\225"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x261c9c0u, 0x0u);
    } else {
        u32 phi = 0u;
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu))) <
            static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)))) {
            phi = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
        } else {
            phi = (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) -
                   static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)));
        }
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f820cu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) + (phi * 0xcu)),
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100f81fcu>("\347\265\214\347\224\261\347\202\271\347\247\273\345\213\225"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x261c9c0u, 0x0u);
    }
    return;
}

void helper_ForestGiantNormal_02620e58(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
            0xacu))) == 5) {
        botw::abi::call<void>(0x025c76e4u, self);
        return;
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26214ccu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        virtualCall<void>(self, 0xcu, 47u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f9114u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100f9120u>("\345\210\235\346\234\237\345\276\205\346\251\237"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x2621568u, 0x0u);
        return;
    }
}

u32 helper_ForestGiantReaction_02622188(u32 self, void* param_b) {
    if ((static_cast<u32>(fieldAt<be<u32>>(param_b, 0x70u)) & 0x1u) == 0) {
        return 0x0u;
    } else {
        const u32 res = virtualCall<u32>(param_b, 0x1cu, 7u);
        if (static_cast<s32>(res) == 22) {
            return 0x1u;
        } else {
            if (static_cast<s32>(res) != 21) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

u32 helper_GanonApproachOnWallRoot_026303e0(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    botw::abi::call<void>(0x0262f9b8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    botw::abi::call<void>(0x0262fbf4u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0262fc04u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    const u32 res =
        botw::abi::call<u32>(0x02630328u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    u32 phi_2 = 0u;
    if (res != 0) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                              0x34u, 0x2630fb4u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
        phi_2 = 0x1u;
    } else {
        fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) =
            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                              0x34u, 0x2630fb4u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
        phi_2 = 0x0u;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fb8c8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fb8b8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fb8d4u;
    const u32 res_3 = botw::abi::call<u32>(0x030e9a80u, self, 0x0u);
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (res_3 ^ 0x1u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fb8c0u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x2631050u, 0x0u);
    return phi_2;
}

u32 helper_GanonBeamOnFloor_0263608c(void* self) {
    const u32 res = botw::abi::call<u32>(0x027250c8u, self);
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02475ae0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0.5f);
        u32 phi_3 = 0u;
        if (res_2 != 0) {
            phi_3 = 0x0u;
        } else {
            phi_3 = ((((0u - static_cast<u32>(fieldAt<be<u32>>(self, 0x54u))) &
                       (~static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)))) >>
                      0x1fu) &
                     0x1u);
        }
        return phi_3;
    } else {
        return 0x1u;
    }
}

void helper_GanonBeastRoot_0263812c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2639408u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fcbc4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    const u32 res_2 = botw::abi::call<u32>(0x02638124u, self);
    u32 phi_3 = 0u;
    if (res_2 == 0) {
        phi_3 = 0x100fcbbcu;
    } else {
        phi_3 = 0x100fcbb4u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_3,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26394a4u, 0x0u);
    return;
}

u32 helper_GiantEscapeFromDamageWater_02653c34(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(res) + 0x198u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x15cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x160u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x164u));
        botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(res) + 0x198u));
        if (!(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)) ==
              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) {
            return 0x0u;
        } else {
            if (!(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)) ==
                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))) {
                return 0x0u;
            } else {
                if (!(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)) ==
                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))) {
                    return 0x0u;
                } else {
                    fieldAt<be<f32>>(param_b, 0x4u) =
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                    fieldAt<be<f32>>(param_b, 0x0u) =
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                    fieldAt<be<f32>>(param_b, 0x8u) =
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                    return 0x1u;
                }
            }
        }
    }
}

u32 helper_GiantSleepReaction_02658260(void* self) {
    u32 phi = 0u;
    if ((static_cast<u32>(fieldAt<be<u32>>(self, 0x64u)) + 0xfffffffeu) <= 0x2u) {
        phi = 0x1u;
    } else {
        phi = 0x0u;
    }
    return (phi & 0xffu);
}

u32 helper_GoronHeroSoulGiftRoot_0266fa44(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x026a8648u, self, param_b);
    if (res == 0) {
        return 0x0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
        f32 fphi_2 = 0.0f;
        if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x64u)) > 5.0f)) {
            fphi_2 = static_cast<f32>(fieldAt<be<f32>>(self, 0x64u));
        } else {
            fphi_2 = 5.0f;
        }
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = (-fphi_2);
        botw::abi::call<void>(0x03c6fdb4u, param_b, local_buf.ptr(), local_buf.ptr());
        fieldAt<be<f32>>(param_b, 0x1cu) =
            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(param_b, 0xcu) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(param_b, 0x2cu) =
            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        return 0x1u;
    }
}

void helper_GuardianBeamAttack_026774f4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    auto* res = botw::abi::call<void*>(0x0267ad10u, self);
    if (res != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(res, 0xf38u)) == 0)) {
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x20u, 0x34u, 0x26787f0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10106a24u;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  (static_cast<u32>(fieldAt<be<u32>>(res, 0xf38u)) + 0x18u),
                                  local_buf.ptr(), 0xffffffffu);
            u32 phi_2 = 0u;
            if (param_b == 0) {
                phi_2 = 0x10106a1cu;
            } else {
                phi_2 = 0x10106a30u;
            }
            botw::abi::call<void>(0x037b8284u, self, phi_2,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x20u, 0x34u, 0x267888cu, 0x0u);
        }
    }
    return;
}

u32 helper_GuardianMini2ndBattle_0267c994(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0269d440u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        u32 phi_3 = 0u;
        if (fieldAt<u8>(self, 0x114u) != 0) {
            phi_3 = 0x1u;
        } else {
            const u32 res_2 = botw::abi::call<u32>(0x02681a9cu, self);
            phi_3 = res_2;
        }
        return phi_3;
    } else {
        return 0x0u;
    }
}

void helper_GuardianMiniBeamToExplosives_0268722c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    virtualCall<void>(self, 0xcu, 45u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2687b40u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10109380u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010938cu>("\345\276\214\343\201\232\343\201\225\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2687bdcu, 0x0u);
    return;
}

u32 helper_GuardianMiniFinalBattle_0268b5d4(void* self, u32 param_b) {
    const u32 res =
        botw::abi::call<u32>(0x0269d440u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02595704u, self, param_b);
        phi_3 = res_2;
    }
    return phi_3;
}

u32 helper_GuardianMiniFinalBattle_0268b638(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0269d440u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 phi_3 = 0u;
    if (res != 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x026f9d98u, self);
        phi_3 = res_2;
    }
    return phi_3;
}

void helper_GuardianMiniRecognizeTarget_02693c04(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
    if (!(static_cast<s32>(static_cast<u32>(
              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xe8u)), 0x0u))) != 1)) {
        auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
        if (res != 0) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x208u)) != 0)) {
                virtualCall<void>(res, 0x1cu, 10u, 0x4u, (reinterpret_cast<u8*>(self) + 0x200u));
            }
        }
    }
    botw::abi::call<void>(0x02693b34u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2699820u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010b4c0u;
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010b4ccu>("\345\233\236\350\273\242\344\272\210\345\205\206"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26998bcu, 0x0u);
    return;
}

void helper_GuardianMiniRecognizeTarget_02693e50(void* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)) {
                const u32 mat_anims = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
                virtualCallThis<void>(self, 0xa8u, 2u, (reinterpret_cast<u8*>(self) + 0xa4u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
                    static_cast<u32>(fieldAt<be<u32>>(self, 0xa4u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
                const u32 res =
                    botw::abi::call<u32>(0x03985f28u,
                                         static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res;
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = res;
                virtualCallThis<void>(self, 0xb0u, 2u, (reinterpret_cast<u8*>(self) + 0xacu));
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                    static_cast<u32>(fieldAt<be<u32>>(self, 0xacu));
                const u32 res_2 =
                    botw::abi::call<u32>(0x03985f28u,
                                         static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = res_2;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = res_2;
                if (!(static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0x0u))) ==
                      -1)) {
                    if (!(static_cast<s32>(
                              static_cast<s16>(fieldAt<be<s16>>(local_buf.ptr(), 0x2u))) == -1)) {
                        if (!(static_cast<s32>(static_cast<s16>(
                                  fieldAt<be<s16>>(local_buf.ptr(), 0x4u))) == -1)) {
                            if (!(static_cast<s32>(static_cast<s16>(
                                      fieldAt<be<s16>>(local_buf.ptr(), 0x6u))) == -1)) {
                                botw::abi::call<void>(
                                    0x037114d0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                    0x0u);
                                botw::abi::call<void>(
                                    0x03718858u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u)),
                                    local_buf.ptr(), 0x0u, 0x1u);
                                botw::abi::call<void>(
                                    0x03718858u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u)),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0x3u, 0x1u);
                                botw::abi::call<void>(
                                    0x03717e4cu,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u)),
                                    0x0u);
                                botw::abi::call<void>(
                                    0x037114d0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                    0x1u);
                                u32 phi_3 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u)) <= 0x1u) {
                                    phi_3 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_3 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         0x34u);
                                }
                                botw::abi::call<void>(0x03718858u, phi_3, local_buf.ptr(), 0x3u,
                                                      0x1u);
                                u32 phi_4 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u)) <= 0x1u) {
                                    phi_4 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_4 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         0x34u);
                                }
                                botw::abi::call<void>(
                                    0x03718858u, phi_4,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0x0u, 0x1u);
                                u32 phi_5 = 0u;
                                if (static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x94u)) <= 0x1u) {
                                    phi_5 = static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                        0x98u));
                                } else {
                                    phi_5 =
                                        (static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(
                                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                             0x98u)) +
                                         0x34u);
                                }
                                botw::abi::call<void>(0x03717e4cu, phi_5, 0x0u);
                                virtualCallThis<void>(self, 0xb8u, 2u,
                                                      (reinterpret_cast<u8*>(self) + 0xb4u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                                    static_cast<u32>(fieldAt<be<u32>>(self, 0xb4u));
                                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                                botw::abi::call<void>(
                                    0x0370dcf8u, mat_anims,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1u, 0u, 1u,
                                    -1.0f, -1.0f);
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

void helper_GuardianMiniRecognizeTarget_02694068(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
    if (!(static_cast<s32>(static_cast<u32>(
              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0xe8u)), 0x0u))) != 1)) {
        auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
        if (res != 0) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x208u)) != 0)) {
                virtualCall<void>(res, 0x1cu, 10u, 0x4u, (reinterpret_cast<u8*>(self) + 0x200u));
            }
        }
    }
    botw::abi::call<void>(0x02693e50u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2699820u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010b4e0u;
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010b4ecu>(
            "\343\203\220\343\203\203\343\202\257\343\202\271\343\203\206\343\203\203\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26998bcu, 0x0u);
    return;
}

void helper_GuardianMiniRecognizeTarget_02697b10(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (res != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x1f0u)) == 0)) {
            virtualCall<void>(res, 0x1cu, 11u, (reinterpret_cast<u8*>(self) + 0x1e8u));
        }
    }
    auto* res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (res_2 != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x208u)) == 0)) {
            virtualCall<void>(res_2, 0x1cu, 11u, (reinterpret_cast<u8*>(self) + 0x200u));
        }
    }
    return;
}

void helper_GuardianMiniRecognizeTarget_026983e8(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (res != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x208u)) == 0)) {
            virtualCall<void>(res, 0x1cu, 11u, (reinterpret_cast<u8*>(self) + 0x200u));
        }
    }
    fieldAt<u8>(self, 0x1ccu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x02694664u, self);
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010b8fcu>(
            "\345\233\236\350\273\242\345\276\214\351\200\200\347\265\202\344\272\206"),
        0x0u);
    return;
}

u32 helper_GuardianMiniRoot_0269c3e4(void* self) {
    auto* res = botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        return 0x0u;
    } else {
        if ((static_cast<u16>(fieldAt<be<u16>>(res, 0x18eu)) & 0x2u) == 0) {
            return 0x0u;
        } else {
            const u32 res_2 = virtualCall<u32>(res, 0x1cu, 7u);
            if (static_cast<s32>(res_2) == 12) {
                return 0x0u;
            } else {
                const u32 res_3 = virtualCall<u32>(res, 0x1cu, 6u);
                u32 phi_4 = 0u;
                if (res_3 <= 0x2u) {
                    phi_4 = 0x1u;
                } else {
                    phi_4 = 0x0u;
                }
                return (phi_4 & 0xffu);
            }
        }
    }
}

void helper_HeightSelectTwoAction_026a7f98(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    const u32 res = virtualCall<u32>(self, 0xcu, 34u, local_buf.ptr());
    if (res != 0) {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 84u, local_buf.ptr(),
                          0x0u, 0x1u);
    }
    return;
}

void helper_HorseRideEnemyNormal_026c5cfc(void* self, void* param_b, u32 param_c) {
    const u32 res = virtualCall<u32>(self, 0xcu, 51u, param_c);
    if (static_cast<s32>(res) != 6) {
        botw::abi::call<void>(0x025c8b80u, self, param_b, param_c);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    }
}

void helper_HorseRideEnemyNormal_026c5d8c(void* self, void* param_b, u32 param_c) {
    const u32 res = virtualCall<u32>(self, 0xcu, 51u, param_c);
    if (static_cast<s32>(res) != 6) {
        botw::abi::call<void>(0x025c923cu, self, param_b, param_c);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
        return;
    }
}

u32 helper_InvincibleNearTarget_026d5e78(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 phi_4 = 0u;
    if (res == 0) {
        phi_4 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x03396390u, res);
        phi_4 = res_2;
    }
    return phi_4;
}

void helper_InvincibleNearTargetBase_026d66d4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    virtualCall<void>(self, 0xcu, 36u, 0x1u);
    fieldAt<u8>(self, 0x49u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d74dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101145dcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101145ccu>("\343\202\254\343\203\274\343\203\211\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d7578u, 0x0u);
    return;
}

void helper_InvincibleNearTargetBase_026d6798(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res = virtualCall<u32>(self, 0xcu, 37u);
    if (res != 0) {
        virtualCall<void>(self, 0xcu, 36u, 0x1u);
        fieldAt<u8>(self, 0x49u) = static_cast<u8>(0x0u);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d74dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101145f8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101145e8u>("\343\202\254\343\203\274\343\203\211\351\226\213\345\247\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d7578u, 0x0u);
    return;
}

void helper_InvincibleNearTargetBase_026d69b8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    virtualCall<void>(self, 0xcu, 36u, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d74dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10114628u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10114618u>("\343\202\254\343\203\274\343\203\211\347\265\202\344\272\206"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d7578u, 0x0u);
    return;
}

void helper_InvincibleNearTargetBase_026d6a74(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res = virtualCall<u32>(self, 0xcu, 37u);
    if (res != 0) {
        virtualCall<void>(self, 0xcu, 36u, 0x1u);
        fieldAt<u8>(self, 0x49u) = static_cast<u8>(0x0u);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d74dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10114634u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10114640u>(
            "\351\253\230\351\200\237\343\202\254\343\203\274\343\203\211\351\226\213\345\247\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d7578u, 0x0u);
    return;
}

void helper_ItemOnTree_026dc6b4(void* self) {
    auto* res = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 127u);
    u32 phi_3 = 0u;
    if (res == 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = virtualCall<u32>(res, 0x0u, 2u);
        phi_3 = res_2;
    }
    const u32 res_5 =
        botw::abi::call<u32>(0x02c19808u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_5 != 0) {
        fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x1u);
    } else {
        if (phi_3 != 0) {
            fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x1u);
        } else {
            const u32 res_6 =
                botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_6 != 0) {
                fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x1u);
            }
        }
    }
    return;
}

void helper_KeeseNormal_026e1ec4(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    virtualCall<void>(self, 0xcu, 40u);
    fieldAt<be<f32>>(self, 0x24cu) = 0.0f;
    if (fieldAt<u8>(self, 0x2f8u) == 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26e2588u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        virtualCall<void>(self, 0xcu, 47u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10116414u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101163f0u>("\345\276\205\346\251\237"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26e2624u, 0x0u);
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26e2588u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        virtualCall<void>(self, 0xcu, 47u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10116408u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x101163f8u>("\345\244\251\344\272\225\350\277\221\343\201\245\343\201\215"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26e2624u, 0x0u);
    }
    return;
}

void helper_KeeseNormal_026e2044(void* self) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    virtualCall<void>(self, 0xcu, 40u);
    fieldAt<be<f32>>(self, 0x24cu) = 0.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x26e2588u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
    if (fieldAt<u8>(self, 0x2f8u) == 0) {
        virtualCall<void>(self, 0xcu, 47u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10116428u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10116420u>("\350\253\246\343\202\201"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                              0x34u, 0x26e2624u, 0x0u);
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10116428u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                              (reinterpret_cast<u8*>(self) + 0x2ecu), local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10116420u>("\350\253\246\343\202\201"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                              0x34u, 0x26e2624u, 0x0u);
    }
    return;
}

void helper_KeeseNormal_026e23d0(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011643cu;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res == 0) {
        botw::abi::call<void>(0x025c923cu, self, param_b, param_c);
        return;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 51u, param_c);
        if (res_2 == 0) {
            fieldAt<be<u32>>(param_b, 0x0u) = res_2;
            fieldAt<be<u32>>(param_b, 0x4u) = 0x2u;
            fieldAt<be<u16>>(param_b, 0x8u) =
                static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(param_b, 0x8u)) | 0x6u));
            return;
        } else {
            if (static_cast<s32>(res_2) == 1) {
                fieldAt<be<u32>>(param_b, 0x0u) = res_2;
                fieldAt<be<u32>>(param_b, 0x4u) = 0x2u;
                fieldAt<be<u16>>(param_b, 0x8u) =
                    static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(param_b, 0x8u)) | 0x6u));
                return;
            } else {
                if (static_cast<s32>(res_2) == 4) {
                    fieldAt<be<u32>>(param_b, 0x0u) = res_2;
                    fieldAt<be<u32>>(param_b, 0x4u) = 0x2u;
                    fieldAt<be<u16>>(param_b, 0x8u) = static_cast<u16>(
                        (static_cast<u16>(fieldAt<be<u16>>(param_b, 0x8u)) | 0x6u));
                    return;
                } else {
                    fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                    return;
                }
            }
        }
    }
}

u32 helper_KeeseSwarmNormal_026e3ac0(void* self, u32 param_b, u32 param_c, u32 param_d) {
    if (param_d != 0) {
        const u32 res = botw::abi::call<u32>(0x0378db34u, param_c);
        if (res == 0) {
            return 0x0u;
        } else {
            const u32 res_2 = virtualCall<u32>(self, 0xcu, 45u, param_b, param_c);
            if (res_2 != 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0294f588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_3 != 0) {
            return 0x1u;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x0378db34u, param_c);
            if (res_4 == 0) {
                return 0x0u;
            } else {
                const u32 res_5 = virtualCall<u32>(self, 0xcu, 45u, param_b, param_c);
                if (res_5 != 0) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}

u32 helper_Arrow_026fcde0(void* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)) == 0) {
        return 0x0u;
    } else {
        auto* res = botw::abi::call<void*>(
            0x032a1a80u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)),
            0x0u);
        if (res == 0) {
            return 0x0u;
        } else {
            const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(res, 0xcu)), 0x0u, 15u,
                                               static_cast<u32>(fieldAt<be<u32>>(res, 0x1fcu)));
            if (res_2 == 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

void helper_Arrow_026fd458(void* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)) ==
          0)) {
        auto* res = botw::abi::call<void*>(
            0x032a0f48u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x448u)),
            0x0u);
        if (res != 0) {
            const u32 res_2 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(res, 0xcu)), 0x0u, 15u,
                                               static_cast<u32>(fieldAt<be<u32>>(res, 0x1fcu)));
            if (res_2 != 0) {
                const u32 res_3 = botw::abi::call<u32>(
                    0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                if (res_3 != 0) {
                    botw::abi::call<void>(0x031979fcu, res_3, 0x0u, 0x2u, 0x0u, 0x1u, 0x0u);
                }
            }
        }
    }
    return;
}

void helper_Arrow_026fdf80(void* self, u32 param_b) {
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res != 0) {
        botw::abi::call<void>(0x031982f0u, res, param_b);
    }
    return;
}

u32 helper_LargeCannonAttackRoot_02715724(u32 self, void* param_b, u32 param_c) {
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

void helper_LastBossNormalWarpRoot_0271d5d8(void* self) {
    botw::GuestLocal<LocalStorage<0x680u>> local_buf;
    botw::abi::call<void>(0x0271d590u, self);
    botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x271e6a0u);
    virtualCall<void>(self, 0xcu, 37u, local_buf.ptr());
    fieldAt<be<u32>>(self, 0x38u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) + 0x1u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011d1e4u>("\346\210\246\351\227\230"),
                          local_buf.ptr());
    botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x271e73cu, 0x0u);
    return;
}

void helper_LastBossNormalWarpRoot_0271df80(void* self) {
    botw::abi::call<void>(0x0271d590u, self);
    virtualCall<void>(self, 0xcu, 33u, 0x0u);
    return;
}

void helper_LastBossShootNormalArrowRoot_02724d48(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2725918u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    virtualCall<void>(self, 0xcu, 36u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011dec8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011dec0u>("\346\272\226\345\202\231"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27259b4u, 0x0u);
    return;
}

u32 helper_LastBossWeaponAttackRoot_02728578(u32 self, void* param_b, u32 param_c) {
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

void helper_LinkageEnemyNormal_027302c0(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011fa80u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res == 0) {
        botw::abi::call<void>(0x025c923cu, self, param_b, param_c);
        return;
    } else {
        const u32 res_2 = virtualCall<u32>(self, 0xcu, 51u, param_c);
        if (res_2 == 0) {
            fieldAt<be<u32>>(param_b, 0x0u) = res_2;
            fieldAt<be<u32>>(param_b, 0x4u) = 0x2u;
            fieldAt<be<u16>>(param_b, 0x8u) =
                static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(param_b, 0x8u)) | 0x6u));
            return;
        } else {
            if (static_cast<s32>(res_2) == 1) {
                fieldAt<be<u32>>(param_b, 0x0u) = res_2;
                fieldAt<be<u32>>(param_b, 0x4u) = 0x2u;
                fieldAt<be<u16>>(param_b, 0x8u) =
                    static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(param_b, 0x8u)) | 0x6u));
                return;
            } else {
                if (static_cast<s32>(res_2) == 4) {
                    fieldAt<be<u32>>(param_b, 0x0u) = res_2;
                    fieldAt<be<u32>>(param_b, 0x4u) = 0x2u;
                    fieldAt<be<u16>>(param_b, 0x8u) = static_cast<u16>(
                        (static_cast<u16>(fieldAt<be<u16>>(param_b, 0x8u)) | 0x6u));
                    return;
                } else {
                    fieldAt<be<u32>>(param_b, 0x0u) = 0xffffffffu;
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x025f6f44, &helper_EnemySyncAttack_025f6f44);
BOTW_EXPORT(0x025f7c28, &helper_EnemyTargetAction_025f7c28);
BOTW_EXPORT(0x02604a70, &helper_EquipHaveSelector_02604a70);
BOTW_EXPORT(0x02612bfc, &helper_FishRoot_02612bfc);
BOTW_EXPORT(0x02616878, &helper_FlyingEnemyDistanceKeepMove_02616878);
BOTW_EXPORT(0x02616aa8, &helper_FlyingEnemyDistanceKeepMove_02616aa8);
BOTW_EXPORT(0x0261785c, &helper_FlyingEnemyDistanceKeepMove_0261785c);
BOTW_EXPORT(0x026179d0, &helper_FlyingEnemyDistanceKeepMove_026179d0);
BOTW_EXPORT(0x0261b2e8, &helper_FlyMoveToTarget_0261b2e8);
BOTW_EXPORT(0x02620e58, &helper_ForestGiantNormal_02620e58);
BOTW_EXPORT(0x02622188, &helper_ForestGiantReaction_02622188);
BOTW_EXPORT(0x026303e0, &helper_GanonApproachOnWallRoot_026303e0);
BOTW_EXPORT(0x0263608c, &helper_GanonBeamOnFloor_0263608c);
BOTW_EXPORT(0x0263812c, &helper_GanonBeastRoot_0263812c);
BOTW_EXPORT(0x02653c34, &helper_GiantEscapeFromDamageWater_02653c34);
BOTW_EXPORT(0x02658260, &helper_GiantSleepReaction_02658260);
BOTW_EXPORT(0x0266fa44, &helper_GoronHeroSoulGiftRoot_0266fa44);
BOTW_EXPORT(0x026774f4, &helper_GuardianBeamAttack_026774f4);
BOTW_EXPORT(0x0267c994, &helper_GuardianMini2ndBattle_0267c994);
BOTW_EXPORT(0x0268722c, &helper_GuardianMiniBeamToExplosives_0268722c);
BOTW_EXPORT(0x0268b5d4, &helper_GuardianMiniFinalBattle_0268b5d4);
BOTW_EXPORT(0x0268b638, &helper_GuardianMiniFinalBattle_0268b638);
BOTW_EXPORT(0x02693c04, &helper_GuardianMiniRecognizeTarget_02693c04);
BOTW_EXPORT(0x02693e50, &helper_GuardianMiniRecognizeTarget_02693e50);
BOTW_EXPORT(0x02694068, &helper_GuardianMiniRecognizeTarget_02694068);
BOTW_EXPORT(0x02697b10, &helper_GuardianMiniRecognizeTarget_02697b10);
BOTW_EXPORT(0x026983e8, &helper_GuardianMiniRecognizeTarget_026983e8);
BOTW_EXPORT(0x0269c3e4, &helper_GuardianMiniRoot_0269c3e4);
BOTW_EXPORT(0x026a7f98, &helper_HeightSelectTwoAction_026a7f98);
BOTW_EXPORT(0x026c5cfc, &helper_HorseRideEnemyNormal_026c5cfc);
BOTW_EXPORT(0x026c5d8c, &helper_HorseRideEnemyNormal_026c5d8c);
BOTW_EXPORT(0x026d5e78, &helper_InvincibleNearTarget_026d5e78);
BOTW_EXPORT(0x026d66d4, &helper_InvincibleNearTargetBase_026d66d4);
BOTW_EXPORT(0x026d6798, &helper_InvincibleNearTargetBase_026d6798);
BOTW_EXPORT(0x026d69b8, &helper_InvincibleNearTargetBase_026d69b8);
BOTW_EXPORT(0x026d6a74, &helper_InvincibleNearTargetBase_026d6a74);
BOTW_EXPORT(0x026dc6b4, &helper_ItemOnTree_026dc6b4);
BOTW_EXPORT(0x026e1ec4, &helper_KeeseNormal_026e1ec4);
BOTW_EXPORT(0x026e2044, &helper_KeeseNormal_026e2044);
BOTW_EXPORT(0x026e23d0, &helper_KeeseNormal_026e23d0);
BOTW_EXPORT(0x026e3ac0, &helper_KeeseSwarmNormal_026e3ac0);
BOTW_EXPORT(0x026fcde0, &helper_Arrow_026fcde0);
BOTW_EXPORT(0x026fd458, &helper_Arrow_026fd458);
BOTW_EXPORT(0x026fdf80, &helper_Arrow_026fdf80);
BOTW_EXPORT(0x02715724, &helper_LargeCannonAttackRoot_02715724);
BOTW_EXPORT(0x0271d5d8, &helper_LastBossNormalWarpRoot_0271d5d8);
BOTW_EXPORT(0x0271df80, &helper_LastBossNormalWarpRoot_0271df80);
BOTW_EXPORT(0x02724d48, &helper_LastBossShootNormalArrowRoot_02724d48);
BOTW_EXPORT(0x02728578, &helper_LastBossWeaponAttackRoot_02728578);
BOTW_EXPORT(0x027302c0, &helper_LinkageEnemyNormal_027302c0);

} // namespace uking::ai
