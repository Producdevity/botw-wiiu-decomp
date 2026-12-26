// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helper_LumberjackFallenTree_027342f8(void* self, void* param_b, u32 param_c, u32 param_d,
                                          u32 param_e, void* param_f) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) == -1)) {
        auto* res = botw::abi::call<void*>(
            0x02b62bc8u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x14u)), 0x0u)));
        if (res != 0) {
            const u32 res_2 = virtualCall<u32>(res, 0x1cu, 8u, 0x4u);
            virtualCall<void>(res, 0x1cu, 26u, local_buf.ptr());
            botw::abi::call<void>(0x02733d44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x14u)),
                                  local_buf.ptr());
            if (res_2 != 0) {
                fieldAt<be<u32>>(param_b, 0x0u) = 0x0u;
            }
        }
    }
    return;
}

void helper_LynelBackStepFromTarget_0273cd14(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + -1)) >= -5) {
        u32 phi = 0u;
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + -1)) <= 5) {
            phi = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 0xffffffffu);
        } else {
            phi = 0x5u;
        }
        fieldAt<be<u32>>(self, 0x7cu) = phi;
    } else {
        fieldAt<be<u32>>(self, 0x7cu) = 0xfffffffbu;
    }
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
        ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) &
          0xfffff03fu) |
         0x200u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) | 0x4u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273ed04u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101215d8u;
    const u32 res_3 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101215e4u>("\343\203\226\343\203\254\343\202\271"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273eda0u, 0x0u);
    return;
}

void helper_LynelBackStepFromTarget_0273d0c0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 1)) >= -5) {
        u32 phi = 0u;
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 1)) <= 5) {
            phi = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 0x1u);
        } else {
            phi = 0x5u;
        }
        fieldAt<be<u32>>(self, 0x7cu) = phi;
    } else {
        fieldAt<be<u32>>(self, 0x7cu) = 0xfffffffbu;
    }
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
        ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) &
          0xfffff03fu) |
         0x400u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) | 0x8u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273ed04u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101215f0u;
    const u32 res_3 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101215fcu>("\345\222\206\345\223\256\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273eda0u, 0x0u);
    return;
}

void helper_LynelBackStepFromTarget_0273e3e4(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + -1)) >= -5) {
        u32 phi = 0u;
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + -1)) <= 5) {
            phi = (static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + 0xffffffffu);
        } else {
            phi = 0x5u;
        }
        fieldAt<be<u32>>(self, 0x78u) = phi;
    } else {
        fieldAt<be<u32>>(self, 0x78u) = 0xfffffffbu;
    }
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
        ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) &
          0xfffff03fu) |
         0x80u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273ed04u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101217dcu;
    const u32 res_3 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101217e8u;
    const u32 res_4 =
        botw::abi::call<u32>(0x0294eb44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_4,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101217f4u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10121804u>("\347\252\201\351\200\262\345\210\207\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273eda0u, 0x0u);
    return;
}

void helper_LynelBackStepFromTarget_0273e540(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x74u) = 0x0u;
    if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + 1)) >= -5) {
        u32 phi = 0u;
        if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + 1)) <= 5) {
            phi = (static_cast<u32>(fieldAt<be<u32>>(self, 0x78u)) + 0x1u);
        } else {
            phi = 0x5u;
        }
        fieldAt<be<u32>>(self, 0x78u) = phi;
    } else {
        fieldAt<be<u32>>(self, 0x78u) = 0xfffffffbu;
    }
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
        ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) &
          0xfffff03fu) |
         0x100u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273ed04u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10121814u;
    const u32 res_3 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10121820u;
    const u32 res_4 =
        botw::abi::call<u32>(0x0294eb44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_4,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012182cu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1012183cu>("6\350\266\263\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273eda0u, 0x0u);
    return;
}

u32 helper_LynelRecognizeTarget_0274ad64(void* self, u32 param_b) {
    const u32 res = botw::abi::call<u32>(0x030e01e4u, param_b);
    u32 phi_3 = 0u;
    if (res == 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(
            0x02957ee8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)));
        phi_3 = res_2;
    }
    return phi_3;
}

void helper_LynelRecognizeTarget_0274b54c(void* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x4u, 1.0f);
    fieldAt<be<f32>>(self, 0x84u) = 20.0f;
    return;
}

void helper_MagicBattle_027567a0(void* self) {
    botw::GuestLocal<LocalStorage<0x11cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x114u) = 0x10124cf8u;
    botw::abi::call<void>(0x031f9818u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u));
    fieldAt<gptr<void>>(local_buf.ptr(), 0x14u) = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x20u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10263950u;
    botw::abi::call<void>(0x030b0fbcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(local_buf.ptr(), 0x14u)), 0x0u) =
        static_cast<u8>(botw::global_at<u8, 0x10263a00u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10124c80u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x44u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10124d38u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x40u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x48u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xcu, 0x4u);
    virtualCall<void>(self, 0xcu, 43u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu));
    virtualCall<void>(local_buf.ptr(), 0x18u, 2u);
    botw::abi::call<void>(0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u)),
                          static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                          (reinterpret_cast<u8*>(self) + 0x68u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4cu), 0x0u, 0x1u);
    return;
}

void helper_MotorcycleRoot_0276fa44(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) == 0)) {
        virtualCall<void>(
            rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 84u,
            static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)), 0x0u, 0x1u,
            static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u)),
                0x2acu)));
        fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    }
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10129cc0u>("\345\207\272\347\217\276"),
                          0x0u);
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(param_b, 0x0u) = 0x200u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
    fieldAt<u8>(self, 0x45u) = static_cast<u8>((fieldAt<u8>(self, 0x45u) | 0x8u));
    return;
}

u32 helper_MoveRemainsElectric_02778d24(void* self) {
    const u32 res = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_2 = botw::abi::call<u32>(0x0378da88u, res);
    u32 phi_4 = 0u;
    if (res_2 == 0) {
        phi_4 = 0x0u;
    } else {
        const u32 res_3 = botw::abi::call<u32>(
            0x02b68d54u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)));
        phi_4 = ((res_3 ^ 0x1u) & 0xffu);
    }
    return phi_4;
}

void helper_NavMove_0277f900(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
    if (res != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) == 0)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u)) + 0xfffffff4u);
                fieldAt<gptr<void>>(local_buf.ptr(), 0x4u) =
                    (reinterpret_cast<u8*>(param_b) - 0xcu);
                botw::abi::call<void>(0x025b4fa4u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)),
                                      local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u) = 0x0u;
            }
        }
    }
    return;
}

void helper_NavMoveNearTarget_0277fff0(void* self, u32 param_b) {
    fieldAt<be<f32>>(self, 0x274u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x0u));
    fieldAt<be<f32>>(self, 0x278u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x4u));
    fieldAt<be<f32>>(self, 0x27cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x258u)), 0x8u));
    virtualCall<void>(self, 0xcu, 34u, 0x0u);
    botw::abi::call<void>(0x02782028u, self);
    return;
}

void helper_NewRangeSelect_02787c98(void* self, u32 param_b) {
    virtualCall<void>(self, 0xcu, 35u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1012c7e4u>("\350\277\221\350\267\235\351\233\242"), param_b);
    return;
}

void helper_NewRangeSelect_02787cf0(void* self, u32 param_b) {
    virtualCall<void>(self, 0xcu, 36u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1012c7f0u>("\351\201\240\350\267\235\351\233\242"), param_b);
    return;
}

u32 helper_NPCAvoid_027937dc(u32 self, void* param_b, u32 param_c) {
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

u32 helper_NPCConfrontEnemy_0279ee20(u32 self, void* param_b, u32 param_c) {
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

u32 helper_NPCConfrontEnemy_0279eedc(u32 self, void* param_b, u32 param_c) {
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

u32 helper_NPCHorseRide_027a4278(u32 self, void* param_b, u32 param_c) {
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

u32 helper_NPCRoot_027bf774(u32 self, void* param_b, u32 param_c) {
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

u32 helper_OctarockOptionRoot_027da8ec(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* res = botw::abi::call<void*>(0x02c19610u);
    virtualCall<void>(res, 0x4u, 2u);
    auto* res_2 =
        botw::abi::call<void*>(0x037a7ef0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                               static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)));
    if (res_2 == 0) {
        return 0x0u;
    } else {
        u32 phi_3 = 0u;
        if (static_cast<u32>(fieldAt<be<u32>>(res_2, 0xcu)) == 0) {
            phi_3 = 0x0u;
        } else {
            phi_3 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(res_2, 0x14u)), 0x0u));
        }
        if (phi_3 == 0) {
            return 0x0u;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134348u;
            const u32 res_4 = botw::abi::call<u32>(0x033a5a64u, phi_3, 0x0u, local_buf.ptr());
            return res_4;
        }
    }
}

void helper_OctarockWaterWait_027df1f0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x4u, 0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0594u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134eb8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10134ec4u>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\346"
                               "\260\227\343\201\245\343\201\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0630u, 0x0u);
    return;
}

void helper_OctarockWaterWait_027df4a0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    if ((static_cast<f32>(fieldAt<be<f32>>(self, 0x58u)) < 0.0f)) {
        fieldAt<be<f32>>(self, 0x58u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    }
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x2u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0594u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134ee0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134eecu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(fieldAt<be<f32>>(self, 0x58u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10134ef8u>("\351\237\263\346\260\227\343\201\245\343\201\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0630u, 0x0u);
    return;
}

void helper_OctarockWaterWait_027df5b8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    if ((static_cast<f32>(fieldAt<be<f32>>(self, 0x58u)) < 0.0f)) {
        fieldAt<be<f32>>(self, 0x58u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    }
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0594u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134f10u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(fieldAt<be<f32>>(self, 0x58u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10134f08u>("\346\265\256\351\201\212"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0630u, 0x0u);
    return;
}

void helper_OctarockWaterWait_027df698(void* self) {
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u, 0.0f);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10134f1cu>("\346\265\256\351\201\212\347\265\202\344\272\206"), 0x0u);
    return;
}

void helper_OctarockWaterWait_027df8f4(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u, 0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0594u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134f44u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10134f34u>("\343\202\253\343\203\204\343\203\251\345\217\215\345\277\234"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e0630u, 0x0u);
    return;
}

u32 helper_OctarockWaterWait_027e0540(u32 self, void* param_b, u32 param_c) {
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

u32 helper_PreyNormal_027f6e2c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    const u32 res = virtualCall<u32>(self, 0xcu, 38u, local_buf.ptr());
    if (res != 0) {
        botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(self) + 0x74u));
        fieldAt<be<u32>>(self, 0x94u) = 0x0u;
        fieldAt<be<u32>>(self, 0x88u) = 0x0u;
        fieldAt<be<f32>>(self, 0xd8u) = 75.0f;
        fieldAt<be<f32>>(self, 0xdcu) = 75.0f;
        fieldAt<be<u32>>(self, 0x84u) = 0x0u;
        fieldAt<be<u32>>(self, 0x8cu) = 0x8u;
        fieldAt<be<f32>>(self, 0xe0u) = -1.0f;
        fieldAt<be<u32>>(self, 0x90u) = 0x0u;
        return 0x1u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x027f109cu, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            const u32 res_3 = virtualCall<u32>(
                self, 0xcu, 38u, (static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)) + 0x850u));
            if (res_3 == 0) {
                return 0x0u;
            } else {
                botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      (reinterpret_cast<u8*>(self) + 0x74u));
                fieldAt<be<u32>>(self, 0x94u) = 0x0u;
                fieldAt<be<u32>>(self, 0x88u) = 0x0u;
                fieldAt<be<f32>>(self, 0xd8u) = 75.0f;
                fieldAt<be<f32>>(self, 0xdcu) = 75.0f;
                fieldAt<be<u32>>(self, 0x84u) = 0x0u;
                fieldAt<be<u32>>(self, 0x8cu) = 0x8u;
                fieldAt<be<f32>>(self, 0xe0u) = -1.0f;
                fieldAt<be<u32>>(self, 0x90u) = 0x0u;
                return 0x1u;
            }
        }
    }
}

u32 helper_PreyRoot_027fb1f0(void* self) {
    const u32 res = botw::abi::call<u32>(
        0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xfa5c683eu);
    u32 phi_3 = 0u;
    if (res == 0) {
        phi_3 = 0x0u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x5u,
                                 (reinterpret_cast<u8*>(self) + 0x7cu));
        phi_3 = res_2;
    }
    return phi_3;
}

void helper_PriestBossBlowoffDamageSelect_0280f144(void* self) {
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 phi_5 = 0u;
    if (res == 0) {
        phi_5 = 0x1013c100u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x0344a464u, res);
        u32 phi_3 = 0u;
        if (res_2 != 0) {
            phi_3 = 0x1013c110u;
        } else {
            phi_3 = 0x1013c100u;
        }
        phi_5 = phi_3;
    }
    botw::abi::call<void>(0x037b8284u, self, phi_5, 0x0u);
    return;
}

void helper_PriestBossEyeBeam_02816418(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    virtualCall<void>(self, 0xcu, 35u, local_buf.ptr());
    virtualCall<void>(self, 0xcu, 41u, local_buf.ptr());
    return;
}

void helper_PriestBossEyeBeamFourth_02818504(void* self) {
    const u32 res = botw::abi::call<u32>(0x02b62a40u);
    virtualCall<void>(self, 0xcu, 46u, res);
    return;
}

void helper_PriestBossGiantReaction_02820d7c(void* self, void* param_b, u32 param_c, u32 param_d,
                                             u32 param_e) {
    const u32 res = virtualCall<u32>(param_b, 0x1cu, 8u, 0x16u);
    if (res == 0) {
        fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x0u);
        botw::abi::call<void>(0x025a176cu, self, param_b, param_c, param_d, param_e);
        return;
    } else {
        fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x1u);
        botw::abi::call<void>(0x02820cd4u, self, param_e);
        return;
    }
}

void helper_PriestBossNormalReaction_028334d4(void* self, void* param_b, u32 param_c, u32 param_d,
                                              u32 param_e) {
    const u32 res = virtualCall<u32>(param_b, 0x1cu, 8u, 0x16u);
    if (res == 0) {
        fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0x0u);
        botw::abi::call<void>(0x025a176cu, self, param_b, param_c, param_d, param_e);
        return;
    } else {
        fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0x1u);
        botw::abi::call<void>(0x0283342cu, self, param_e);
        return;
    }
}

void helper_PriestBossStageRotationSelector_028408c8(u32 self, u32 param_b) {
    u32 phi = 0u;
    if (param_b == 0) {
        phi = 0x10143544u;
    } else {
        phi = 0x10143534u;
    }
    botw::abi::call<void>(0x037b8284u, self, phi, 0x0u);
    return;
}

u32 helper_RemainElectricCannonBeamAttack_0285a660(u32 self, void* param_b, u32 param_c) {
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

void helper_RemainsWaterBulletController_028671bc(void* self) {
    botw::abi::call<void>(0x0286507cu, self);
    fieldAt<be<u32>>(self, 0x214u) = 0x0u;
    f32 fphi = 0.0f;
    if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x218u)) > 1.1920929e-07f)) {
        fphi = 0.0f;
    } else {
        fphi = 30.0f;
    }
    fieldAt<be<u32>>(self, 0x1dcu) = 0x0u;
    fieldAt<be<f32>>(self, 0x2cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x28u) =
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) + fphi);
    fieldAt<be<f32>>(self, 0x24u) =
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) + fphi);
    botw::abi::call<void>(0x02866d64u, self);
    auto* res_2 = botw::abi::call<void*>(0x02864fd4u, self);
    if (res_2 != 0) {
        fieldAt<be<u32>>(res_2, 0x20u) = 0x1u;
    }
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10149370u>("\345\260\204\345\207\272\345\276\214\345\276\205\346\251\237"),
        0x0u);
    return;
}

u32 helper_RemainsWaterNormal_0286af5c(u32 self, void* param_b, u32 param_c) {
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

void helper_RemainsWaterRoot_0286ba10(void* self, u32 param_b) {
    if (param_b == 0) {
        auto* res = virtualCall<void*>(self, 0xcu, 25u);
        if (res != 0) {
            const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
            if (res_2 != 0) {
                botw::abi::call<void>(0x0286b6d0u, self, 0x0u);
            } else {
                const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
                if (res_3 != 0) {
                    botw::abi::call<void>(0x0286b6d0u, self, 0x0u);
                } else {
                    const u32 res_4 = virtualCall<u32>(res, 0xcu, 5u);
                    if (res_4 != 0) {
                        botw::abi::call<void>(0x0286b6d0u, self, 0x0u);
                    }
                }
            }
        }
    } else {
        botw::abi::call<void>(0x0286b6d0u, self, 0x1u);
    }
    return;
}

void helper_SandwormAttackMove_0287c468(void* self, u32 param_b) {
    if (self != 0) {
        botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x18u), 0x2u);
        if (self != 0) {
            fieldAt<be<u32>>(self, 0x10u) = 0x1014c570u;
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x8u)) == 0)) {
                virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x8u)), 0x1cu, 11u, self);
            }
        }
        if (!((param_b & 0x1u) == 0)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

u32 helper_SandwormNormal_02884c08(u32 self, void* param_b) {
    auto* res = virtualCall<void*>(param_b, 0x0u, 3u);
    u32 phi_3 = 0u;
    if (static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) == 0x8000006u) {
        phi_3 = 0x1u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x025c6f80u, self, param_b);
        phi_3 = res_2;
    }
    return phi_3;
}

BOTW_EXPORT(0x027342f8, &helper_LumberjackFallenTree_027342f8);
BOTW_EXPORT(0x0273cd14, &helper_LynelBackStepFromTarget_0273cd14);
BOTW_EXPORT(0x0273d0c0, &helper_LynelBackStepFromTarget_0273d0c0);
BOTW_EXPORT(0x0273e3e4, &helper_LynelBackStepFromTarget_0273e3e4);
BOTW_EXPORT(0x0273e540, &helper_LynelBackStepFromTarget_0273e540);
BOTW_EXPORT(0x0274ad64, &helper_LynelRecognizeTarget_0274ad64);
BOTW_EXPORT(0x0274b54c, &helper_LynelRecognizeTarget_0274b54c);
BOTW_EXPORT(0x027567a0, &helper_MagicBattle_027567a0);
BOTW_EXPORT(0x0276fa44, &helper_MotorcycleRoot_0276fa44);
BOTW_EXPORT(0x02778d24, &helper_MoveRemainsElectric_02778d24);
BOTW_EXPORT(0x0277f900, &helper_NavMove_0277f900);
BOTW_EXPORT(0x0277fff0, &helper_NavMoveNearTarget_0277fff0);
BOTW_EXPORT(0x02787c98, &helper_NewRangeSelect_02787c98);
BOTW_EXPORT(0x02787cf0, &helper_NewRangeSelect_02787cf0);
BOTW_EXPORT(0x027937dc, &helper_NPCAvoid_027937dc);
BOTW_EXPORT(0x0279ee20, &helper_NPCConfrontEnemy_0279ee20);
BOTW_EXPORT(0x0279eedc, &helper_NPCConfrontEnemy_0279eedc);
BOTW_EXPORT(0x027a4278, &helper_NPCHorseRide_027a4278);
BOTW_EXPORT(0x027bf774, &helper_NPCRoot_027bf774);
BOTW_EXPORT(0x027da8ec, &helper_OctarockOptionRoot_027da8ec);
BOTW_EXPORT(0x027df1f0, &helper_OctarockWaterWait_027df1f0);
BOTW_EXPORT(0x027df4a0, &helper_OctarockWaterWait_027df4a0);
BOTW_EXPORT(0x027df5b8, &helper_OctarockWaterWait_027df5b8);
BOTW_EXPORT(0x027df698, &helper_OctarockWaterWait_027df698);
BOTW_EXPORT(0x027df8f4, &helper_OctarockWaterWait_027df8f4);
BOTW_EXPORT(0x027e0540, &helper_OctarockWaterWait_027e0540);
BOTW_EXPORT(0x027f6e2c, &helper_PreyNormal_027f6e2c);
BOTW_EXPORT(0x027fb1f0, &helper_PreyRoot_027fb1f0);
BOTW_EXPORT(0x0280f144, &helper_PriestBossBlowoffDamageSelect_0280f144);
BOTW_EXPORT(0x02816418, &helper_PriestBossEyeBeam_02816418);
BOTW_EXPORT(0x02818504, &helper_PriestBossEyeBeamFourth_02818504);
BOTW_EXPORT(0x02820d7c, &helper_PriestBossGiantReaction_02820d7c);
BOTW_EXPORT(0x028334d4, &helper_PriestBossNormalReaction_028334d4);
BOTW_EXPORT(0x028408c8, &helper_PriestBossStageRotationSelector_028408c8);
BOTW_EXPORT(0x0285a660, &helper_RemainElectricCannonBeamAttack_0285a660);
BOTW_EXPORT(0x028671bc, &helper_RemainsWaterBulletController_028671bc);
BOTW_EXPORT(0x0286af5c, &helper_RemainsWaterNormal_0286af5c);
BOTW_EXPORT(0x0286ba10, &helper_RemainsWaterRoot_0286ba10);
BOTW_EXPORT(0x0287c468, &helper_SandwormAttackMove_0287c468);
BOTW_EXPORT(0x02884c08, &helper_SandwormNormal_02884c08);

} // namespace uking::ai
