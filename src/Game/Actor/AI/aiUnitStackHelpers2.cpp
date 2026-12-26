// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helperStack_EnemyShootAttackExplosives_025f3ef8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f4290u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2468u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f2460u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f432cu, 0x0u);
}

void helperStack_EnemySyncAttack_025f7388(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    auto* res = botw::abi::call<void*>(0x02c1960cu);
    virtualCall<void>(res, 0x4u, 2u);
    const u32 res_2 = botw::abi::call<u32>(
        0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
        static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)), rodataStr<0x100f2ca8u>("AtkEnemyBody"));
    if (res_2 != 0) {
        botw::abi::call<void>(0x025f6a1cu, self, local_buf.ptr());
        botw::abi::call<void>(0x03489a80u, res_2, local_buf.ptr(), 1.1920929e-07f);
    }
}

void helperStack_EnemyTargetAction_025f7ce8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f86e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2f2cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f2f24u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f8784u, 0x0u);
}

void helperStack_EnemyTargetAction_025f7d90(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f86e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f2f40u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f2f38u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f8784u, 0x0u);
}

void helperStack_EnemyTimelineAI_025faf68(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25fb15cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f3824u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f381cu>("\345\270\260\351\202\204"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25fb1f8u, 0x0u);
}

void helperStack_EnemyTired_025fbbe8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25fc748u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f3a40u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f3a30u>("\346\234\250\346\255\246\345\231\250\347\231\272\350\246\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25fc7e4u, 0x0u);
}

void helperStack_EnemyTired_025fbc90(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25fc748u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f3a50u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100f3a5cu>("\346\234\250\347\231\272\350\246\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25fc7e4u, 0x0u);
}

void helperStack_EnemyTired_025fbd38(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25fc748u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f3a70u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f3a68u>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25fc7e4u, 0x0u);
}

void helperStack_EscapeOrWaitSelect_02608d9c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26091f8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f5a9cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f5a94u>("\351\200\203\350\265\260"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2609294u, 0x0u);
}

void helperStack_EscapeOrWaitSelect_02608e50(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26091f8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f5ab0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f5aa8u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2609294u, 0x0u);
}

void helperStack_FirstSelect_0260b860(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<u32>>(self, 0x40u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(self, 0x3cu) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(self, 0x44u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x260c9f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100f64ccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x3cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f64c4u>("\350\241\214\351\200\262"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x260ca90u, 0x0u);
}

void helperStack_FishRoot_0260ebc0(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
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
    const u32 result = botw::abi::call<u32>(0x02b62a40u);
    const f32 val_2 =
        botw::abi::call<f32>(0x03c6fcc8u, reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu, result);
    fieldAt<be<f32>>(self, 0x11cu) = val_2;
}

u32 helperStack_FishRoot_0260f350(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xfu;
    const u32 res = botw::abi::call<u32>(
        0x034cc2f8u,
        static_cast<u32>(fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)), 0xd8u)),
        local_buf.ptr());
    fieldAt<be<u32>>(self, 0x130u) = res;
    if (res == 0) {
        return 0x0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x2u;
        botw::abi::call<void>(0x034c9b4cu, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x8u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x9u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xau;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        botw::abi::call<void>(
            0x034c9e7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)), param_b, 0x10549de8u,
            -(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x35cu)) -
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x350u))));
        botw::abi::call<void>(0x034cc330u, static_cast<u32>(fieldAt<be<u32>>(self, 0x130u)), 0x0u);
        return 0x1u;
    }
}

void helperStack_FlyingEnemyDistanceKeepMove_02616c1c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26184acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f77fcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f7808u>("\344\275\215\347\275\256\350\252\277\346\225\264"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2618548u, 0x0u);
}

u32 helperStack_FlyMoveToTarget_0261b124(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u)) +
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
    const u32 res =
        botw::abi::call<u32>(0x02b675a0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                             local_buf.ptr(), 0x0u, 0x0u, 0x0u, 0x0u, 0.0f);
    return ((res ^ 0x1u) & 0xffu);
}

void helperStack_FlyMoveToTarget_0261b544(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u)) +
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x261c924u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100f823cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f8248u>("\343\203\212\343\203\223\343\203\241\343\203\203\343\202\267\343"
                               "\203\245\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x261c9c0u, 0x0u);
}

void helperStack_FlyMoveToTarget_0261bd84(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u)) +
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x261c924u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100f82b4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f82a4u>("\351\201\240\350\267\235\351\233\242\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x261c9c0u, 0x0u);
}

void helperStack_ForestGiantChanceWait_0261e4a4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x261f240u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f8a6cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f8a64u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x261f2dcu, 0x0u);
}

void helperStack_ForestGiantNormal_026210b8(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x0294ef2cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26214ccu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f9148u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100f9154u>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\350"
                               "\246\213\345\244\261\343\201\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2621568u, 0x0u);
}

void helperStack_ForestGiantRecognizeTarget_02623778(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2623d80u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f99ecu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f99e4u>("\347\231\272\350\246\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2623e1cu, 0x0u);
}

void helperStack_ForestGiantRecognizeTarget_02623830(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2623d80u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f99f8u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100f9a04u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2623e1cu, 0x0u);
}

void helperStack_ForestGiantRoam_02624440(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2624b00u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f9bf4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f9becu>("\345\270\260\351\202\204"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2624b9cu, 0x0u);
}

void helperStack_ForestGiantRoot_02625b7c(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x2u;
        botw::abi::call<void>(0x0344ba94u, res, local_buf.ptr());
    }
}

void helperStack_FriendCallAction_02629d44(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0339f404u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x262a68cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fab70u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fab68u>("\345\276\205\343\201\244"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x262a728u, 0x0u);
}

void helperStack_GanonApproachOnFloorRoot_0262c4c8(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x262effcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fb5c4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fb5b4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fb5d0u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x5cu)), 0x0u),
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fb5bcu>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x262f098u, 0x0u);
}

void helperStack_GanonBattleOnFloorRoot_02631724(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26323a4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fbb18u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fbb10u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2632440u, 0x0u);
}

void helperStack_GanonBattleOnWallRoot_02632b90(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26340a0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fbd60u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fbd58u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263413cu, 0x0u);
}

void helperStack_GanonBattleOnWallRoot_02632d20(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26340a0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fbd74u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fbd80u>("\350\220\275\344\270\213\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263413cu, 0x0u);
}

void helperStack_GanonBattleOnWallRoot_02632dd8(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x02632dc8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26340a0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fbd98u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fbd90u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x263413cu, 0x0u);
}

void helperStack_GanonBeastWait_0263b134(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263b6a0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd3c8u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fd3d4u>(
            "\343\203\254\343\203\274\343\202\266\343\203\274\347\231\272\345\260\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263b73cu, 0x0u);
}

void helperStack_GanonFarAttackRootOnWall_0263c190(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 0x1u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd80cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fd818u>("\345\274\223\347\237\242\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0x0u);
}

void helperStack_GanonFarAttackRootOnWall_0263c3f8(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 0x5u;
    fieldAt<be<u32>>(self, 0x2cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) + 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd874u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd864u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100fd86cu>("\350\220\275\351\233\267"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0x0u);
}

void helperStack_GanonFarAttackRootOnWall_0263c698(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 0x7u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd8b8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100fd8c4u>("\347\226\276\351\242\250\345\274\276"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0x0u);
}

void helperStack_GanonFarAttackRootOnWall_0263c748(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 0x8u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263db9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd8e0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fd8d0u>("\343\203\223\343\203\274\343\203\240\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x263dc38u, 0x0u);
}

void helperStack_GanonFlameBall_0264168c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0348799cu, param_b);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
    botw::abi::call<void>(0x034878b0u, param_b, local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x4u;
    botw::abi::call<void>(0x034878b0u, param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x5u;
    botw::abi::call<void>(0x034878b0u, param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
}

void helperStack_GanonFlameBall_02641c3c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = 2.0f;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = 0.0f;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = 0.0f;
    fieldAt<be<u32>>(self, 0x0u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(self, 0x4u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(self, 0x8u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
}

void helperStack_GanonNearAttackOnFloorRoot_02642998(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x30u) = 0x4u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26434f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fe3a8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fe398u>("\343\203\223\343\203\274\343\203\240\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2643590u, 0x0u);
}

u32 helperStack_GanonNormalRoot_02644118(void* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
            0) {
            return 0x0u;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                    0x238u)) == 0) {
                return 0x0u;
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
                auto* res_2 =
                    botw::abi::call<void*>(0x03180344u,
                                           (static_cast<u32>(fieldAt<be<u32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
                                            0x4u),
                                           local_buf.ptr());
                if (res_2 == 0) {
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                    return 0x0u;
                } else {
                    if (static_cast<u32>(fieldAt<be<u32>>(res_2, 0x94u)) != 0) {
                        botw::abi::call<void>(0x0379864cu,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                        botw::abi::call<void>(0x0294e1d0u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                              (reinterpret_cast<u8*>(res_2) + 0x4u),
                                              (reinterpret_cast<u8*>(res_2) + 0x4cu), 0x0u);
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                        return 0x1u;
                    } else {
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                        return 0x0u;
                    }
                }
            }
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0378da88u, res);
        if (res_3 == 0) {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0) {
                return 0x0u;
            } else {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                                         0x238u)) == 0) {
                    return 0x0u;
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
                    auto* res_4 = botw::abi::call<void*>(
                        0x03180344u,
                        (static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
                         0x4u),
                        local_buf.ptr());
                    if (res_4 == 0) {
                        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                        return 0x0u;
                    } else {
                        if (static_cast<u32>(fieldAt<be<u32>>(res_4, 0x94u)) != 0) {
                            botw::abi::call<void>(0x0379864cu,
                                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
                            botw::abi::call<void>(0x0294e1d0u,
                                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                                  (reinterpret_cast<u8*>(res_4) + 0x4u),
                                                  (reinterpret_cast<u8*>(res_4) + 0x4cu), 0x0u);
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                            return 0x1u;
                        } else {
                            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                            return 0x0u;
                        }
                    }
                }
            }
        } else {
            return 0x1u;
        }
    }
}

void helperStack_GanonStateChangeRoot_02646688(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2646e38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x02646678u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fee98u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x100fee88u>("\345\243\201\345\274\265\343\202\212\344\273\230\343\201\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2646ed4u, 0x0u);
}

void helperStack_GanonWeaponAttackOnFloor_0264b91c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x264c1d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff754u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100ff74cu>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x264c26cu, 0x0u);
}

u32 helperStack_GerudoQueenBattle_0264f170(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x58u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x0u;
    botw::abi::call<void>(0x033927c8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u),
                          rodataStr<0x1010008cu>("Thunder_Relic02"),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), local_buf.ptr(),
                          0x10549dd0u);
    fieldAt<be<u16>>(local_buf.ptr(), 0x6u) = static_cast<u16>(0xffffffffu);
    fieldAt<be<u16>>(local_buf.ptr(), 0x4u) = static_cast<u16>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x3392aa4u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1010009cu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x100fffe8u;
    fieldAt<gptr<void>>(local_buf.ptr(), 0x1cu) = (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    botw::abi::call<void>(0x0378fb68u, param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(self) + 0x44u),
                              static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)), 0x0u);
        return 0x1u;
    }
}

void helperStack_GiantEscapeFromDamageWater_02653d0c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2654364u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10100dfcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10100df4u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2654400u, 0x0u);
}

void helperStack_GiantEscapeFromDamageWater_02653dc0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2654364u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10100e10u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10100e08u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2654400u, 0x0u);
}

void helperStack_GiantNavMoveTarget_02654ae4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26562e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10100fd4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10100fccu>("\350\204\261\345\207\272"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2656384u, 0x0u);
}

void helperStack_GiantNavMoveTarget_02654e2c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x48u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<f32>>(self, 0x44u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26562e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10101000u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10100ff8u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2656384u, 0x0u);
}

void helperStack_GiantNavMoveTarget_02654fbc(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x48u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<f32>>(self, 0x44u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    const u32 res = botw::abi::call<u32>(0x02654f08u, self, local_buf.ptr());
    if (res == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)) ==
              0)) {
            botw::abi::call<void>(
                0x034676b4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)));
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u) = 0x0u;
        }
    } else {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)) ==
              0)) {
            botw::abi::call<void>(
                0x034676b4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u)),
                local_buf.ptr());
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u) = 0x0u;
        }
    }
}

void helperStack_GiantNavMoveWithFirstAction_026568e0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x02654fbcu, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2656b0cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010120cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10101218u>("\345\205\210\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2656ba8u, 0x0u);
}

u32 helperStack_GiantRoamSelect_026574c4(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10101580u;
    return botw::abi::call<u32>(0x033a5a64u, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)), 0x0u,
                                local_buf.ptr());
}

void helperStack_GiantRoamSelect_02657b40(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0)) {
        botw::abi::call<void>(
            0x0317f700u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
            0x0u);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2657e7cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10101610u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10101608u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2657f18u, 0x0u);
}

void helperStack_GolemNoticeWorry_0265c390(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x265cb60u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10102920u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10102918u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x265cbfcu, 0x0u);
}

void helperStack_GolemNoticeWorry_0265c438(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x265cb60u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010292cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10102938u>("\350\246\213\343\201\276\343\202\217\343\201\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x265cbfcu, 0x0u);
}

void helperStack_GolemRoot_02661104(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x2u;
        botw::abi::call<void>(0x0344ba94u, res, local_buf.ptr());
    }
}

u32 helperStack_GolemRootBase_02663618(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x1b0u)), 0x0u) !=
        botw::global_at<u8, 0x10263a00u>()) {
        const u32 res =
            botw::abi::call<u32>(0x0369ebb8u, param_b, (reinterpret_cast<u8*>(self) + 0x1b0u));
        return res;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10103718u;
        const u32 result = botw::abi::call<u32>(
            0x032965b8u, static_cast<u32>(botw::global_at<be<u32>, 0x1046d688u>()),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const u32 res_3 = botw::abi::call<u32>(
            0x0329475cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046d688u>()), local_buf.ptr(),
            0x1u, result, reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u);
        if (res_3 <= 0x0u) {
            return 0x0u;
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) ==
                255) {
                return 0x0u;
            } else {
                fieldAt<be<u32>>(param_b, 0x0u) =
                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                return 0x1u;
            }
        }
    }
}

void helperStack_GuardianBeamAttack_026775e8(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    auto* res = botw::abi::call<void*>(0x0267ad10u, self);
    if (res == 0)
        return;
    const u32 res_2 = botw::abi::call<u32>(0x020414f4u, res);
    if (res_2 == 0)
        return;
    if (static_cast<u32>(fieldAt<be<u32>>(res, 0xf38u)) == 0) {
        botw::abi::call<void>(0x026775d8u, self);
        return;
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x26787f0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10106a48u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              (static_cast<u32>(fieldAt<be<u32>>(res, 0xf38u)) + 0xcu),
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10106a54u>("\343\203\201\343\203\243\343\203\274\343\202\270"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x02041564u, res);
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x267888cu, 0x0u);
        return;
    }
}

void helperStack_GuardianMiniBattle_02680664(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0xa8u) = 0x32u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2681ddcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10108498u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010847cu>("\345\267\246\350\205\225\343\203\225\343\202\247\343\202\244\343"
                               "\203\263\343\203\210\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2681e78u, 0x0u);
}

void helperStack_GuardianMiniBattle_02680720(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2681ddcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101084a8u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101084b8u>("\345\267\246\350\205\225\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2681e78u, 0x0u);
}

void helperStack_GuardianMiniBeamAttack_02684820(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2684b04u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10108d34u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x194u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10108d24u>("\343\203\223\343\203\274\343\203\240\346\272\226\345\202\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2684ba0u, 0x0u);
}

void helperStack_GuardianMiniBlownOff_026894fc(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0)) {
            const u32 mat_anims =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
            auto* res = botw::abi::call<void*>(0x0370e458u, mat_anims, 0u, 0u);
            virtualCall<void>(res, 0x4u, 2u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u, mat_anims, local_buf.ptr(), 1u, 0u, 1u, -1.0f,
                                  -1.0f);
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x10109750u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                static_cast<u32>(botw::global_at<be<u32>, 0x10109754u>());
            botw::abi::call<void>(
                0x03712cfcu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x0u, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x10109758u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x1010975cu>());
            botw::abi::call<void>(
                0x0370e720u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x1u, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        }
    }
}

void helperStack_GuardianMiniChangeWeapon_0268a3b8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0268a274u, self);
    botw::abi::call<void>(0x0268a320u, self);
    botw::abi::call<void>(0x0268a36cu, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x268b234u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10109aa0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10109aacu>(
            "\346\210\246\351\227\230\344\272\210\345\205\206\351\226\213\345\247\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x268b2d0u, 0x0u);
}

void helperStack_GuardianMiniGroggy_0268bd30(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0268bbe0u, self, (reinterpret_cast<u8*>(self) + 0x48u));
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(res);
    if (!(fieldAt<u8>(self, 0x45u) != 0)) {
        if (res != 0) {
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x48u))) == -1)) {
                if (param_b == 0) {
                    botw::abi::call<void>(0x0269b54cu,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
                    botw::abi::call<void>(
                        0x0294d96cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x10549dd0u,
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)), 0x0u, 0x0u, 0x0u, 0x0u);
                    fieldAt<u8>(self, 0x45u) = static_cast<u8>(0x1u);
                } else {
                    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) == 0)) {
                        if (!(static_cast<u32>(fieldAt<be<u32>>(
                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                                static_cast<u32>(botw::global_at<be<u32>, 0x1010a000u>());
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                                static_cast<u32>(botw::global_at<be<u32>, 0x1010a004u>());
                            const u32 res_2 = botw::abi::call<u32>(
                                0x0370f324u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                0x47u, 0x0u, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
                            if (res_2 != 0) {
                                botw::abi::call<void>(
                                    0x0269b54cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                    0x0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)));
                                botw::abi::call<void>(
                                    0x0294d96cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                    0x10549dd0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)),
                                    0x0u, 0x0u, 0x0u, 0x0u);
                                fieldAt<u8>(self, 0x45u) = static_cast<u8>(0x1u);
                            }
                        }
                    }
                }
            }
        }
    }
}

void helperStack_GuardianMiniNoWeaponSelect_0268e690(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u16>>(self, 0x3cu) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x3cu)) | 0x1u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x268ec54u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010a6d0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010a6dcu>("\343\202\242\343\202\244\343\202\271\343\203\241\343\203\274\343"
                               "\202\253\343\203\274\344\270\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x268ecf0u, 0x0u);
}

void helperStack_GuardianMiniRecognizeTarget_02694be0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2699820u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010b588u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010b594u>(
            "\347\252\201\351\200\262\345\211\215\343\202\277\343\203\274\343\203\263"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26998bcu, 0x0u);
}

void helperStack_GuardianMiniRecognizeTarget_0269830c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x1d0u));
    fieldAt<u8>(self, 0x1ccu) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x02693b34u, self);
    botw::abi::call<void>(0x02693d1cu, self);
    botw::abi::call<void>(0x0383f67cu, (reinterpret_cast<u8*>(self) + 0x1bcu));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2699820u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010b8e0u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010b8ecu>("\343\203\201\343\203\243\343\203\263\343\202\271"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26998bcu, 0x0u);
}

void helperStack_GuardianMiniTargetOnScalffold_0269e9e8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x269f1b0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c194u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010c184u>("\351\201\240\350\267\235\351\233\242\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x269f24cu, 0x0u);
}

void helperStack_GuardianMiniTargetOnScalffold_0269ea90(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x269f1b0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c1a8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010c1a0u>("\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x269f24cu, 0x0u);
}

void helperStack_GuardianMiniTransformSelect_026a0330(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xffffffffu;
    botw::abi::call<void>(0x02b32b50u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    botw::abi::call<void>(0x0269ff10u, self,
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu)));
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26a0518u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c568u;
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), res,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c574u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u)),
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c588u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu)),
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c59cu;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u)),
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010c560u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26a05b4u, 0x0u);
}

void helperStack_GuardianRoot_026a1cd8(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x02674f50u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    if (res != 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26a2c18u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010ca1cu;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x1010ca28u>("\351\237\263\345\217\215\345\277\234"), 0x0u);
        botw::abi::call<void>(0x02674e00u, self, 0x2u);
        botw::abi::call<void>(0x02674e3cu, self, 0x0u);
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26a2cb4u, 0x0u);
    }
}

void helperStack_GuardianRoot_026a1df8(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x02674ee8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    if (res != 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26a2c18u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010ca40u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x1010ca4cu>("\350\246\226\350\246\232\345\217\215\345\277\234"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x02674e00u, self, 0x4u);
        botw::abi::call<void>(0x02674e3cu, self, 0x0u);
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26a2cb4u, 0x0u);
    }
}

void helperStack_HeightSelectTwoAction_026a71a4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26a78d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010db20u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010db2cu>("\343\203\254\343\203\263\343\202\270\345\206\205"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26a796cu, 0x0u);
}

void helperStack_HeightSelectTwoAction_026a724c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26a78d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010db3cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1010db48u>("\343\203\254\343\203\263\343\202\270\345\244\226"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26a796cu, 0x0u);
}

void helperStack_HeightSelectTwoAction_026a890c(u32 self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0)) {
        const u32 result = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
        botw::abi::call<void>(0x03c6fe5cu, result, (self + 0x30u));
    }
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
}

u32 helperStack_HiddenOctarockFindPlayer_026ab86c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    return botw::abi::call<u32>(
        0x03191d34u, local_buf.ptr(),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
}

void helperStack_HiddenOctarockFindPlayer_026abd00(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x026abcd0u, self, 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26ac638u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010e51cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1010e528u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26ac6d4u, 0x0u);
}

void helperStack_HiddenOctarockNormal_026aca34(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
        botw::abi::call<void>(0x0344ba94u, res, local_buf.ptr());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x2u;
        botw::abi::call<void>(0x0344ba94u, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xau;
        botw::abi::call<void>(0x0344ba94u, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x9u;
        botw::abi::call<void>(0x0344ba94u, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    }
}

void helperStack_HiddenOctarockNormal_026adc44(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2acu)), 0x0u) == 0)) {
            botw::abi::call<void>(0x0344bac4u, res);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
            botw::abi::call<void>(0x0344baccu, res, local_buf.ptr());
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x2u;
            botw::abi::call<void>(0x0344baccu, res,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xau;
            botw::abi::call<void>(0x0344baccu, res,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x9u;
            botw::abi::call<void>(0x0344baccu, res,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0xcu;
            botw::abi::call<void>(0x0344baccu, res,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        }
    }
}

void helperStack_HiddenOctarockSearchTarget_026aecec(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x026aecccu, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26af274u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010ebc4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1010ebd0u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26af310u, 0x0u);
}

u32 helperStack_HorseRiddenByNPC_026c035c(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x0330b120u, local_buf.ptr(),
                             static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), param_b, param_c);
    return ((res ^ 0x1u) & 0xffu);
}

void helperStack_HorseRideChargeAttack_026c12c4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c1d7cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10110b3cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10110b34u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c1e18u, 0x0u);
}

void helperStack_HorseRideDamagedSelector_026c4604(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c4ec8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011148cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10111498u>("\346\224\273\346\222\203\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c4f64u, 0x0u);
}

void helperStack_HorseRideMoveTo_026c6594(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c6d50u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10111ca0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10111c98u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c6decu, 0x0u);
}

void helperStack_HorseRideRangeKeepMove_026c7434(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c7904u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10111e68u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10111e60u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c79a0u, 0x0u);
}

void helperStack_HorseRideShootingEnemyBattle_026c8304(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c8958u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10112228u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(fieldAt<be<u32>>(self, 0x90u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c89f4u, 0x0u);
}

void helperStack_HorseRideShootingEnemyBattle_026c83b0(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<be<u32>>(self, 0x8cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x90u) = static_cast<u16>(fieldAt<be<u16>>(self, 0x10u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c8958u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10112234u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10112240u>("\350\277\275\350\267\241\346\214\207\344\273\244"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c89f4u, 0x0u);
}

void helperStack_HorseRideShootingEnemyBattle_026c8474(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x8cu) = 0x1u;
    fieldAt<be<u32>>(self, 0x90u) = static_cast<u16>(fieldAt<be<u16>>(self, 0x10u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c8958u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10112250u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011225cu>("\346\270\233\351\200\237\346\214\207\344\273\244"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c89f4u, 0x0u);
}

void helperStack_HorseRideTurn_026c8f04(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c983cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101124d8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101124d0u>("\346\214\207\344\273\244"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c98d8u, 0x0u);
}

void helperStack_HorseRideTurn_026c9028(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c983cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101124ecu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101124e4u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c98d8u, 0x0u);
}

void helperStack_IAIAttack_026ca588(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26caa9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10112794u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101127a0u>("\351\247\206\343\201\221\345\257\204\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26cab38u, 0x0u);
}

void helperStack_IAIAttack_026ca63c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26caa9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101127b0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101127bcu>("\346\226\254\343\202\212\344\273\230\343\201\221"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26cab38u, 0x0u);
}

void helperStack_IceEnemyFeintBattle_026cbeb4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26cc1bcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10112b6cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10112b5cu>("\350\277\275\346\222\203\343\201\241\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26cc258u, 0x0u);
}

void helperStack_IceMakerBlock_026cc8d4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (param_b != 0) {
        auto* res = botw::abi::call<void*>(0x03490e80u, param_b);
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x102b3138u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            (static_cast<u32>(fieldAt<be<u32>>(res, 0x0u)) | 0x20000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
        botw::abi::call<void>(0x03490e78u, param_b, local_buf.ptr());
        botw::abi::call<void>(0x0333bcecu, local_buf.ptr(), 0x2u);
    }
}

void helperStack_IceMakerBlock_026ce6f0(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10112d08u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10112d0cu>());
        botw::abi::call<void>(
            0x0370e720u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x0u, 0x0u, local_buf.ptr());
    }
}

void helperStack_IncredibleAction_026d0704(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x101130c8u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x101130ccu>());
        const u32 res = botw::abi::call<u32>(
            0x0370f324u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x16u, 0x0u, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
        fieldAt<u8>(self, 0x50u) = static_cast<u8>((res ^ 0x1u));
    } else {
        botw::abi::call<void>(0x030ea2e0u, self);
        fieldAt<u8>(self, 0x50u) = static_cast<u8>(0x0u);
    }
}

void helperStack_InsectFairyRoot_026d2d04(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26d2e38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10113a68u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10113a74u>("\350\247\243\345\207\215\345\276\214"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x26d2ed4u, 0x0u);
}

void helperStack_InsectRoam_026d39a8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x026d3464u, self, (reinterpret_cast<u8*>(self) + 0x48u),
                          (reinterpret_cast<u8*>(self) + 0x3cu));
    if ((static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)) >
         0.0f)) {
        fieldAt<be<f32>>(self, 0x80u) = -1.0f;
        fieldAt<be<f32>>(self, 0x78u) =
            ((static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) /
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) +
             30.0f);
        fieldAt<be<f32>>(self, 0x7cu) =
            ((static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) /
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) +
             30.0f);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d3ec0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10113c78u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x48u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10113c84u>("\345\276\230\345\276\212\346\255\251\350\241\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d3f5cu, 0x0u);
}

void helperStack_InvincibleNearTargetBase_026d687c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d74dcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011460cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10114604u>("\351\200\232\345\270\270"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26d7578u, 0x0u);
}

void helperStack_JustAvoidFinishWait_026dccd0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26dd178u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10115820u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10115818u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26dd214u, 0x0u);
}

void helperStack_KeeseDieSelect_026df298(void* self) {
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
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)) + 0.150000006f);
    botw::abi::call<void>(0x02b70518u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
}

void helperStack_KeeseHangOnCeil_026df9dc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e0a68u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10116104u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101160fcu>("\351\231\215\344\270\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e0b04u, 0x0u);
}

void helperStack_KeeseNormal_026e1244(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(self, 0x2ecu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)) + 10.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(self, 0x2f4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<f32>>(self, 0x2f0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    botw::abi::call<void>(0x02b67b60u, static_cast<u32>(fieldAt<be<u32>>(self, 0x308u)),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0x0u,
                          0.0f);
}

void helperStack_KeeseNormal_026e1678(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x026e165cu, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e2588u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10116368u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10116360u>("\351\200\243\346\220\272"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e2624u, 0x0u);
}

void helperStack_KeeseRoam_026e2f80(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e3608u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101166e8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101166e0u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26e36a4u, 0x0u);
}

u32 helperStack_KokkoAngry_026e5f78(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x025596a4u, self);
    if (res == 0) {
        return 0x0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10116fa0u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10116f9cu>());
        const u32 res_2 = botw::abi::call<u32>(
            0x03712d8cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x0u, 0x0u, local_buf.ptr());
        if (res_2 == 0) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}

void helperStack_LandHumEnemyFindBait_026f5504(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26f5ef0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011954cu;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x40u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011953cu>("\347\226\221\344\274\274\351\244\214\347\231\272\350\246\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26f5f8cu, 0x0u);
}

void helperStack_LandHumEnemyFindPlayer_026f8238(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0xf8u));
    if (res != 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x26fa748u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101199f0u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              (reinterpret_cast<u8*>(self) + 0xf8u), local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x101199fcu>("\345\215\261\351\231\272\345\233\236\351\201\277"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x26fa7e4u, 0x0u);
    }
}

void helperStack_LandHumEnemyFindPlayer_026f83c8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<f32>>(self, 0x114u) = 15.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26fa748u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10119a1cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10119a28u>(
            "\345\257\276\350\261\241\345\243\201\343\201\244\343\201\213\343\201\276\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26fa7e4u, 0x0u);
}

void helperStack_LandHumEnemyFindPlayer_026f9c94(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26fa748u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10119c00u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10119c0cu>("\346\255\246\345\231\250\346\212\225\343\201\222"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26fa7e4u, 0x0u);
}

void helperStack_LandHumEnemyFindPlayer_026f9e08(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26fa748u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10119c1cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10119c28u>(
            "\345\257\276\350\261\241\350\246\213\345\274\265\343\202\212\345\217\260"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26fa7e4u, 0x0u);
}

u32 helperStack_LandHumEnemyNormal_026fb360(u32 self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1011a000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
    const u32 res = botw::abi::call<u32>(
        0x025c4e60u, self, 0x0u, local_buf.ptr(), static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u)),
        ((static_cast<u16>(fieldAt<be<u16>>(param_c, 0x8u)) >> 0x6u) & 0x1u));
    if (res == 0) {
        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
        return 0x0u;
    } else {
        botw::abi::call<void>(0x025c5248u, param_b, res);
        botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
        return 0x1u;
    }
}

void helperStack_Arrow_027028d0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xfu;
        botw::abi::call<void>(
            0x03487618u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        botw::abi::call<void>(
            0x03489294u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            0x0u);
        botw::abi::call<void>(
            0x0348c528u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            0x0u);
    }
}

void helperStack_LandHumEnemyThrowWeapon_027080a4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2708d9cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011abd4u;
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011abe4u>("\346\255\246\345\231\250\345\217\226\345\276\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2708e38u, 0x0u);
}

void helperStack_LandHumEnemyThrowWeapon_02709dac(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2711680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011ae58u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011ae64u>(
            "\346\255\246\345\231\250\346\213\276\343\201\204\345\276\205\343\201\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271171cu, 0x0u);
}

void helperStack_LandHumEnemyThrowWeapon_0270ce2c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0270ccc4u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2711680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011aeb4u;
    const u32 res =
        botw::abi::call<u32>(0x0294ef2cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011aeacu>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271171cu, 0x0u);
}

void helperStack_LandHumEnemyThrowWeapon_0270fb84(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2711680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011b110u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x8cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011b120u>("\346\255\246\345\231\250\347\231\272\350\246\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271171cu, 0x0u);
}

u32 helperStack_LandHumGourmandEnemyNormal_027123fc(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (param_b == 0) {
        return 0x0u;
    } else {
        const u32 res =
            botw::abi::call<u32>(0x027121a4u, self, (reinterpret_cast<u8*>(param_b) + 0x4u));
        if (res != 0) {
            return 0x0u;
        } else {
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                static_cast<f32>(fieldAt<be<f32>>(param_b, 0x58u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                static_cast<f32>(fieldAt<be<f32>>(param_b, 0x68u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                static_cast<f32>(fieldAt<be<f32>>(param_b, 0x78u));
            const u32 res_2 = botw::abi::call<u32>(0x027123d4u, self);
            const u32 res_3 =
                botw::abi::call<u32>(0x02b66eecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                     local_buf.ptr(), 0x0u, res_2);
            if (res_3 == 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

void helperStack_LandingChemicalBall_027146bc(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) == 0)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
        botw::abi::call<void>(0x03798c20u, static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)), 0x0u,
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0x0u, 0x0u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0x0u, 0x0u);
        fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    }
}

void helperStack_LastBossBeamAttackRoot_02717bec(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2719bd8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011c444u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011c43cu>("\347\205\247\346\272\226"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2719c74u, 0x0u);
}

void helperStack_LastBossDemoWarpMove_0271a180(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271a460u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011c7a4u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x1u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011c794u>("\343\203\257\343\203\274\343\203\227\346\266\210\345\244\261"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271a4fcu, 0x0u);
}

void helperStack_LastBossDemoWarpRoot_0271a9ec(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271afd0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011c9b0u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x1u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011c9c8u>("\343\203\257\343\203\274\343\203\227\345\211\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271b06cu, 0x0u);
}

void helperStack_LastBossNormalWarpRoot_0271c020(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271c930u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011cd3cu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u),
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011cd54u>(
            "\343\203\257\343\203\274\343\203\227\345\211\215\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x271c9ccu, 0x0u);
}

void helperStack_LastBossNormalWarpRoot_0271d73c(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x271e6a0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0271d688u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011d1ecu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1011d1f8u>("\346\260\227\344\273\230\343\201\217"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x271e73cu, 0x0u);
}

void helperStack_LastBossRoot_0271fd58(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0379864cu, param_b, local_buf.ptr());
    auto* res = botw::abi::call<void*>(0x02b62a40u);
    if (!((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)) +
           static_cast<f32>(botw::global_at<be<f32>, 0x10463270u>())) <
          static_cast<f32>(fieldAt<be<f32>>(res, 0x4u)))) {
        fieldAt<be<u32>>(param_b, 0xea4u) =
            (static_cast<u32>(fieldAt<be<u32>>(param_b, 0xea4u)) & 0xffffefffu);
        return;
    } else {
        fieldAt<be<u32>>(param_b, 0xea4u) =
            (static_cast<u32>(fieldAt<be<u32>>(param_b, 0xea4u)) | 0x1000u);
        return;
    }
}

void helperStack_LastBossRoot_02720e40(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2721820u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011d828u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011d834u>(
            "\343\202\270\343\203\243\343\203\263\343\203\227\346\226\254\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27218bcu, 0x0u);
}

void helperStack_LastBossSwordWhirlSlash_02726080(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2726660u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011e11cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011e114u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27266fcu, 0x0u);
}

void helperStack_LeaveFromTarget_0272b860(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x272bf94u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011ed40u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1011ed4cu>("\345\276\214\343\201\232\343\201\225\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x272c030u, 0x0u);
}

void helperStack_LeaveFromTarget_0272b908(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x272bf94u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011ed64u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011ed5cu>("\351\200\203\350\265\260"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x272c030u, 0x0u);
}

void helperStack_Lifted_0272ef20(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0272eef0u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x272f2f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011f6d8u;
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x50u), local_buf.ptr(), 0xau,
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011f6d0u>("\347\224\237\346\210\220"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x272f38cu, 0x0u);
}

void helperStack_LinkageEnemyNormal_02730004(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x28cu) =
        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28cu)) & 0xfffffff7u);
    botw::abi::call<void>(0x0272ffe8u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2730410u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011fa64u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1011fa5cu>("\351\200\243\346\220\272"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27304acu, 0x0u);
}

void helperStack_LOSFurthestHitPointFinder_02731a5c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2732078u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10120120u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x20u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10120118u>("\350\241\214\345\213\225A"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2732114u, 0x0u);
}

void helperStack_LumberjackFallenTree_02732934(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) == 0)
        return;
    if (param_b == 0) {
        botw::abi::call<void>(0x02afc640u, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)),
                              0x10549dd0u);
        botw::abi::call<void>(0x02afc668u, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)), 0x1u);
        fieldAt<u8>(self, 0x1b9u) = static_cast<u8>(0x0u);
        const u32 res = botw::abi::call<u32>(
            0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x80e91296u);
        if (res == 0) {
            botw::abi::call<void>(0x02afc04cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)));
            return;
        } else {
            botw::abi::call<void>(0x02afc0ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)));
            return;
        }
    } else {
        botw::abi::call<void>(0x02afc668u, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)), 0x0u);
        const f32 val_2 =
            botw::abi::call<f32>(0x02afc6d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
            (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x0u)) *
             (val_2 +
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x0u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            (static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x8u)) *
             (val_2 +
              static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x70u)), 0x8u))));
        botw::abi::call<void>(0x02afc640u, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)),
                              local_buf.ptr());
        fieldAt<u8>(self, 0x1b9u) = static_cast<u8>(0x1u);
        fieldAt<be<f32>>(self, 0x1b4u) = 0.0f;
        const u32 res_3 = botw::abi::call<u32>(
            0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x80e91296u);
        if (res_3 == 0) {
            botw::abi::call<void>(0x02afc04cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)));
            return;
        } else {
            botw::abi::call<void>(0x02afc0ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)));
            return;
        }
    }
}

void helperStack_LumberjackFallenTree_02736ed8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1012091cu,
                          0x2u, 0x0u);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
          0)) {
        botw::abi::call<void>(0x0382a0b4u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)));
    }
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    const u32 res = botw::abi::call<u32>(
        0x037988c4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), local_buf.ptr());
    if (res == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0)) {
            botw::abi::call<void>(
                0x034898ecu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                local_buf.ptr());
        }
    }
    botw::abi::call<void>(0x02b70518u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x1ccu)), local_buf.ptr());
    botw::abi::call<void>(0x0294ba9cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
}

void helperStack_LynelAttackThroughMove_0273aad4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0273a834u, self, (reinterpret_cast<u8*>(self) + 0x4cu));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273b790u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101211e0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101211ecu>("\351\200\232\343\202\212\351\201\216\343\201\216"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273b82cu, 0x0u);
}

void helperStack_LynelBackStepFromTarget_0273c01c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273c438u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10121400u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012140cu>(
            "\343\203\220\343\203\203\343\202\257\343\202\271\343\203\206\343\203\203\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273c4d4u, 0x0u);
}

void helperStack_LynelBackStepFromTarget_0273c0d0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273c438u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10121424u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10121430u>("\345\276\214\351\200\200\344\270\215\350\203\275"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273c4d4u, 0x0u);
}

void helperStack_LynelBackStepFromTarget_0273d540(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x70u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x70u)) + 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273ed04u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10121618u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10121624u>("\350\277\221\346\216\245\346\210\246\351\227\230"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273eda0u, 0x0u);
}

void helperStack_LynelBackStepFromTarget_0273e2bc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(self, 0x74u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x74u)) + 0x1u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u) =
        ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x6cu)), 0x0u)) &
          0xfffff03fu) |
         0x40u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273ed04u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101217a4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101217b0u;
    const u32 res_2 =
        botw::abi::call<u32>(0x0294eb44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101217bcu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101217ccu>("\346\226\254\343\202\212\346\212\234\343\201\221"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x273eda0u, 0x0u);
}

void helperStack_LynelChaseBattleMove_0273f2a4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2740028u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101219bcu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101219c8u>("\350\277\221\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27400c4u, 0x0u);
}

void helperStack_LynelChaseBattleMove_0273f354(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2740028u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101219dcu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101219d4u>("\350\277\275\350\267\241"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27400c4u, 0x0u);
}

void helperStack_LynelEscapeFromTarget_027426a0(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2742e98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10122140u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012214cu>("\351\200\203\350\265\260\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2742f34u, 0x0u);
}

void helperStack_LynelEscapeFromTarget_02742754(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2742e98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012215cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10122168u>("\351\200\203\350\265\260\344\270\215\350\203\275"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2742f34u, 0x0u);
}

void helperStack_LynelNavMoveNoStop_02744e3c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2745f00u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101227e8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101227e0u>("\347\233\264\351\200\262"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2745f9cu, 0x0u);
}

u32 helperStack_LynelNavMoveNoStop_02745000(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x220u));
    return botw::abi::call<u32>(0x02b6882cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                local_buf.ptr(), 0x0u, 0x1u, 0x0u, 5.0f);
}

void helperStack_LynelNavMoveNoStop_027450e0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2745f00u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10122800u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101227f8u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2745f9cu, 0x0u);
}

BOTW_EXPORT(0x025f3ef8, &helperStack_EnemyShootAttackExplosives_025f3ef8);
BOTW_EXPORT(0x025f7388, &helperStack_EnemySyncAttack_025f7388);
BOTW_EXPORT(0x025f7ce8, &helperStack_EnemyTargetAction_025f7ce8);
BOTW_EXPORT(0x025f7d90, &helperStack_EnemyTargetAction_025f7d90);
BOTW_EXPORT(0x025faf68, &helperStack_EnemyTimelineAI_025faf68);
BOTW_EXPORT(0x025fbbe8, &helperStack_EnemyTired_025fbbe8);
BOTW_EXPORT(0x025fbc90, &helperStack_EnemyTired_025fbc90);
BOTW_EXPORT(0x025fbd38, &helperStack_EnemyTired_025fbd38);
BOTW_EXPORT(0x02608d9c, &helperStack_EscapeOrWaitSelect_02608d9c);
BOTW_EXPORT(0x02608e50, &helperStack_EscapeOrWaitSelect_02608e50);
BOTW_EXPORT(0x0260b860, &helperStack_FirstSelect_0260b860);
BOTW_EXPORT(0x0260ebc0, &helperStack_FishRoot_0260ebc0);
BOTW_EXPORT(0x0260f350, &helperStack_FishRoot_0260f350);
BOTW_EXPORT(0x02616c1c, &helperStack_FlyingEnemyDistanceKeepMove_02616c1c);
BOTW_EXPORT(0x0261b124, &helperStack_FlyMoveToTarget_0261b124);
BOTW_EXPORT(0x0261b544, &helperStack_FlyMoveToTarget_0261b544);
BOTW_EXPORT(0x0261bd84, &helperStack_FlyMoveToTarget_0261bd84);
BOTW_EXPORT(0x0261e4a4, &helperStack_ForestGiantChanceWait_0261e4a4);
BOTW_EXPORT(0x026210b8, &helperStack_ForestGiantNormal_026210b8);
BOTW_EXPORT(0x02623778, &helperStack_ForestGiantRecognizeTarget_02623778);
BOTW_EXPORT(0x02623830, &helperStack_ForestGiantRecognizeTarget_02623830);
BOTW_EXPORT(0x02624440, &helperStack_ForestGiantRoam_02624440);
BOTW_EXPORT(0x02625b7c, &helperStack_ForestGiantRoot_02625b7c);
BOTW_EXPORT(0x02629d44, &helperStack_FriendCallAction_02629d44);
BOTW_EXPORT(0x0262c4c8, &helperStack_GanonApproachOnFloorRoot_0262c4c8);
BOTW_EXPORT(0x02631724, &helperStack_GanonBattleOnFloorRoot_02631724);
BOTW_EXPORT(0x02632b90, &helperStack_GanonBattleOnWallRoot_02632b90);
BOTW_EXPORT(0x02632d20, &helperStack_GanonBattleOnWallRoot_02632d20);
BOTW_EXPORT(0x02632dd8, &helperStack_GanonBattleOnWallRoot_02632dd8);
BOTW_EXPORT(0x0263b134, &helperStack_GanonBeastWait_0263b134);
BOTW_EXPORT(0x0263c190, &helperStack_GanonFarAttackRootOnWall_0263c190);
BOTW_EXPORT(0x0263c3f8, &helperStack_GanonFarAttackRootOnWall_0263c3f8);
BOTW_EXPORT(0x0263c698, &helperStack_GanonFarAttackRootOnWall_0263c698);
BOTW_EXPORT(0x0263c748, &helperStack_GanonFarAttackRootOnWall_0263c748);
BOTW_EXPORT(0x0264168c, &helperStack_GanonFlameBall_0264168c);
BOTW_EXPORT(0x02641c3c, &helperStack_GanonFlameBall_02641c3c);
BOTW_EXPORT(0x02642998, &helperStack_GanonNearAttackOnFloorRoot_02642998);
BOTW_EXPORT(0x02644118, &helperStack_GanonNormalRoot_02644118);
BOTW_EXPORT(0x02646688, &helperStack_GanonStateChangeRoot_02646688);
BOTW_EXPORT(0x0264b91c, &helperStack_GanonWeaponAttackOnFloor_0264b91c);
BOTW_EXPORT(0x0264f170, &helperStack_GerudoQueenBattle_0264f170);
BOTW_EXPORT(0x02653d0c, &helperStack_GiantEscapeFromDamageWater_02653d0c);
BOTW_EXPORT(0x02653dc0, &helperStack_GiantEscapeFromDamageWater_02653dc0);
BOTW_EXPORT(0x02654ae4, &helperStack_GiantNavMoveTarget_02654ae4);
BOTW_EXPORT(0x02654e2c, &helperStack_GiantNavMoveTarget_02654e2c);
BOTW_EXPORT(0x02654fbc, &helperStack_GiantNavMoveTarget_02654fbc);
BOTW_EXPORT(0x026568e0, &helperStack_GiantNavMoveWithFirstAction_026568e0);
BOTW_EXPORT(0x026574c4, &helperStack_GiantRoamSelect_026574c4);
BOTW_EXPORT(0x02657b40, &helperStack_GiantRoamSelect_02657b40);
BOTW_EXPORT(0x0265c390, &helperStack_GolemNoticeWorry_0265c390);
BOTW_EXPORT(0x0265c438, &helperStack_GolemNoticeWorry_0265c438);
BOTW_EXPORT(0x02661104, &helperStack_GolemRoot_02661104);
BOTW_EXPORT(0x02663618, &helperStack_GolemRootBase_02663618);
BOTW_EXPORT(0x026775e8, &helperStack_GuardianBeamAttack_026775e8);
BOTW_EXPORT(0x02680664, &helperStack_GuardianMiniBattle_02680664);
BOTW_EXPORT(0x02680720, &helperStack_GuardianMiniBattle_02680720);
BOTW_EXPORT(0x02684820, &helperStack_GuardianMiniBeamAttack_02684820);
BOTW_EXPORT(0x026894fc, &helperStack_GuardianMiniBlownOff_026894fc);
BOTW_EXPORT(0x0268a3b8, &helperStack_GuardianMiniChangeWeapon_0268a3b8);
BOTW_EXPORT(0x0268bd30, &helperStack_GuardianMiniGroggy_0268bd30);
BOTW_EXPORT(0x0268e690, &helperStack_GuardianMiniNoWeaponSelect_0268e690);
BOTW_EXPORT(0x02694be0, &helperStack_GuardianMiniRecognizeTarget_02694be0);
BOTW_EXPORT(0x0269830c, &helperStack_GuardianMiniRecognizeTarget_0269830c);
BOTW_EXPORT(0x0269e9e8, &helperStack_GuardianMiniTargetOnScalffold_0269e9e8);
BOTW_EXPORT(0x0269ea90, &helperStack_GuardianMiniTargetOnScalffold_0269ea90);
BOTW_EXPORT(0x026a0330, &helperStack_GuardianMiniTransformSelect_026a0330);
BOTW_EXPORT(0x026a1cd8, &helperStack_GuardianRoot_026a1cd8);
BOTW_EXPORT(0x026a1df8, &helperStack_GuardianRoot_026a1df8);
BOTW_EXPORT(0x026a71a4, &helperStack_HeightSelectTwoAction_026a71a4);
BOTW_EXPORT(0x026a724c, &helperStack_HeightSelectTwoAction_026a724c);
BOTW_EXPORT(0x026a890c, &helperStack_HeightSelectTwoAction_026a890c);
BOTW_EXPORT(0x026ab86c, &helperStack_HiddenOctarockFindPlayer_026ab86c);
BOTW_EXPORT(0x026abd00, &helperStack_HiddenOctarockFindPlayer_026abd00);
BOTW_EXPORT(0x026aca34, &helperStack_HiddenOctarockNormal_026aca34);
BOTW_EXPORT(0x026adc44, &helperStack_HiddenOctarockNormal_026adc44);
BOTW_EXPORT(0x026aecec, &helperStack_HiddenOctarockSearchTarget_026aecec);
BOTW_EXPORT(0x026c035c, &helperStack_HorseRiddenByNPC_026c035c);
BOTW_EXPORT(0x026c12c4, &helperStack_HorseRideChargeAttack_026c12c4);
BOTW_EXPORT(0x026c4604, &helperStack_HorseRideDamagedSelector_026c4604);
BOTW_EXPORT(0x026c6594, &helperStack_HorseRideMoveTo_026c6594);
BOTW_EXPORT(0x026c7434, &helperStack_HorseRideRangeKeepMove_026c7434);
BOTW_EXPORT(0x026c8304, &helperStack_HorseRideShootingEnemyBattle_026c8304);
BOTW_EXPORT(0x026c83b0, &helperStack_HorseRideShootingEnemyBattle_026c83b0);
BOTW_EXPORT(0x026c8474, &helperStack_HorseRideShootingEnemyBattle_026c8474);
BOTW_EXPORT(0x026c8f04, &helperStack_HorseRideTurn_026c8f04);
BOTW_EXPORT(0x026c9028, &helperStack_HorseRideTurn_026c9028);
BOTW_EXPORT(0x026ca588, &helperStack_IAIAttack_026ca588);
BOTW_EXPORT(0x026ca63c, &helperStack_IAIAttack_026ca63c);
BOTW_EXPORT(0x026cbeb4, &helperStack_IceEnemyFeintBattle_026cbeb4);
BOTW_EXPORT(0x026cc8d4, &helperStack_IceMakerBlock_026cc8d4);
BOTW_EXPORT(0x026ce6f0, &helperStack_IceMakerBlock_026ce6f0);
BOTW_EXPORT(0x026d0704, &helperStack_IncredibleAction_026d0704);
BOTW_EXPORT(0x026d2d04, &helperStack_InsectFairyRoot_026d2d04);
BOTW_EXPORT(0x026d39a8, &helperStack_InsectRoam_026d39a8);
BOTW_EXPORT(0x026d687c, &helperStack_InvincibleNearTargetBase_026d687c);
BOTW_EXPORT(0x026dccd0, &helperStack_JustAvoidFinishWait_026dccd0);
BOTW_EXPORT(0x026df298, &helperStack_KeeseDieSelect_026df298);
BOTW_EXPORT(0x026df9dc, &helperStack_KeeseHangOnCeil_026df9dc);
BOTW_EXPORT(0x026e1244, &helperStack_KeeseNormal_026e1244);
BOTW_EXPORT(0x026e1678, &helperStack_KeeseNormal_026e1678);
BOTW_EXPORT(0x026e2f80, &helperStack_KeeseRoam_026e2f80);
BOTW_EXPORT(0x026e5f78, &helperStack_KokkoAngry_026e5f78);
BOTW_EXPORT(0x026f5504, &helperStack_LandHumEnemyFindBait_026f5504);
BOTW_EXPORT(0x026f8238, &helperStack_LandHumEnemyFindPlayer_026f8238);
BOTW_EXPORT(0x026f83c8, &helperStack_LandHumEnemyFindPlayer_026f83c8);
BOTW_EXPORT(0x026f9c94, &helperStack_LandHumEnemyFindPlayer_026f9c94);
BOTW_EXPORT(0x026f9e08, &helperStack_LandHumEnemyFindPlayer_026f9e08);
BOTW_EXPORT(0x026fb360, &helperStack_LandHumEnemyNormal_026fb360);
BOTW_EXPORT(0x027028d0, &helperStack_Arrow_027028d0);
BOTW_EXPORT(0x027080a4, &helperStack_LandHumEnemyThrowWeapon_027080a4);
BOTW_EXPORT(0x02709dac, &helperStack_LandHumEnemyThrowWeapon_02709dac);
BOTW_EXPORT(0x0270ce2c, &helperStack_LandHumEnemyThrowWeapon_0270ce2c);
BOTW_EXPORT(0x0270fb84, &helperStack_LandHumEnemyThrowWeapon_0270fb84);
BOTW_EXPORT(0x027123fc, &helperStack_LandHumGourmandEnemyNormal_027123fc);
BOTW_EXPORT(0x027146bc, &helperStack_LandingChemicalBall_027146bc);
BOTW_EXPORT(0x02717bec, &helperStack_LastBossBeamAttackRoot_02717bec);
BOTW_EXPORT(0x0271a180, &helperStack_LastBossDemoWarpMove_0271a180);
BOTW_EXPORT(0x0271a9ec, &helperStack_LastBossDemoWarpRoot_0271a9ec);
BOTW_EXPORT(0x0271c020, &helperStack_LastBossNormalWarpRoot_0271c020);
BOTW_EXPORT(0x0271d73c, &helperStack_LastBossNormalWarpRoot_0271d73c);
BOTW_EXPORT(0x0271fd58, &helperStack_LastBossRoot_0271fd58);
BOTW_EXPORT(0x02720e40, &helperStack_LastBossRoot_02720e40);
BOTW_EXPORT(0x02726080, &helperStack_LastBossSwordWhirlSlash_02726080);
BOTW_EXPORT(0x0272b860, &helperStack_LeaveFromTarget_0272b860);
BOTW_EXPORT(0x0272b908, &helperStack_LeaveFromTarget_0272b908);
BOTW_EXPORT(0x0272ef20, &helperStack_Lifted_0272ef20);
BOTW_EXPORT(0x02730004, &helperStack_LinkageEnemyNormal_02730004);
BOTW_EXPORT(0x02731a5c, &helperStack_LOSFurthestHitPointFinder_02731a5c);
BOTW_EXPORT(0x02732934, &helperStack_LumberjackFallenTree_02732934);
BOTW_EXPORT(0x02736ed8, &helperStack_LumberjackFallenTree_02736ed8);
BOTW_EXPORT(0x0273aad4, &helperStack_LynelAttackThroughMove_0273aad4);
BOTW_EXPORT(0x0273c01c, &helperStack_LynelBackStepFromTarget_0273c01c);
BOTW_EXPORT(0x0273c0d0, &helperStack_LynelBackStepFromTarget_0273c0d0);
BOTW_EXPORT(0x0273d540, &helperStack_LynelBackStepFromTarget_0273d540);
BOTW_EXPORT(0x0273e2bc, &helperStack_LynelBackStepFromTarget_0273e2bc);
BOTW_EXPORT(0x0273f2a4, &helperStack_LynelChaseBattleMove_0273f2a4);
BOTW_EXPORT(0x0273f354, &helperStack_LynelChaseBattleMove_0273f354);
BOTW_EXPORT(0x027426a0, &helperStack_LynelEscapeFromTarget_027426a0);
BOTW_EXPORT(0x02742754, &helperStack_LynelEscapeFromTarget_02742754);
BOTW_EXPORT(0x02744e3c, &helperStack_LynelNavMoveNoStop_02744e3c);
BOTW_EXPORT(0x02745000, &helperStack_LynelNavMoveNoStop_02745000);
BOTW_EXPORT(0x027450e0, &helperStack_LynelNavMoveNoStop_027450e0);

} // namespace uking::ai
