// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helperStack_AirOctaState_024c9894(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x1046319cu>());
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res == 0) {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100c882cu>(
                "\343\203\252\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
            0x0u);
    } else {
        auto* res_2 =
            botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_2 == 0) {
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x100c882cu>(
                    "\343\203\252\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
                0x0u);
        } else {
            const u32 res_3 = virtualCall<u32>(res_2, 0x1cu, 7u);
            if (!(static_cast<s32>(res_3) == 20)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100c882cu>(
                        "\343\203\252\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
                    0x0u);
            }
        }
    }
}

u32 helperStack_AnimalBattleMoveLeave_024cf8c4(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x220u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 res = botw::abi::call<u32>(
        0x02b6882cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0x0u, 0x1u, 0x0u,
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    return ((res ^ 0x1u) & 0xffu);
}

void helperStack_AnimalBattleMoveLeave_024cfb8c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d0cd8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100c9914u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x34u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100c990cu>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d0d74u, 0x0u);
}

void helperStack_AnimalPreAttack_024d62d4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d6d0cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca42cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ca41cu>("\345\257\276\350\261\241\343\202\222\345\220\221\343\201\217"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d6da8u, 0x0u);
}

void helperStack_AnimalPreAttack_024d637c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d6d0cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca448u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ca438u>("\350\267\235\351\233\242\343\202\222\345\217\226\343\202\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d6da8u, 0x0u);
}

void helperStack_AnimalRangeKeepMove_024d7378(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d8088u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca644u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x48u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ca63cu>("\351\233\242\350\204\261"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d8124u, 0x0u);
}

void helperStack_AnimalRangeKeepMove_024d7524(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d8088u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca660u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x48u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ca658u>("\346\216\245\350\277\221"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d8124u, 0x0u);
}

void helperStack_AnimalRangeKeepMove_024d75cc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d8088u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca66cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x48u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ca678u>("\351\200\232\345\270\270\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d8124u, 0x0u);
}

f32 helperStack_AnimalRangeKeepMoveWithLOS_024d86a8(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x214u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    return (((static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x850u)) -
              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
             (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x850u)) -
              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))) +
            ((static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x858u)) -
              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) *
             (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x858u)) -
              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))));
}

void helperStack_AnimalRangeKeepMoveWithLOS_024d8f3c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d9f30u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca930u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x58u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ca928u>("\351\233\242\350\204\261"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d9fccu, 0x0u);
}

void helperStack_AnimalRangeKeepMoveWithLOS_024d9010(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d9f30u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ca93cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x58u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ca948u>("\351\200\232\345\270\270\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24d9fccu, 0x0u);
}

void helperStack_AnimalRushAttack_024ddb68(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24de234u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cb300u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x38u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cb2f8u>("\347\252\201\351\200\262"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24de2d0u, 0x0u);
}

void helperStack_AppearFromTarget_024df960(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x20000u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e196cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cbabcu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100cbac8u>("\346\271\247\345\207\272\346\272\226\345\202\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e1a08u, 0x0u);
}

u32 helperStack_AppearFromTarget_024e0174(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (fieldAt<u8>(self, 0x4du) == 0) {
        return 0x1u;
    } else {
        const u32 res = botw::abi::call<u32>(0x02b636b4u, local_buf.ptr(), param_b);
        if (res == 0) {
            return 0x0u;
        } else {
            if (std::fabs((static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u)) -
                           static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) <
                static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) {
                return 0x1u;
            } else {
                return 0x0u;
            }
        }
    }
}

void helperStack_AppearFromTarget_024e1e10(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<f32>>(self, 0x5cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x54u) = 3.0f;
    fieldAt<be<f32>>(self, 0x58u) = 3.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e26a4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cbd24u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100cbd30u>("\346\271\247\345\207\272\345\207\272\347\217\276"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e2740u, 0x0u);
}

void helperStack_AssassinBattle_024e6db0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e82bcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ccd7cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ccd74u>("\350\273\242\347\247\273"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8358u, 0x0u);
}

void helperStack_AssassinBattle_024e6e60(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e82bcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ccd88u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ccd94u>("\347\233\264\351\200\262\346\216\245\350\277\221"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8358u, 0x0u);
}

void helperStack_AssassinBattle_024e6f10(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e82bcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ccda4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ccdb0u>(
            "\347\233\264\351\200\262\344\270\215\350\203\275\346\216\245\350\277\221"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8358u, 0x0u);
}

void helperStack_AssassinBattle_024e73dc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e82bcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ccddcu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ccdd4u>("\350\253\246\343\202\201"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8358u, 0x0u);
}

void helperStack_AssassinBattle_024e7720(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e82bcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ccdecu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ccdf8u>("\345\206\205\345\201\264\350\273\242\347\247\273"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8358u, 0x0u);
}

void helperStack_AssassinBattle_024e78b0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e82bcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cce10u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cce08u>("\351\200\237\346\224\273"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8358u, 0x0u);
}

void helperStack_AssassinBattleMove_024e894c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8d88u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cd0b0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cd0a8u>("\350\273\242\347\247\273"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e8e24u, 0x0u);
}

void helperStack_AssassinBattleRange_024e9358(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e9e14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cd2a0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100cd2acu>("\345\244\211\343\202\217\343\202\212\350\272\253"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e9eb0u, 0x0u);
}

void helperStack_AssassinBattleRange_024e9640(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e9e14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cd2c4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100cd2d0u>("\343\202\265\343\203\274\343\203\223\343\202\271"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24e9eb0u, 0x0u);
}

void helperStack_AssassinBossBattle_024eac90(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24eba3cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cd740u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cd738u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24ebad8u, 0x0u);
}

void helperStack_AssassinBossBattle_024ead44(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24eba3cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cd74cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100cd758u>("\346\247\230\345\255\220\350\246\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24ebad8u, 0x0u);
}

void helperStack_AssassinBossBattle_024eaf3c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24eba3cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cd778u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cd770u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24ebad8u, 0x0u);
}

void helperStack_AssassinBossEscapeFromTarget_024eca74(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24ed528u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cdad4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100cdae0u>(
            "\345\276\214\351\200\200\344\270\215\350\203\275\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24ed5c4u, 0x0u);
}

void helperStack_AssassinBossFirstBattleMove_024ef290(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24efd30u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cdff8u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ce004u>(
            "\347\233\264\347\267\232\346\216\245\350\277\221\345\217\257\350\203\275"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24efdccu, 0x0u);
}

u32 helperStack_AssassinBossFirstRoot_024f1320(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x100ce3b8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x100ce3bcu>());
    const u32 res = botw::abi::call<u32>(
        0x0370f324u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0xeu,
        0x0u, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x025e8af0u, self);
        return res_2;
    } else {
        auto* res_3 =
            botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_3 == 0) {
            const u32 res_4 = botw::abi::call<u32>(0x025e8af0u, self);
            return res_4;
        } else {
            const u32 res_5 = virtualCall<u32>(res_3, 0x1cu, 7u);
            if (static_cast<s32>(res_5) != 12) {
                const u32 res_6 = botw::abi::call<u32>(0x025e8af0u, self);
                return res_6;
            } else {
                return 0x0u;
            }
        }
    }
}

void helperStack_AssassinFieldShooterBattle_024f8bb0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24f8ffcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cf900u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100cf8f8u>("\350\273\242\347\247\273"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x24f9098u, 0x0u);
}

void helperStack_AssassinRoot_02501f34(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2502f2cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d1658u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d1650u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2502fc8u, 0x0u);
}

u32 helperStack_AssassinRoot_025020e0(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* res = botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>()));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)) + 0.100000001f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const u32 res_2 = botw::abi::call<u32>(
        0x02b67150u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) +
         0.100000001f));
    return ((res_2 ^ 0x1u) & 0xffu);
}

void helperStack_AssassinRoot_02502354(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2502f2cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d1678u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d1670u>("\350\253\246\343\202\201"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2502fc8u, 0x0u);
}

void helperStack_AssassinRoot_02502404(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2502f2cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d1684u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d1690u>("\346\210\246\351\227\230\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2502fc8u, 0x0u);
}

void helperStack_BackAttackEnemyBattle_025087f4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2508f30u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d2904u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d2910u>("\350\203\214\351\235\242\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x50u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2508fccu, 0x0u);
}

void helperStack_BackStepAndAttack_025097d8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    fieldAt<be<u32>>(self, 0x3cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) + 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250a670u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d2b0cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d2b18u>(
            "\343\203\220\343\203\203\343\202\257\343\202\271\343\203\206\343\203\203\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250a70cu, 0x0u);
}

void helperStack_BackStepAndAttack_02509cdc(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250a670u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d2b3cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d2b34u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250a70cu, 0x0u);
}

void helperStack_BackStepAndAttack_02509d90(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x40u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)) + 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250a670u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d2b50u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d2b48u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250a70cu, 0x0u);
}

void helperStack_BeamExplodeEitherHit_0250cc54(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250cd40u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d33c8u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u),
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d33c0u>("\347\210\206\347\231\272"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250cddcu, 0x0u);
}

void helperStack_BocoblinBackStepAttack_02516420(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2516848u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d5080u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    virtualCall<void>(param_b, 0x4u, 2u);
    botw::abi::call<void>(0x037b8284u, self, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25168e4u, 0x0u);
}

void helperStack_BocoblinBackStepAttack_0251736c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2518490u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d52b8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d52c4u>("\345\276\214\343\201\232\343\201\225\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x251852cu, 0x0u);
}

void helperStack_BocoblinBackStepAttack_025175e0(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2518490u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d52e4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d52dcu>("\345\211\215\351\200\262"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251852cu, 0x0u);
}

void helperStack_BocoblinBackStepAttack_025179b8(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2518490u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d5304u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d52fcu>("\351\235\231\346\255\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x251852cu, 0x0u);
}

f32 helperStack_BokoblinArrowAttack_02519060(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* res = botw::abi::call<void*>(0x02519058u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    auto* res_2 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x4u));
    return (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)) -
            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)));
}

void helperStack_BokoblinArrowAttack_025193b0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x68u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251a3c4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d55fcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0xacu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100d5608u>("\345\274\223\346\247\213\343\201\210"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251a460u, 0x0u);
}

void helperStack_BokoblinHoldArrow_0251adec(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x251b434u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d581cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d5814u>("\347\231\272\345\260\204"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x251b4d0u, 0x0u);
}

void helperStack_BokoblinHoldArrow_0251ba5c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251c09cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d59b8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d59a8u>("\345\233\203\343\201\227\347\253\213\343\201\246\343\202\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251c138u, 0x0u);
}

void helperStack_BokoblinHoldArrow_0251bb04(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251c09cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d59ccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d59c4u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251c138u, 0x0u);
}

void helperStack_BokoblinHoldArrow_0251c9b4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) != 0)) {
            if (!(fieldAt<u8>(self, 0x3cu) != 0)) {
                botw::abi::call<void>(0x0251c898u, self);
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251d3e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d5b9cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d5b94u>("\345\250\201\345\232\207"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251d484u, 0x0u);
}

void helperStack_BokoblinHoldArrow_0251cb6c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0378c980u, (reinterpret_cast<u8*>(self) + 0x38u));
    botw::abi::call<void>(0x0378af8cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251d3e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d5bb8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d5bb0u>("\346\212\225\347\237\263"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x251d484u, 0x0u);
}

void helperStack_BowEquiped_02524104(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xeu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x29u;
    botw::abi::call<void>(0x02523fa8u, self, local_buf.ptr(),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d66bcu>("\345\260\204\346\222\203"),
                          0x0u);
}

void helperStack_BreathAttackEnemyBattle_0252e16c(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x252f4f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0252e010u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d7208u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d7214u>("\346\210\246\351\227\230\346\272\226\345\202\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x252f58cu, 0x0u);
}

void helperStack_CalledEnemyMove_025316cc(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x025314c0u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2532258u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d7870u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100d787cu>("\350\277\221\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25322f4u, 0x0u);
}

void helperStack_CalledEnemyMove_0253192c(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x025317e0u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2532258u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d7890u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d7888u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25322f4u, 0x0u);
}

void helperStack_CapturedActorRoot_02535204(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xf7ffffffu);
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2535f70u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d831cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d8328u>("\351\200\232\345\270\270\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x253600cu, 0x0u);
}

void helperStack_ChaseSound_025397cc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<f32>>(self, 0x4cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<f32>>(self, 0x50u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x4u));
    fieldAt<be<f32>>(self, 0x54u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x253aa4cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d8e4cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100d8e58u>("\347\233\264\347\267\232\350\277\275\350\267\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x253aae8u, 0x0u);
}

void helperStack_ChaseSound_02539e8c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x253aa4cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d8ee0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d8ed8u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x253aae8u, 0x0u);
}

void helperStack_ChuchuTypeSelect_0254674c(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x02546388u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2547620u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100db578u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100db584u>("\351\201\240\343\201\226\343\201\213\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25476bcu, 0x0u);
}

void helperStack_ChuchuTypeSelect_025472c4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2547620u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100db5fcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100db5f4u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25476bcu, 0x0u);
}

void helperStack_CircleMoveFlying_02548d90(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u) == 0) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(self, 0x58u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(self, 0x60u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        fieldAt<be<f32>>(self, 0x5cu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    } else {
        botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              local_buf.ptr());
        fieldAt<be<f32>>(self, 0x5cu) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(self, 0x60u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    }
}

void helperStack_CliffDistanceSelectThreeAction_0254c944(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x254d6dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100dc764u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100dc770u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x254d778u, 0x0u);
}

void helperStack_CountSelect_02557de8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2558144u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100de070u;
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x30u), local_buf.ptr(), 0xau,
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100de068u>("\347\224\237\346\210\220"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25581e0u, 0x0u);
}

void helperStack_DangerAvoidFlagSelect_0255be78(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x255c898u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100dee28u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100dee34u>("\346\226\254\343\202\212\344\273\230\343\201\221"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x255c934u, 0x0u);
}

void helperStack_DangerAvoidFlagSelect_0255bf2c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x255c898u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100dee44u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100dee50u>("\351\247\206\343\201\221\345\257\204\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x255c934u, 0x0u);
}

void helperStack_DisplaySelect_0256473c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    if (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) > 0.0f) {
        const u32 res = botw::abi::call<u32>(
            0x03191d34u, local_buf.ptr(),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
        if (res == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x100e0ed0u;
            const u32 res_2 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
            if (!((res_2 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100e0ed0u>("\347\224\273\351\235\242\345\244\226"), param_b);
            }
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100e0ec4u;
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (!((res_3 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100e0ec4u>("\347\224\273\351\235\242\345\206\205"), param_b);
            }
        }
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x03191c58u, local_buf.ptr());
        if (res_4 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x100e0ed0u;
            const u32 res_5 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
            if (!((res_5 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100e0ed0u>("\347\224\273\351\235\242\345\244\226"), param_b);
            }
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100e0ec4u;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (!((res_6 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100e0ec4u>("\347\224\273\351\235\242\345\206\205"), param_b);
            }
        }
    }
}

void helperStack_DisplaySelect_02564dfc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2565138u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e1064u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e105cu>("\345\276\214\351\200\200"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25651d4u, 0x0u);
}

u32 helperStack_DomesticNormal_02569220(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x033aae7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             static_cast<u32>(fieldAt<be<u32>>(self, 0x278u)));
    fieldAt<be<u32>>(self, 0x27cu) = res;
    if (res != 0) {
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
        const u32 res_2 =
            botw::abi::call<u32>(0x033ab3ccu, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        auto* res_3 = botw::abi::call<void*>(
            0x0314dba0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x27cu)), res_2);
        fieldAt<be<u32>>(self, 0x280u) = static_cast<u32>(fieldAt<be<u32>>(res_3, 0x0u));
        fieldAt<be<u32>>(self, 0x284u) = static_cast<u32>(fieldAt<be<u32>>(res_3, 0x4u));
        fieldAt<be<u32>>(self, 0x288u) = static_cast<u32>(fieldAt<be<u32>>(res_3, 0x8u));
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) ==
            0) {
            const u32 res_4 =
                botw::abi::call<u32>(0x0339b758u, (reinterpret_cast<u8*>(self) + 0x280u), 0x0u,
                                     static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                     static_cast<u32>(fieldAt<be<u32>>(self, 0x278u)));
            if (res_4 == 0) {
                botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      (reinterpret_cast<u8*>(self) + 0x280u));
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(
                0x03138330u, static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
            if (res_5 != 0) {
                auto* res_6 = botw::abi::call<void*>(
                    0x03138330u, static_cast<u32>(fieldAt<be<u32>>(
                                     rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)));
                fieldAt<be<u32>>(self, 0x27cu) = static_cast<u32>(fieldAt<be<u32>>(res_6, 0x0u));
                if (static_cast<u32>(fieldAt<be<u32>>(res_6, 0x0u)) != 0) {
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const u32 res_7 = botw::abi::call<u32>(
                        0x033ab3ccu, static_cast<u32>(fieldAt<be<u32>>(res_6, 0x0u)),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    auto* res_8 = botw::abi::call<void*>(
                        0x0314dba0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x27cu)), res_7);
                    fieldAt<be<u32>>(self, 0x280u) =
                        static_cast<u32>(fieldAt<be<u32>>(res_8, 0x0u));
                    fieldAt<be<u32>>(self, 0x284u) =
                        static_cast<u32>(fieldAt<be<u32>>(res_8, 0x4u));
                    fieldAt<be<u32>>(self, 0x288u) =
                        static_cast<u32>(fieldAt<be<u32>>(res_8, 0x8u));
                } else {
                    const u32 res_9 =
                        botw::abi::call<u32>(0x0339b758u, (reinterpret_cast<u8*>(self) + 0x280u),
                                             0x0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                             static_cast<u32>(fieldAt<be<u32>>(self, 0x278u)));
                    if (res_9 == 0) {
                        botw::abi::call<void>(0x0379864cu,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                              (reinterpret_cast<u8*>(self) + 0x280u));
                    }
                }
            } else {
                if (static_cast<u32>(fieldAt<be<u32>>(self, 0x27cu)) != 0) {
                    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
                    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
                        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                    const u32 res_10 = botw::abi::call<u32>(
                        0x033ab3ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x27cu)),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    auto* res_11 = botw::abi::call<void*>(
                        0x0314dba0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x27cu)), res_10);
                    fieldAt<be<u32>>(self, 0x280u) =
                        static_cast<u32>(fieldAt<be<u32>>(res_11, 0x0u));
                    fieldAt<be<u32>>(self, 0x284u) =
                        static_cast<u32>(fieldAt<be<u32>>(res_11, 0x4u));
                    fieldAt<be<u32>>(self, 0x288u) =
                        static_cast<u32>(fieldAt<be<u32>>(res_11, 0x8u));
                } else {
                    const u32 res_12 =
                        botw::abi::call<u32>(0x0339b758u, (reinterpret_cast<u8*>(self) + 0x280u),
                                             0x0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                             static_cast<u32>(fieldAt<be<u32>>(self, 0x278u)));
                    if (res_12 == 0) {
                        botw::abi::call<void>(0x0379864cu,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                              (reinterpret_cast<u8*>(self) + 0x280u));
                    }
                }
            }
        }
    }
    return 0x1u;
}

void helperStack_DominoRoot_0256a654(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x256b444u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e1e88u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e1e90u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e1e9cu>("\345\200\222\343\202\214\343\202\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x256b4e0u, 0x0u);
}

void helperStack_DoorRoot_0256bf70(void* self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    botw::abi::call<void>(0x034c4118u, static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)));
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x256c9f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e213cu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e2148u;
    virtualCall<void>(param_c, 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u)), local_buf.ptr(), 0x0u,
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e2134u>("Close"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x256ca8cu, 0x0u);
}

void helperStack_DragonElecRoot_0256d9a4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xd4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xd0u) = 0x100e2684u;
    botw::abi::call<void>(0x031f9818u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e26c4u;
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_b,
                          local_buf.ptr(), 0xcu, 0x4u);
    botw::abi::call<void>(0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                          rodataStr<0x100e26c8u>("DragonThunderBall"),
                          static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                          0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u, 0x2u);
}

void helperStack_DragonFireRoot_0256e930(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xd4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xd0u) = 0x100e28b0u;
    botw::abi::call<void>(0x031f9818u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e2958u;
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_b,
                          local_buf.ptr(), 0xcu, 0x4u);
    botw::abi::call<void>(0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                          rodataStr<0x100e295cu>("DragonFlameBall"),
                          static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                          0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u, 0x2u);
}

void helperStack_DuckRoot_02582540(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x027fb8b0u, self);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2582734u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100e4ba0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e4bacu>("\346\273\235\346\216\245\350\247\246"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25827d0u, 0x0u);
}

void helperStack_DungeonRotateTag4ElecApp_025879d4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    botw::abi::call<void>(0x0258791cu, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2587ea0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e5c1cu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(fieldAt<be<f32>>(self, 0x28u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e5c14u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2587f3cu, 0x0u);
}

void helperStack_DungeonRotateTagCont_02589d50(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2589df8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e6390u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(fieldAt<be<f32>>(self, 0x24u)));
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e6388u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2589e94u, 0x0u);
}

void helperStack_EarthReleaseAttack_0258cc3c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0x100e7180u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x30u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(param_b) + 0x4u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0xcu, 0x4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7184u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(param_b) + 0x4u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), local_buf.ptr(), 0x4u,
                          0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7190u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(param_b) + 0x4u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(), 0x4u,
                          0x2u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7178u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    botw::abi::call<void>(0x031f9870u, (reinterpret_cast<u8*>(param_b) + 0x4u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), local_buf.ptr(), 0x4u,
                          0x2u);
    botw::abi::call<void>(
        0x037b55a4u, param_b,
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
}

void helperStack_EarthReleaseAttack_0258ce68(u32 self) {
    botw::GuestLocal<LocalStorage<0x680u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x258d490u);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100e71c4u>("\345\276\214\350\241\214\345\213\225"),
                          local_buf.ptr());
    botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x258d52cu, 0x0u);
}

void helperStack_EnemyAngry_0258ea50(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258f090u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7710u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e7708u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258f12cu, 0x0u);
}

void helperStack_EnemyAngry_0258eaf8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258f090u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7724u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100e771cu>("\346\200\222\343\202\212"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258f12cu, 0x0u);
}

void helperStack_EnemyAttackAndAway_0258f8f4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x259015cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e78ecu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e78f8u>("\346\210\246\351\227\230\351\233\242\350\204\261"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25901f8u, 0x0u);
}

void helperStack_EnemyAttackAndAway_0258f99c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x259015cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7908u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e7914u>("\346\210\246\351\227\230\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25901f8u, 0x0u);
}

void helperStack_EnemyAttackAndAway_02590cf0(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x259134cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7b80u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e7b8cu>("\343\203\252\343\203\255\343\203\274\343\203\211"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25913e8u, 0x0u);
}

void helperStack_EnemyBaseArrowAttack_02591c40(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2595fb0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7da4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e7db0u>("\343\203\212\343\203\223\343\203\241\343\203\203\343\202\267\343"
                               "\203\245\347\204\241\343\201\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x259604cu, 0x0u);
}

void helperStack_EnemyBaseArrowAttack_025939c0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x7cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) & 0xfffffffbu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2595fb0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e7e54u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e7e60u>("\344\270\215\346\204\217\350\250\216\343\201\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x259604cu, 0x0u);
}

void helperStack_EnemyChaseShield_0259c30c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x259c5e4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e8cd4u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100e8cc4u>("\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x259c680u, 0x0u);
}

void helperStack_EnemyEscape_025a3f6c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25a4854u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ea078u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ea084u>("\351\200\203\350\265\260\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25a48f0u, 0x0u);
}

void helperStack_EnemyEscapeMove_025a596c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x9ccu)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x9ccu)), 0x0u)) ==
              0)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                (static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u)) + 0xfffffff4u);
            fieldAt<gptr<void>>(local_buf.ptr(), 0x4u) = (reinterpret_cast<u8*>(param_b) - 0xcu);
            botw::abi::call<void>(
                0x025a7550u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x9ccu)), 0x0u)),
                local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x9ccu)), 0x4u) = 0x0u;
        }
    }
}

void helperStack_EnemyEscapeMove_025a5d80(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x9ccu)) == 0)) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x9ccu)), 0x4u) = 0xffffffffu;
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25a7164u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ea2acu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ea2b8u>("\346\216\242\347\264\242\351\200\203\350\265\260"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25a7200u, 0x0u);
}

void helperStack_EnemyEscapeRoot_025a7bb0(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25a817cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ea4ecu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ea4e4u>("\351\200\203\350\265\260"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25a8218u, 0x0u);
}

void helperStack_EnemyEscapeRoot_025a7d08(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25a817cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ea4f8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ea504u>("\351\200\203\350\265\260\347\265\202\344\272\206\346\214\257\343"
                               "\202\212\345\220\221\343\201\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25a8218u, 0x0u);
}

void helperStack_EnemyFeintBattle_025a8780(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25a8fb4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ea714u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ea704u>("\343\203\225\343\202\247\343\202\244\343\203\263\343\203\210"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25a9050u, 0x0u);
}

void helperStack_EnemyFindBadStatusFriend_025aa194(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ab360u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eaabcu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100eaab4u>("\350\277\275\350\267\241"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ab3fcu, 0x0u);
}

void helperStack_EnemyFindBadStatusFriend_025aa668(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ab360u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eaaf8u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100eab04u>("\350\277\275\350\267\241\350\253\246\343\202\201"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ab3fcu, 0x0u);
}

void helperStack_EnemyFindBadStatusFriend_025aa7d0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ab360u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eab14u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100eab20u>("\344\270\215\346\204\217\350\250\216\343\201\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ab3fcu, 0x0u);
}

void helperStack_EnemyFindShootable_025ab7bc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ac788u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ead70u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x38u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ead68u>("\346\216\245\350\277\221"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ac824u, 0x0u);
}

void helperStack_EnemyFindShootable_025ad210(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ad6d4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eafc0u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x28u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100eafccu>("\345\220\221\343\201\215\347\233\264\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ad770u, 0x0u);
}

void helperStack_EnemyFindShootable_025ad2b8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ad6d4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eafe4u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x28u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100eafdcu>("\344\274\232\350\251\261"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ad770u, 0x0u);
}

void helperStack_EnemyFortressWait_025ae5d0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<u8>(self, 0x2b8u) = static_cast<u8>((fieldAt<u8>(self, 0x2b8u) | 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25aed40u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eb3a0u;
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2c0u), local_buf.ptr(), 0xau,
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100eb398u>("\351\243\237\344\272\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25aeddcu, 0x0u);
}

void helperStack_EnemyFortressWait_025b0c2c(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x27cu) = static_cast<u8>((fieldAt<u8>(self, 0x27cu) | 0x2u));
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x0u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x025b05e4u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b2eacu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eb7a0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x22cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)),
                          rodataStr<0x100eb798u>("\346\263\250\346\204\217"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b2f48u, 0x0u);
}

void helperStack_EnemyHide_025b3dc8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x188u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x0u)) ==
              0)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) + 0xfffffff4u);
            fieldAt<gptr<void>>(local_buf.ptr(), 0x4u) = (reinterpret_cast<u8*>(self) + 0x14u);
            botw::abi::call<void>(
                0x025b4fa4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x0u)),
                local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x188u)), 0x4u) = 0x0u;
        }
    }
}

void helperStack_EnemyHideShootingBattle_025b5814(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x30u) = -1.0f;
    fieldAt<be<f32>>(self, 0x28u) = 15.0f;
    fieldAt<be<f32>>(self, 0x2cu) = 15.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25b5d84u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ebec8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ebec0u>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25b5e20u, 0x0u);
}

void helperStack_EnemyLifeSelect_025b7bec(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b8818u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ec528u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x20u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ec520u>("\347\235\200\345\234\260"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b88b4u, 0x0u);
}

void helperStack_EnemyLiftShootItem_025b9014(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b9ec0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ec720u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ec72cu>("\346\212\225\343\201\222\343\201\244\343\201\221"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b9f5cu, 0x0u);
}

void helperStack_EnemyLiftShootItem_025b936c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b9ec0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ec750u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ec748u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b9f5cu, 0x0u);
}

void helperStack_EnemyLiftShootItem_025b9414(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b9ec0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ec764u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ec75cu>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25b9f5cu, 0x0u);
}

void helperStack_EnemyMimicrySelect_025bc928(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25bd770u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ecd98u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ecd90u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25bd80cu, 0x0u);
}

void helperStack_EnemyMoveBattle_025be014(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25be954u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ecfc4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x40u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ecfbcu>("\347\231\272\350\246\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25be9f0u, 0x0u);
}

void helperStack_EnemyMoveBattle_025be0bc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25be954u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ecfd0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100ecfdcu>("\346\234\252\347\231\272\350\246\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25be9f0u, 0x0u);
}

void helperStack_EnemyNoiseTarget_025bef2c(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x88u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x025bee94u, self);
    fieldAt<be<f32>>(self, 0x78u) = static_cast<f32>(fieldAt<be<f32>>(self, 0x68u));
    fieldAt<be<f32>>(self, 0x74u) = static_cast<f32>(fieldAt<be<f32>>(self, 0x64u));
    fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(fieldAt<be<f32>>(self, 0x60u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c14acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed230u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x60u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ed23cu>("\345\210\260\351\201\224\344\270\215\350\203\275"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c1548u, 0x0u);
}

void helperStack_EnemyNoiseTarget_025bfb10(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c14acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed280u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x60u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ed278u>("\351\250\222\343\201\220"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c1548u, 0x0u);
}

void helperStack_EnemyNoiseTarget_025bfbb8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x025bfa14u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x25c14acu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed294u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              (reinterpret_cast<u8*>(self) + 0x60u), local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ed28cu>("\345\276\214\351\200\200"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x25c1548u, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x025bfb10u, self);
        return;
    }
}

void helperStack_EnemyNoiseTarget_025bfd80(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c14acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed2a8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x60u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ed2a0u>("\346\216\245\350\277\221"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c1548u, 0x0u);
}

void helperStack_EnemyNoiseTarget_025bfe28(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c14acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed2b4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x60u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100ed2c0u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c1548u, 0x0u);
}

void helperStack_EnemyNoiseTarget_025c41d4(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x28cu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffff7u);
    botw::abi::call<void>(0x025c4170u, self);
    virtualCall<void>(self, 0xcu, 40u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cb524u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed7c8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(param_b) + 0x34u), local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ed7bcu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ed7d4u>(
            "\350\241\214\345\213\225\344\270\255\344\273\262\351\226\223\347\231\272\350\246\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x025c35e0u, self, (reinterpret_cast<u8*>(param_b) + 0x34u));
    const u32 res =
        botw::abi::call<u32>(0x0294f338u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x02498cccu, res, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                              0x20u);
    }
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cb5c0u, 0x0u);
}

void helperStack_EnemyNoiseTarget_025c7e54(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eda30u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res != 0) {
        fieldAt<be<u32>>(self, 0x28cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) | 0x8u);
    }
    botw::abi::call<void>(0x025c4170u, self);
    virtualCall<void>(self, 0xcu, 40u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2cu));
    fieldAt<be<f32>>(self, 0x24cu) = 50.0f;
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100eda48u>("\350\246\213\345\244\261\343\201\204"), 0x0u);
}

void helperStack_EnemyNotice_025cbad8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cc17cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee030u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ee028u>("\350\277\275\350\267\241"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cc218u, 0x0u);
}

void helperStack_EnemyNotice_025cbb80(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cc17cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee03cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100ee048u>("\343\202\277\343\203\274\343\203\263"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cc218u, 0x0u);
}

void helperStack_EnemyNoticeLimit_025ce5e8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cec30u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee6f4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100ee700u>("\345\256\232\345\223\241\345\206\205"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cecccu, 0x0u);
}

void helperStack_EnemyNoticeLimit_025ce698(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cec30u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee70cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ee718u>(
            "\345\256\232\345\223\241\343\202\252\343\203\274\343\203\220\343\203\274"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cecccu, 0x0u);
}

void helperStack_EnemyNoticeLimit_025cf204(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cf918u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee8b0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100ee8bcu>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cf9b4u, 0x0u);
}

void helperStack_EnemyNoticeLimit_025cf2b8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cf918u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ee8d0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ee8c8u>("\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25cf9b4u, 0x0u);
}

void helperStack_EnemyPursuingAttackCheck_025d4d04(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25d531cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ef624u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100ef630u>("\351\200\232\345\270\270\346\210\246\351\227\230"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25d53b8u, 0x0u);
}

void helperStack_EnemyRandomRepeatSideStep_025d6ecc(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25d7610u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100efaa8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100efab4u>(
            "\343\202\265\343\202\244\343\203\211\343\202\271\343\203\206\343\203\203\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25d76acu, 0x0u);
}

void helperStack_EnemyRangeKeepMove_025d8e80(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    virtualCall<void>(self, 0xcu, 36u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25db4dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100efd94u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100efda0u>("\346\210\246\351\227\230\346\255\251\350\241\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25db578u, 0x0u);
}

void helperStack_EnemyRangeKeepMove_025d930c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x025d8af0u, self);
    virtualCall<void>(self, 0xcu, 39u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25db4dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100efdd8u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100efdd0u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100efde4u>("\346\250\252\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25db578u, 0x0u);
}

void helperStack_EnemyRangeKeepSwimMove_025dc758(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddb44u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0148u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f0154u>("\346\210\246\351\227\230\346\255\251\350\241\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddbe0u, 0x0u);
}

void helperStack_EnemyRangeKeepSwimMove_025dcbd8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddb44u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0168u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f0174u>(
            "\346\210\246\351\227\230\345\276\214\343\201\232\343\201\225\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddbe0u, 0x0u);
}

void helperStack_EnemyRangeKeepSwimMove_025dcd70(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddb44u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f01a8u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f01b4u>("\346\210\246\351\227\230\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25ddbe0u, 0x0u);
}

u32 helperStack_EnemyRangeKeepSwimMove_025de600(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = 0.0f;
    const u32 res = botw::abi::call<u32>(0x02b63720u, local_buf.ptr(), param_b);
    if (static_cast<s32>(res) != 2) {
        return 0x0u;
    } else {
        if (!(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)) <
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xd4u)), 0x0u)))) {
            botw::abi::call<void>(0x025de384u, self, param_b, param_c);
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}

void helperStack_EnemyRecognizeTarget_025df5f4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0eecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f06a0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f06acu>("\346\210\246\346\263\201\344\270\215\345\210\251"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0f88u, 0x0u);
}

u32 helperStack_EnemyRecognizeTarget_025df804(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
        return 0x1u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b1198u;
        auto* res = botw::abi::call<void*>(
            0x03180344u,
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
             0x4u),
            local_buf.ptr());
        if (res == 0) {
            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
            return 0x1u;
        } else {
            if (!(static_cast<f32>(fieldAt<be<f32>>(res, 0x9cu)) <
                  static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)))) {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                return 0x1u;
            } else {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                return 0x0u;
            }
        }
    }
}

void helperStack_EnemyRecognizeTarget_025dfdbc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0eecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0708u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f0714u>(
            "\346\210\246\346\263\201\344\270\215\345\210\251\350\252\215\350\255\230"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e0f88u, 0x0u);
}

void helperStack_EnemyRecognizeTargetBase_025e1a4c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e2410u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f09c0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f09b8u>("\347\211\275\345\210\266"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e24acu, 0x0u);
}

void helperStack_EnemyRecognizeTargetBase_025e1afc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e2410u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f09d4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f09ccu>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e24acu, 0x0u);
}

void helperStack_EnemyReturnSelect_025e3cc0(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e41d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f0d90u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f0d9cu>("\345\276\230\345\276\212\346\255\251\350\241\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25e426cu, 0x0u);
}

void helperStack_EnemySearch_025e9dcc(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25edb4cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1900u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f190cu>(
            "\346\255\246\345\231\250\346\213\276\343\201\204\345\276\205\343\201\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25edbe8u, 0x0u);
}

void helperStack_EnemySearch_025ec584(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25edb4cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f19c0u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x3cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f19d0u>("\346\255\246\345\231\250\346\213\276\343\201\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25edbe8u, 0x0u);
}

void helperStack_EnemySearchHorse_025eefa8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25efe0cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1c68u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x30u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100f1c74u>("\351\246\254\345\210\260\351\201\224"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25efea8u, 0x0u);
}

void helperStack_EnemySearchShieldItemFindPlayer_025f0a14(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f1ab4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1ed0u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x144u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f1edcu>(
            "\343\202\242\343\202\244\343\203\206\343\203\240\347\231\272\350\246\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f1b50u, 0x0u);
}

void helperStack_EnemyShieldSearchOrBattle_025f2054(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f3278u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f21fcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f21f4u>("\351\200\232\345\270\270"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f3314u, 0x0u);
}

void helperStack_EnemyShootAttackExplosives_025f3b68(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f4290u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2430u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f243cu>("\345\276\214\343\201\232\343\201\225\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f432cu, 0x0u);
}

void helperStack_EnemyShootAttackExplosives_025f3c10(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f4290u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2454u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f244cu>("\351\200\203\350\265\260"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f432cu, 0x0u);
}

BOTW_EXPORT(0x024c9894, &helperStack_AirOctaState_024c9894);
BOTW_EXPORT(0x024cf8c4, &helperStack_AnimalBattleMoveLeave_024cf8c4);
BOTW_EXPORT(0x024cfb8c, &helperStack_AnimalBattleMoveLeave_024cfb8c);
BOTW_EXPORT(0x024d62d4, &helperStack_AnimalPreAttack_024d62d4);
BOTW_EXPORT(0x024d637c, &helperStack_AnimalPreAttack_024d637c);
BOTW_EXPORT(0x024d7378, &helperStack_AnimalRangeKeepMove_024d7378);
BOTW_EXPORT(0x024d7524, &helperStack_AnimalRangeKeepMove_024d7524);
BOTW_EXPORT(0x024d75cc, &helperStack_AnimalRangeKeepMove_024d75cc);
BOTW_EXPORT(0x024d86a8, &helperStack_AnimalRangeKeepMoveWithLOS_024d86a8);
BOTW_EXPORT(0x024d8f3c, &helperStack_AnimalRangeKeepMoveWithLOS_024d8f3c);
BOTW_EXPORT(0x024d9010, &helperStack_AnimalRangeKeepMoveWithLOS_024d9010);
BOTW_EXPORT(0x024ddb68, &helperStack_AnimalRushAttack_024ddb68);
BOTW_EXPORT(0x024df960, &helperStack_AppearFromTarget_024df960);
BOTW_EXPORT(0x024e0174, &helperStack_AppearFromTarget_024e0174);
BOTW_EXPORT(0x024e1e10, &helperStack_AppearFromTarget_024e1e10);
BOTW_EXPORT(0x024e6db0, &helperStack_AssassinBattle_024e6db0);
BOTW_EXPORT(0x024e6e60, &helperStack_AssassinBattle_024e6e60);
BOTW_EXPORT(0x024e6f10, &helperStack_AssassinBattle_024e6f10);
BOTW_EXPORT(0x024e73dc, &helperStack_AssassinBattle_024e73dc);
BOTW_EXPORT(0x024e7720, &helperStack_AssassinBattle_024e7720);
BOTW_EXPORT(0x024e78b0, &helperStack_AssassinBattle_024e78b0);
BOTW_EXPORT(0x024e894c, &helperStack_AssassinBattleMove_024e894c);
BOTW_EXPORT(0x024e9358, &helperStack_AssassinBattleRange_024e9358);
BOTW_EXPORT(0x024e9640, &helperStack_AssassinBattleRange_024e9640);
BOTW_EXPORT(0x024eac90, &helperStack_AssassinBossBattle_024eac90);
BOTW_EXPORT(0x024ead44, &helperStack_AssassinBossBattle_024ead44);
BOTW_EXPORT(0x024eaf3c, &helperStack_AssassinBossBattle_024eaf3c);
BOTW_EXPORT(0x024eca74, &helperStack_AssassinBossEscapeFromTarget_024eca74);
BOTW_EXPORT(0x024ef290, &helperStack_AssassinBossFirstBattleMove_024ef290);
BOTW_EXPORT(0x024f1320, &helperStack_AssassinBossFirstRoot_024f1320);
BOTW_EXPORT(0x024f8bb0, &helperStack_AssassinFieldShooterBattle_024f8bb0);
BOTW_EXPORT(0x02501f34, &helperStack_AssassinRoot_02501f34);
BOTW_EXPORT(0x025020e0, &helperStack_AssassinRoot_025020e0);
BOTW_EXPORT(0x02502354, &helperStack_AssassinRoot_02502354);
BOTW_EXPORT(0x02502404, &helperStack_AssassinRoot_02502404);
BOTW_EXPORT(0x025087f4, &helperStack_BackAttackEnemyBattle_025087f4);
BOTW_EXPORT(0x025097d8, &helperStack_BackStepAndAttack_025097d8);
BOTW_EXPORT(0x02509cdc, &helperStack_BackStepAndAttack_02509cdc);
BOTW_EXPORT(0x02509d90, &helperStack_BackStepAndAttack_02509d90);
BOTW_EXPORT(0x0250cc54, &helperStack_BeamExplodeEitherHit_0250cc54);
BOTW_EXPORT(0x02516420, &helperStack_BocoblinBackStepAttack_02516420);
BOTW_EXPORT(0x0251736c, &helperStack_BocoblinBackStepAttack_0251736c);
BOTW_EXPORT(0x025175e0, &helperStack_BocoblinBackStepAttack_025175e0);
BOTW_EXPORT(0x025179b8, &helperStack_BocoblinBackStepAttack_025179b8);
BOTW_EXPORT(0x02519060, &helperStack_BokoblinArrowAttack_02519060);
BOTW_EXPORT(0x025193b0, &helperStack_BokoblinArrowAttack_025193b0);
BOTW_EXPORT(0x0251adec, &helperStack_BokoblinHoldArrow_0251adec);
BOTW_EXPORT(0x0251ba5c, &helperStack_BokoblinHoldArrow_0251ba5c);
BOTW_EXPORT(0x0251bb04, &helperStack_BokoblinHoldArrow_0251bb04);
BOTW_EXPORT(0x0251c9b4, &helperStack_BokoblinHoldArrow_0251c9b4);
BOTW_EXPORT(0x0251cb6c, &helperStack_BokoblinHoldArrow_0251cb6c);
BOTW_EXPORT(0x02524104, &helperStack_BowEquiped_02524104);
BOTW_EXPORT(0x0252e16c, &helperStack_BreathAttackEnemyBattle_0252e16c);
BOTW_EXPORT(0x025316cc, &helperStack_CalledEnemyMove_025316cc);
BOTW_EXPORT(0x0253192c, &helperStack_CalledEnemyMove_0253192c);
BOTW_EXPORT(0x02535204, &helperStack_CapturedActorRoot_02535204);
BOTW_EXPORT(0x025397cc, &helperStack_ChaseSound_025397cc);
BOTW_EXPORT(0x02539e8c, &helperStack_ChaseSound_02539e8c);
BOTW_EXPORT(0x0254674c, &helperStack_ChuchuTypeSelect_0254674c);
BOTW_EXPORT(0x025472c4, &helperStack_ChuchuTypeSelect_025472c4);
BOTW_EXPORT(0x02548d90, &helperStack_CircleMoveFlying_02548d90);
BOTW_EXPORT(0x0254c944, &helperStack_CliffDistanceSelectThreeAction_0254c944);
BOTW_EXPORT(0x02557de8, &helperStack_CountSelect_02557de8);
BOTW_EXPORT(0x0255be78, &helperStack_DangerAvoidFlagSelect_0255be78);
BOTW_EXPORT(0x0255bf2c, &helperStack_DangerAvoidFlagSelect_0255bf2c);
BOTW_EXPORT(0x0256473c, &helperStack_DisplaySelect_0256473c);
BOTW_EXPORT(0x02564dfc, &helperStack_DisplaySelect_02564dfc);
BOTW_EXPORT(0x02569220, &helperStack_DomesticNormal_02569220);
BOTW_EXPORT(0x0256a654, &helperStack_DominoRoot_0256a654);
BOTW_EXPORT(0x0256bf70, &helperStack_DoorRoot_0256bf70);
BOTW_EXPORT(0x0256d9a4, &helperStack_DragonElecRoot_0256d9a4);
BOTW_EXPORT(0x0256e930, &helperStack_DragonFireRoot_0256e930);
BOTW_EXPORT(0x02582540, &helperStack_DuckRoot_02582540);
BOTW_EXPORT(0x025879d4, &helperStack_DungeonRotateTag4ElecApp_025879d4);
BOTW_EXPORT(0x02589d50, &helperStack_DungeonRotateTagCont_02589d50);
BOTW_EXPORT(0x0258cc3c, &helperStack_EarthReleaseAttack_0258cc3c);
BOTW_EXPORT(0x0258ce68, &helperStack_EarthReleaseAttack_0258ce68);
BOTW_EXPORT(0x0258ea50, &helperStack_EnemyAngry_0258ea50);
BOTW_EXPORT(0x0258eaf8, &helperStack_EnemyAngry_0258eaf8);
BOTW_EXPORT(0x0258f8f4, &helperStack_EnemyAttackAndAway_0258f8f4);
BOTW_EXPORT(0x0258f99c, &helperStack_EnemyAttackAndAway_0258f99c);
BOTW_EXPORT(0x02590cf0, &helperStack_EnemyAttackAndAway_02590cf0);
BOTW_EXPORT(0x02591c40, &helperStack_EnemyBaseArrowAttack_02591c40);
BOTW_EXPORT(0x025939c0, &helperStack_EnemyBaseArrowAttack_025939c0);
BOTW_EXPORT(0x0259c30c, &helperStack_EnemyChaseShield_0259c30c);
BOTW_EXPORT(0x025a3f6c, &helperStack_EnemyEscape_025a3f6c);
BOTW_EXPORT(0x025a596c, &helperStack_EnemyEscapeMove_025a596c);
BOTW_EXPORT(0x025a5d80, &helperStack_EnemyEscapeMove_025a5d80);
BOTW_EXPORT(0x025a7bb0, &helperStack_EnemyEscapeRoot_025a7bb0);
BOTW_EXPORT(0x025a7d08, &helperStack_EnemyEscapeRoot_025a7d08);
BOTW_EXPORT(0x025a8780, &helperStack_EnemyFeintBattle_025a8780);
BOTW_EXPORT(0x025aa194, &helperStack_EnemyFindBadStatusFriend_025aa194);
BOTW_EXPORT(0x025aa668, &helperStack_EnemyFindBadStatusFriend_025aa668);
BOTW_EXPORT(0x025aa7d0, &helperStack_EnemyFindBadStatusFriend_025aa7d0);
BOTW_EXPORT(0x025ab7bc, &helperStack_EnemyFindShootable_025ab7bc);
BOTW_EXPORT(0x025ad210, &helperStack_EnemyFindShootable_025ad210);
BOTW_EXPORT(0x025ad2b8, &helperStack_EnemyFindShootable_025ad2b8);
BOTW_EXPORT(0x025ae5d0, &helperStack_EnemyFortressWait_025ae5d0);
BOTW_EXPORT(0x025b0c2c, &helperStack_EnemyFortressWait_025b0c2c);
BOTW_EXPORT(0x025b3dc8, &helperStack_EnemyHide_025b3dc8);
BOTW_EXPORT(0x025b5814, &helperStack_EnemyHideShootingBattle_025b5814);
BOTW_EXPORT(0x025b7bec, &helperStack_EnemyLifeSelect_025b7bec);
BOTW_EXPORT(0x025b9014, &helperStack_EnemyLiftShootItem_025b9014);
BOTW_EXPORT(0x025b936c, &helperStack_EnemyLiftShootItem_025b936c);
BOTW_EXPORT(0x025b9414, &helperStack_EnemyLiftShootItem_025b9414);
BOTW_EXPORT(0x025bc928, &helperStack_EnemyMimicrySelect_025bc928);
BOTW_EXPORT(0x025be014, &helperStack_EnemyMoveBattle_025be014);
BOTW_EXPORT(0x025be0bc, &helperStack_EnemyMoveBattle_025be0bc);
BOTW_EXPORT(0x025bef2c, &helperStack_EnemyNoiseTarget_025bef2c);
BOTW_EXPORT(0x025bfb10, &helperStack_EnemyNoiseTarget_025bfb10);
BOTW_EXPORT(0x025bfbb8, &helperStack_EnemyNoiseTarget_025bfbb8);
BOTW_EXPORT(0x025bfd80, &helperStack_EnemyNoiseTarget_025bfd80);
BOTW_EXPORT(0x025bfe28, &helperStack_EnemyNoiseTarget_025bfe28);
BOTW_EXPORT(0x025c41d4, &helperStack_EnemyNoiseTarget_025c41d4);
BOTW_EXPORT(0x025c7e54, &helperStack_EnemyNoiseTarget_025c7e54);
BOTW_EXPORT(0x025cbad8, &helperStack_EnemyNotice_025cbad8);
BOTW_EXPORT(0x025cbb80, &helperStack_EnemyNotice_025cbb80);
BOTW_EXPORT(0x025ce5e8, &helperStack_EnemyNoticeLimit_025ce5e8);
BOTW_EXPORT(0x025ce698, &helperStack_EnemyNoticeLimit_025ce698);
BOTW_EXPORT(0x025cf204, &helperStack_EnemyNoticeLimit_025cf204);
BOTW_EXPORT(0x025cf2b8, &helperStack_EnemyNoticeLimit_025cf2b8);
BOTW_EXPORT(0x025d4d04, &helperStack_EnemyPursuingAttackCheck_025d4d04);
BOTW_EXPORT(0x025d6ecc, &helperStack_EnemyRandomRepeatSideStep_025d6ecc);
BOTW_EXPORT(0x025d8e80, &helperStack_EnemyRangeKeepMove_025d8e80);
BOTW_EXPORT(0x025d930c, &helperStack_EnemyRangeKeepMove_025d930c);
BOTW_EXPORT(0x025dc758, &helperStack_EnemyRangeKeepSwimMove_025dc758);
BOTW_EXPORT(0x025dcbd8, &helperStack_EnemyRangeKeepSwimMove_025dcbd8);
BOTW_EXPORT(0x025dcd70, &helperStack_EnemyRangeKeepSwimMove_025dcd70);
BOTW_EXPORT(0x025de600, &helperStack_EnemyRangeKeepSwimMove_025de600);
BOTW_EXPORT(0x025df5f4, &helperStack_EnemyRecognizeTarget_025df5f4);
BOTW_EXPORT(0x025df804, &helperStack_EnemyRecognizeTarget_025df804);
BOTW_EXPORT(0x025dfdbc, &helperStack_EnemyRecognizeTarget_025dfdbc);
BOTW_EXPORT(0x025e1a4c, &helperStack_EnemyRecognizeTargetBase_025e1a4c);
BOTW_EXPORT(0x025e1afc, &helperStack_EnemyRecognizeTargetBase_025e1afc);
BOTW_EXPORT(0x025e3cc0, &helperStack_EnemyReturnSelect_025e3cc0);
BOTW_EXPORT(0x025e9dcc, &helperStack_EnemySearch_025e9dcc);
BOTW_EXPORT(0x025ec584, &helperStack_EnemySearch_025ec584);
BOTW_EXPORT(0x025eefa8, &helperStack_EnemySearchHorse_025eefa8);
BOTW_EXPORT(0x025f0a14, &helperStack_EnemySearchShieldItemFindPlayer_025f0a14);
BOTW_EXPORT(0x025f2054, &helperStack_EnemyShieldSearchOrBattle_025f2054);
BOTW_EXPORT(0x025f3b68, &helperStack_EnemyShootAttackExplosives_025f3b68);
BOTW_EXPORT(0x025f3c10, &helperStack_EnemyShootAttackExplosives_025f3c10);

} // namespace uking::ai
