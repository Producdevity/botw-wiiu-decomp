// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helperStack_ShootingEnemyFindPlayer_0289ea60(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289fcfcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    auto* res = botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10152800u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015280cu>(
            "\351\232\240\343\202\214\343\202\211\343\202\214\343\201\252\343\201\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289fd98u, 0x0u);
}

void helperStack_ShootingEnemyFindPlayer_0289ec20(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0xdcu));
    if (res != 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x289fcfcu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        botw::abi::call<void>(0x02b723d4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              (reinterpret_cast<u8*>(self) + 0xdcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10152820u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x1015282cu>("\345\215\261\351\231\272\345\233\236\351\201\277"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x289fd98u, 0x0u);
    }
}

void helperStack_SimpleASBridge_028a1fb8(void* self) {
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
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) == 0)) {
        botw::abi::call<void>(0x03486cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)),
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0x1u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x4u;
        botw::abi::call<void>(0x034878b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)),
                              local_buf.ptr());
        botw::abi::call<void>(0x03485e4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)));
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0)) {
        botw::abi::call<void>(0x03486cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)),
                              (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u), 0x1u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x24u;
        botw::abi::call<void>(0x034878b0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        botw::abi::call<void>(0x03485e4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
    }
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x28a26c8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10153330u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10153338u>("\347\235\200\345\274\276\345\211\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x28a2764u, 0x0u);
}

void helperStack_SiteBossApproachRoot_028a9c60(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28aa03cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10154734u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x1u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10154744u>("\345\255\220\346\251\237\347\231\272\345\260\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28aa0d8u, 0x0u);
}

void helperStack_SiteBossBowChildDeviceRoot_028ad7a4(void* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    fieldAt<be<u32>>(self, 0x40u) = 0x7u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x28af424u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
    const u32 res =
        botw::abi::call<u32>(0x028ad468u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10155130u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10155120u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x48u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10155124u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(self) + 0x48u), local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015513cu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(fieldAt<be<f32>>(self, 0x6cu)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015514cu>("\351\200\232\345\270\270\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x28af4c0u, 0x0u);
}

void helperStack_SiteBossLswordAttackRoot_028b6af0(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b8680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015616cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156158u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156160u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x10156178u>("\347\201\253\347\202\216\346\270\246"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28b871cu, 0x0u);
    } else {
        botw::abi::call<void>(0x030ea2e0u, self);
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28b871cu, 0x0u);
    }
}

void helperStack_SiteBossLswordAttackRoot_028b6c38(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b8680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156194u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101561a0u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10156184u>("\346\224\273\346\222\203\345\211\215\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b871cu, 0x0u);
}

void helperStack_SiteBossLswordAttackRoot_028b6f44(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b8680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101561c4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101561d0u>("\345\233\236\350\273\242\346\226\254\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x028b6d24u, self, 0x2u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b871cu, 0x0u);
}

void helperStack_SiteBossLswordAttackRoot_028b7004(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b8680u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101561e0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101561ecu>("\346\250\252\346\226\254\343\202\212"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x028b6d24u, self, 0x1u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28b871cu, 0x0u);
}

void helperStack_SiteBossLswordTornadoRoot_028bcba4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<f32>>(self, 0x60u) = -1.0f;
    fieldAt<be<f32>>(self, 0x58u) = 90.0f;
    fieldAt<be<f32>>(self, 0x5cu) = 90.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28bdf64u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156de8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156e18u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156df4u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156e24u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156ddcu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156e34u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10156e00u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10156dd4u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28be000u, 0x0u);
}

void helperStack_SiteBossReflectArrowRoot_028c42b0(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    virtualCall<void>(self, 0xcu, 40u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28c49f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    const u32 res =
        botw::abi::call<u32>(0x028c3f04u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    if (res == 0) {
        botw::abi::call<void>(0x028ccd7cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10157dc4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10157dacu;
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x0u,
                          local_buf.ptr(), 0xau, 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10157db8u;
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10157d9cu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0xb8u)), local_buf.ptr(),
                          0xffffffffu);
    const u32 res_2 = botw::abi::call<u32>(0x028cf104u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10157da4u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10157dd0u>("\345\274\276\347\231\272\345\260\204"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28c4a90u, 0x0u);
}

void helperStack_SiteBossSpearAttackRoot_028d0b2c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu))) < 0) {
        fieldAt<be<u32>>(self, 0x7cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 0xau);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28d2770u);
    } else {
        fieldAt<be<u32>>(self, 0x7cu) =
            (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 0xfffffff6u);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28d2770u);
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101593b8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101593c4u>("\346\247\215\346\212\225\343\201\222"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d280cu, 0x0u);
}

void helperStack_SiteBossSpearAttackRoot_028d0c9c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x80u) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d2770u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101593d4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101593e0u>("\347\234\237\344\270\213\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d280cu, 0x0u);
}

void helperStack_SiteBossSpearAttackRoot_028d0dd0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    fieldAt<be<u32>>(self, 0x7cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 0xau);
    fieldAt<be<u32>>(self, 0x80u) =
        (0u - static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d2770u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101593f0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101593fcu>("\343\201\252\343\201\216\346\211\225\343\201\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d280cu, 0x0u);
}

void helperStack_SiteBossSpearAttackRoot_028d12a8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<be<u32>>(self, 0x78u) = 0x0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x80u))) >= 0) {
        fieldAt<be<u32>>(self, 0x80u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x80u)) + 0xau);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28d2770u);
    } else {
        fieldAt<be<u32>>(self, 0x80u) = 0x0u;
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x28d2770u);
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015943cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10159434u>("\347\252\201\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d280cu, 0x0u);
}

void helperStack_SiteBossSpearLifeSelector_028d2e0c(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d37f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101597acu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015979cu>("\343\203\221\343\202\277\343\203\274\343\203\2630"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d388cu, 0x0u);
}

void helperStack_SiteBossSpearThrow_028d8e6c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                          0x34u, 0x28d9bf0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10159ee8u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    if (param_b == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10159f00u;
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x0u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0xau, 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x10159ef4u>("\346\212\225\343\201\222\343\202\213"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                              0x34u, 0x28d9c8cu, 0x0u);
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10159f00u;
        botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(self) + 0x38u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xau, 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x10159ef4u>("\346\212\225\343\201\222\343\202\213"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                              0x34u, 0x28d9c8cu, 0x0u);
    }
}

void helperStack_SiteBossSwordApproachRoot_028de3e8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u16>>(self, 0x90u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x90u)) | 0x20u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015a7b8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015a7c4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x84u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1015a7b0u>("\351\200\200\351\201\277"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0d34u, 0x0u);
}

void helperStack_SiteBossSwordApproachRoot_028dedc0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u16>>(self, 0x90u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x90u)) & 0xff7bu));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015a8ccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1015a8d8u>("\347\233\276\345\233\236\345\276\251"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0d34u, 0x0u);
}

void helperStack_SiteBossSwordApproachRoot_028def54(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015a8e4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015a8fcu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1015a8f0u>("\347\233\276\347\252\201\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e0d34u, 0x0u);
}

void helperStack_SiteBossSwordApproachRoot_028df040(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x028dddacu, self, local_buf.ptr());
    fieldAt<be<u16>>(self, 0x90u) =
        static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x90u)) | 0x3u));
    botw::abi::call<void>(0x028def54u, self, local_buf.ptr(), 0x1u);
}

void helperStack_SiteBossThrowIceRoot_028e5b3c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e6b18u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015b7b0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015b7a0u>("\347\231\272\345\260\204\345\276\214\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28e6bb4u, 0x0u);
}

void helperStack_StalEnemyChasePart_028ebbb0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28eca14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cae8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015caf4u>("\343\203\221\343\203\274\343\203\204\343\201\214\343\202\250\343"
                               "\203\252\343\202\242\345\244\226"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ecab0u, 0x0u);
}

void helperStack_StalEnemyChasePart_028ebc58(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28eca14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cb10u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cb1cu>("\346\214\201\343\201\237\343\202\214\343\203\221\343\203\274\343"
                               "\203\204\350\277\275\350\267\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ecab0u, 0x0u);
}

void helperStack_StalEnemyChasePart_028ebd00(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28eca14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cb38u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cb44u>(
            "\351\200\232\345\270\270\343\203\221\343\203\274\343\203\204\350\277\275\350\267\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ecab0u, 0x0u);
}

void helperStack_StalEnemyChasePart_028ebe28(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28eca14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cb5cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cb68u>(
            "\343\203\227\343\203\254\343\202\244\343\203\244\346\214\201\343\201\237\343\202\214"
            "\343\203\221\343\203\274\343\203\204\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ecab0u, 0x0u);
}

void helperStack_StalEnemyChasePart_028ebed0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28eca14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cb90u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cb9cu>("\346\214\201\343\201\237\343\202\214\343\203\221\343\203\274\343"
                               "\203\204\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ecab0u, 0x0u);
}

void helperStack_StalEnemyChasePart_028ebf78(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28eca14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cbb8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cbc4u>(
            "\351\200\232\345\270\270\343\203\221\343\203\274\343\203\204\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ecab0u, 0x0u);
}

void helperStack_StalEnemyGrabShootOwnPart_028ed5d4(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ede54u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cf48u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cf54u>("\345\267\246\350\205\225\346\216\264\343\201\277"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28edef0u, 0x0u);
}

void helperStack_StalEnemyGrabShootOwnPart_028ed688(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ede54u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cf64u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cf70u>("\343\202\242\343\202\264\346\216\264\343\201\277"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28edef0u, 0x0u);
}

void helperStack_StalEnemyGrabShootOwnPart_028ed73c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ede54u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cf80u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015cf8cu>("\350\202\213\351\252\250\346\216\264\343\201\277"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28edef0u, 0x0u);
}

void helperStack_StalEnemyGrabShootOwnPart_028ed8a8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ede54u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015cf9cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1015cfa8u>("\346\212\225\343\201\222\343\202\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28edef0u, 0x0u);
}

void helperStack_StalEnemyNoHeadWait_028ee4b0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ef3b4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015d124u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1015d130u>("\346\264\273\345\213\225\350\200\205\346\234\211"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ef450u, 0x0u);
}

u32 helperStack_StalEnemySleep_028f6340(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)) == 0) {
        return 0x0u;
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                 0x1cu)) +
             0xfffffffeu) <= 0x3u) {
            return 0x1u;
        } else {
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
            const u32 res = botw::abi::call<u32>(
                0x03191d34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 1.0f);
            if (res != 0) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}

void helperStack_StalGiantEnemyRoot_028f82c0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x2u;
        botw::abi::call<void>(0x0344ba94u, res, local_buf.ptr());
    }
}

void helperStack_SubsAngleSelect_02905b28(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2906188u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101607d4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101607e0u>("\350\247\222\345\272\246\345\267\256\345\244\247"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2906224u, 0x0u);
}

void helperStack_SubsAngleSelect_02905bd0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2906188u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101607f0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101607fcu>("\350\247\222\345\272\246\345\267\256\345\260\217"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2906224u, 0x0u);
}

void helperStack_SwarmBattle_0290a874(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x290b694u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10161634u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10161640u>("\346\210\246\351\227\230\346\272\226\345\202\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x290b730u, 0x0u);
}

void helperStack_SwarmBattle_0290a980(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x290b694u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10161650u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1016165cu>("\346\210\246\351\227\230\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x290b730u, 0x0u);
}

u32 helperStack_SwarmBattle_0290ae90(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    const u32 res =
        botw::abi::call<u32>(0x0294e9e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 = botw::abi::call<u32>(0x02b676c4u, local_buf.ptr(), res, 0x0u,
                                           static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u,
                                           0x0u, 0x0u, 0.0f);
    return ((res_2 ^ 0x1u) & 0xffu);
}

void helperStack_SwarmRangeKeepCircleMove_0290cb30(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x290d28cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10161a90u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x38u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10161a88u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x290d328u, 0x0u);
}

void helperStack_SwimEnemyFindPlayer_0290ffac(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2910588u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016236cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10162378u>(
            "\345\257\276\350\261\241\350\246\213\345\274\265\343\202\212\345\217\260"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2910624u, 0x0u);
}

void helperStack_SwimEnemyFindPlayer_0291005c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<f32>>(self, 0xd4u) = 15.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2910588u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016238cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10162398u>(
            "\345\257\276\350\261\241\345\243\201\343\201\244\343\201\213\343\201\276\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2910624u, 0x0u);
}

void helperStack_SwimEnemyRoam_02911c44(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(self, 0x48u) = 0.0f;
    botw::abi::call<void>(0x03c6fe5cu, (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x1f8u),
                          (reinterpret_cast<u8*>(self) + 0x4cu));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x29124c8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x029117b4u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10162964u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016295cu>("\345\276\230\345\276\212"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2912564u, 0x0u);
}

void helperStack_TargetAttackAttitudeTgtSelect_0291b800(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0291af8cu, self, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291ba0cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10164f2cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10164f24u>("\351\200\232\345\270\270"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291baa8u, 0x0u);
}

void helperStack_TargetAttackAttitudeTgtSelect_0291b8b0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0291af8cu, self, 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291ba0cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10164f38u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10164f44u>("\345\257\276\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291baa8u, 0x0u);
}

void helperStack_TargetBaitTypeSelect_0291c7d8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291cca0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10165254u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016524cu>("\346\222\203\347\240\264"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291cd3cu, 0x0u);
}

void helperStack_TargetBaitTypeSelect_0291c888(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291cca0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10165260u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1016526cu>("\346\234\252\346\222\203\347\240\264"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291cd3cu, 0x0u);
}

void helperStack_TargetBeatGetDrop_0291d55c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x24u),
                          (reinterpret_cast<u8*>(self) + 0x30u));
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291da68u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10165414u;
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x24u), local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10165420u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1016542cu>(
            "\343\203\211\343\203\255\343\203\203\343\203\227\345\217\226\345\276\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x291db04u, 0x0u);
}

f32 helperStack_TargetDirLRSelect_0291f91c(void* self) {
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
    return botw::abi::call<f32>(0x03c6fcc8u, reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu,
                                static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
}

void helperStack_TargetPickedItem_0292942c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29295c0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10167dd0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x88u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10167dc8u>("\351\200\232\345\270\270"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x292965cu, 0x0u);
}

void helperStack_TargetPosDirLRSelect_0292aafc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x292b234u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101683c4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101683bcu>("\345\217\263\345\201\264"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x292b2d0u, 0x0u);
}

void helperStack_TargetPosDirLRSelect_0292aba4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x292b234u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101683d8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101683d0u>("\345\267\246\345\201\264"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x292b2d0u, 0x0u);
}

void helperStack_TargetStateSelect_02931818(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931df8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101695fcu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10169608u>("\345\257\276\350\261\241\346\263\263\343\201\216"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931e94u, 0x0u);
}

void helperStack_TargetStateSelect_029318c8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931df8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10169618u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10169624u>("\345\257\276\350\261\241\351\250\216\344\271\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931e94u, 0x0u);
}

void helperStack_TargetStateSelect_02931978(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931df8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10169634u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10169640u>("\345\257\276\350\261\241\351\200\232\345\270\270"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931e94u, 0x0u);
}

void helperStack_TimidityEnemyDrawback_02936184(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2936db4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016aa44u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016aa3cu>("\351\200\203\350\265\260"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2936e50u, 0x0u);
}

void helperStack_TimidityEnemyDrawback_0293622c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2936db4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016aa58u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016aa50u>("\347\231\272\347\213\202"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2936e50u, 0x0u);
}

void helperStack_TimidityEnemyDrawback_029362d4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2936db4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016aa6cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016aa64u>("\350\255\246\346\210\222"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2936e50u, 0x0u);
}

void helperStack_TurnForLookingAround_0294472c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2944cfcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016c5a0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016c598u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2944d98u, 0x0u);
}

void helperStack_TurnForLookingAround_029448bc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02944694u, self, local_buf.ptr(), 0.0f);
    botw::abi::call<void>(0x0294472cu, self, local_buf.ptr());
    fieldAt<be<u32>>(self, 0x24u) = 0x2u;
}

void helperStack_TurnForLookingAround_02944908(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(
        0x02944694u, self, local_buf.ptr(),
        (-static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
    botw::abi::call<void>(0x0294472cu, self, local_buf.ptr());
    fieldAt<be<u32>>(self, 0x24u) = 0x3u;
}

void helperStack_TurnForLookingAround_02944958(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02944694u, self, local_buf.ptr(), 0.0f);
    botw::abi::call<void>(0x0294472cu, self, local_buf.ptr());
    fieldAt<be<u32>>(self, 0x24u) = 0x4u;
}

void helperStack_TurnPreAction_02945058(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2945774u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016c720u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1016c72cu>("\343\202\277\343\203\274\343\203\263"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2945810u, 0x0u);
}

void helperStack_TurnPreAction_02945100(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2945774u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016c740u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016c738u>("\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2945810u, 0x0u);
}

void helperStack_UnarmedEnemyNoiseTarget_02946940(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x294a438u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016cb40u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x80u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016cb38u>("\351\250\222\343\201\220"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x294a4d4u, 0x0u);
}

void helperStack_UnarmedEnemyNoiseTarget_02947ed8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x294a438u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016cb58u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x80u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016cb50u>("\345\276\214\351\200\200"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x294a4d4u, 0x0u);
}

void helperStack_ViewChaseSound_0295c8bc(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x295d504u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>()));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    botw::abi::call<void>(0x02b67150u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 10.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1016de24u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016de1cu>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x295d5a0u, 0x0u);
}

void helperStack_ViewChaseSound_0295c9dc(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x295d504u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>()));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    botw::abi::call<void>(0x02b67150u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 10.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1016de30u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1016de3cu>("\347\233\264\347\267\232\350\277\275\350\267\241"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x295d5a0u, 0x0u);
}

void helperStack_ViewChaseSound_0295cafc(void* self) {
    botw::GuestLocal<LocalStorage<0x6b4u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x295d504u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>()));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        (-static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>()));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    botw::abi::call<void>(0x02b67150u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 10.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1016de54u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016de4cu>("\350\277\275\350\267\241"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x295d5a0u, 0x0u);
}

u32 helperStack_ViewfrustumCheckTagRoot_0295db88(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    return botw::abi::call<u32>(
        0x03191d34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x274u)));
}

void helperStack_ViewMove_0295e970(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x295ef38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016e214u;
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016e20cu>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x295efd4u, 0x0u);
}

void helperStack_ViewMove_0295ea38(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x295ef38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016e228u;
    const u32 res = virtualCall<u32>(self, 0xcu, 33u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016e220u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x295efd4u, 0x0u);
}

void helperStack_WaitForTargetClose_02965470(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2965c64u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016f2fcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1016f2ecu>("\350\277\221\343\201\245\343\201\215\345\217\215\345\277\234"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2965d00u, 0x0u);
}

void helperStack_WaitForTargetClose_02965518(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2965c64u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016f310u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016f308u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2965d00u, 0x0u);
}

void helperStack_WaitNearTarget_02966498(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2966c40u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016f500u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1016f50cu>("\350\277\221\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2966cdcu, 0x0u);
}

void helperStack_WaitNearTarget_02966540(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2966c40u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016f520u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016f518u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2966cdcu, 0x0u);
}

void helperStack_WaitNearTargetAwarenessRange_029675f4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2968278u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016f7bcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016f7b4u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2968314u, 0x0u);
}

void helperStack_WaitNearTargetAwarenessRange_0296769c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2968278u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016f7c8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1016f7d4u>("\350\277\221\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2968314u, 0x0u);
}

void helperStack_WeakStateSelecter_0296fbf8(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2970580u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10170ea0u;
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10170e94u>("\347\233\276\346\213\276\343\201\204"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x297061cu, 0x0u);
}

void helperStack_WeakStateSelecter_0296fcac(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2970580u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10170eb0u;
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10170ec0u>("\346\255\246\345\231\250\346\213\276\343\201\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x297061cu, 0x0u);
}

void helperStack_WillBallOperated_02977348(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x1000000u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x029771fcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1017280cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10172804u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WillBallOperated_0297740c(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x029771fcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172820u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1017282cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x94u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10172818u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WillBallOperated_029774fc(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x029771fcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172840u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172838u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x88u), local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1017284cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(self) + 0x94u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10172858u>("\346\224\276\347\211\251\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WillBallOperated_02977610(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x029771fcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172868u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10172874u>("\350\220\275\344\270\213\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WillBallOperated_029776d4(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x029771fcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172894u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10172884u>("\346\204\217\350\255\230\351\200\224\345\210\207\343\202\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WillBallOperated_029777b8(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x029771fcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101728b8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101728a8u;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0xa8u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101728b0u>("\344\272\210\345\205\206"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WillBallOperated_029778a8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101728c4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101728d0u>("\343\203\257\343\203\274\343\203\227"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WillBallOperated_02977960(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2979270u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101728dcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101728e8u>("\346\214\201\343\201\241\344\270\212\343\201\222"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x297930cu, 0x0u);
}

void helperStack_WindBoxPlace_0297be28(u32 self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x297bee8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x680u) = 0x0u;
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10172fccu>("\351\242\250\345\210\266\345\276\241"), 0x0u);
    botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x297bf84u, 0x0u);
}

void helperStack_WizzrobeCombat_029813b4(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x319u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29834f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10173d28u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10173d34u>("\346\255\246\345\231\250\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2983590u, 0x0u);
}

void helperStack_WizzrobeCombat_029817d0(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x29834f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    const u32 res = botw::abi::call<u32>(0x02981470u, self);
    fieldAt<be<u32>>(self, 0x30cu) = res;
    botw::abi::call<void>(0x02981710u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10173d68u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10173d58u;
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10173d60u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2983590u, 0x0u);
}

void helperStack_WizzrobeCombat_02981b3c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29834f4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10173d7cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10173d88u>("\345\244\251\345\200\231\351\255\224\346\263\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2983590u, 0x0u);
}

u32 helperStack_WizzrobeCombat_02981f20(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0xb8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xfu;
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x0u,
                          local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x2u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x6u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x8u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x9u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0xau;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    botw::abi::call<void>(0x034c9df4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), param_b,
                          param_c);
    fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = 0x0u;
    const u32 res =
        botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x0u);
    if (res == 0) {
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x2u);
        return 0x0u;
    } else {
        if (static_cast<s32>(
                (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u)) & 0x3fu)) == 8) {
            botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  0x2u);
            return 0x0u;
        } else {
            if (static_cast<s32>(
                    (static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u)) & 0x3fu)) == 12) {
                botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                      0x2u);
                return 0x0u;
            } else {
                botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                      0x2u);
                return 0x1u;
            }
        }
    }
}

u32 helperStack_WizzrobeCombatMove_02983e08(void* self, u32 param_b, u32 param_c, u32 param_d) {
    botw::GuestLocal<LocalStorage<0xb4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xfu;
    const u32 res =
        botw::abi::call<u32>(0x02b6768cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), res,
                          local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x8u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xau;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x2u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x0u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0xcu;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    if (!((((fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u) >> 0x1u) & 0x1u) ^
           0x1u) == 0)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x6u;
        botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    }
    botw::abi::call<void>(0x034c9df4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), param_b,
                          param_c);
    fieldAt<be<u32>>(local_buf.ptr(), 0x70u) = 0x0u;
    const u32 res_2 =
        botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x0u);
    if (res_2 == 0) {
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x2u);
        return 0x0u;
    } else {
        if (param_d != 0) {
            botw::abi::call<void>(0x034c9f68u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  param_d);
        }
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x2u);
        return 0x1u;
    }
}

void helperStack_WizzrobeCombatMove_02984e58(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2985908u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101740d0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101740dcu>("\347\217\276\343\202\214\343\202\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29859a4u, 0x0u);
}

u32 helperStack_WizzrobeRoam_02986f6c(void* self, u32 param_b, u32 param_c, u32 param_d) {
    botw::GuestLocal<LocalStorage<0xb4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xfu;
    const u32 res =
        botw::abi::call<u32>(0x02b6768cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), res,
                          local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x8u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xau;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x2u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x0u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0xcu;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x034c9df4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), param_b,
                          param_c);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6cu) = 0x0u;
    const u32 res_2 =
        botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x0u);
    if (res_2 == 0) {
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x2u);
        return 0x0u;
    } else {
        if (param_d != 0) {
            botw::abi::call<void>(0x034c9f68u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                  param_d);
        }
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x2u);
        return 0x1u;
    }
}

void helperStack_WizzrobeRoam_029875f0(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(self, 0x4cu) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) + 0x1u);
    botw::abi::call<void>(0x029870acu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2987d28u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1017455cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10174554u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2987dc4u, 0x0u);
}

void helperStack_WizzrobeWeatherMagic_029897f4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298a41cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174aecu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10174ae4u>("\347\231\272\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298a4b8u, 0x0u);
}

void helperStack_WolfLinkAmiibo_0298b834(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298c098u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10174db0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10174dbcu>("\343\203\257\343\203\274\343\203\227"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298c134u, 0x0u);
}

u32 helperStack_WolfLinkBattleRoot_0298ca64(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x3u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
    return botw::abi::call<u32>(
        0x024b8998u, static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)), 0x539u, local_buf.ptr(),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
}

void helperStack_WolfLinkBattleRoot_0298caac(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x6u;
    botw::abi::call<void>(0x024b7c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)),
                          local_buf.ptr());
}

void helperStack_WolfLinkBattleRoot_0298cadc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298e864u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10175010u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10175000u>("\343\203\200\343\203\241\343\203\274\343\202\270\345\276\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298e900u, 0x0u);
}

void helperStack_WolfLinkBattleRoot_0298cb8c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298e864u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1017501cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10175028u>("\346\210\246\351\227\230\346\272\226\345\202\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298e900u, 0x0u);
}

void helperStack_WolfLinkBattleRoot_0298e0f0(u32 self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x298e864u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x680u) = 0x0u;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101750b0u>(
            "\346\210\246\351\227\230\346\224\273\346\222\203\345\257\276\345\234\260"),
        0x0u);
    botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x298e900u, 0x0u);
}

void helperStack_WolfLinkBattleRoot_0298e1c4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298e864u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101750c4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)) + 0x850u),
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101750d0u>("\346\210\246\351\227\230\346\224\273\346\222\203\343\201\247\343"
                               "\201\215\343\201\252\343\201\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x298e900u, 0x0u);
}

void helperStack_WolfLinkChainAttack_0298ee34(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2990934u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10175314u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10175320u>("\346\224\273\346\222\203\345\211\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29909d0u, 0x0u);
}

void helperStack_WolfLinkChainAttack_0298efec(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2990934u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1017533cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1017532cu>("\350\267\235\351\233\242\343\202\222\347\270\256\343\202\200"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29909d0u, 0x0u);
}

void helperStack_WolfLinkChainAttack_0298f2c0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2990934u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10175380u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10175378u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29909d0u, 0x0u);
}

u32 helperStack_WolfLinkNormalRoot_029952c4(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x3u;
    return botw::abi::call<u32>(
        0x024b8998u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)), 0x539u, local_buf.ptr(),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0xccu)));
}

u32 helperStack_WolfLinkNormalRoot_0299530c(void* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x9u;
    const u32 res = botw::abi::call<u32>(0x02994ee8u, self, local_buf.ptr());
    if (res != 0) {
        return 0x0u;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x11cu))) != 10) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}

u32 helperStack_WolfLinkNormalRoot_02995374(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x3u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
    return botw::abi::call<u32>(
        0x024b8998u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)), 0x0u, local_buf.ptr(),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0xecu)));
}

u32 helperStack_WolfLinkNormalRoot_02995c24(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    if (param_b != 0) {
        botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a4c4u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176034u;
        botw::abi::call<void>(
            0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
            0xffffffffu,
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0xccu)));
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1017602cu>("\346\210\246\351\227\230"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a560u, 0x0u);
        return 0x1u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) == 0) {
            return 0x0u;
        } else {
            const u32 res = botw::abi::call<u32>(
                0x0378da88u, (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) + 0x844u));
            if (res == 0) {
                return 0x0u;
            } else {
                const u32 res_2 = botw::abi::call<u32>(
                    0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_2 == 0) {
                    return 0x0u;
                } else {
                    const u32 res_3 = botw::abi::call<u32>(0x0378da88u, res_2);
                    if (res_3 != 0) {
                        botw::abi::call<void>(0x0339bd70u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        botw::abi::call<void>(0x0420cbd8u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0x20u, 0x34u, 0x299a4c4u);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176034u;
                        botw::abi::call<void>(
                            0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                            local_buf.ptr(), 0xffffffffu,
                            static_cast<f32>(
                                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0xccu)));
                        botw::abi::call<void>(0x037b8284u, self,
                                              rodataStr<0x1017602cu>("\346\210\246\351\227\230"),
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        botw::abi::call<void>(0x0420cd64u,
                                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                              0x20u, 0x34u, 0x299a560u, 0x0u);
                        return 0x1u;
                    } else {
                        return 0x0u;
                    }
                }
            }
        }
    }
}

u32 helperStack_WolfLinkNormalRoot_02995fd0(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299a4c4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176068u;
    const u32 res = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10176074u>(
            "\350\277\275\345\276\223\343\203\252\343\203\210\343\203\251\343\202\244"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299a560u, 0x0u);
    return 0x1u;
}

u32 helperStack_WolfLinkNormalRoot_02996080(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) == 0) {
        return 0x0u;
    } else {
        const u32 res = botw::abi::call<u32>(
            0x0378da88u, (static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)) + 0x844u));
        if (res == 0) {
            return 0x0u;
        } else {
            const u32 res_2 =
                botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (res_2 == 0) {
                return 0x0u;
            } else {
                const u32 res_3 = botw::abi::call<u32>(0x0378da88u, res_2);
                if (res_3 != 0) {
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                                          0x34u, 0x299a4c4u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176090u;
                    botw::abi::call<void>(0x030ec8d0u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                                          local_buf.ptr(), 0xffffffffu);
                    botw::abi::call<void>(0x037b8284u, self,
                                          rodataStr<0x10176088u>("\345\233\236\345\276\251"),
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                                          0x34u, 0x299a560u, 0x0u);
                    return 0x1u;
                } else {
                    return 0x0u;
                }
            }
        }
    }
}

u32 helperStack_WolfLinkNormalRoot_02996420(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_2 = botw::abi::call<u32>(0x0378da88u, res);
    if (res_2 == 0) {
        return 0x0u;
    } else {
        const u32 res_3 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        if (res_3 == 0) {
            return 0x0u;
        } else {
            fieldAt<u8>(self, 0x12cu) = static_cast<u8>(0x0u);
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                  0x20u, 0x34u, 0x299a4c4u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0x0u;
            const u32 res_4 = botw::abi::call<u32>(
                0x02eaa2a4u, static_cast<u32>(botw::global_at<be<u32>, 0x104698f8u>()));
            if (static_cast<s32>(res_4) != 1) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101760f8u;
                botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101760d4u;
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101760f8u;
                botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                      0x1u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                      0xffffffffu);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101760d4u;
            }
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                  (reinterpret_cast<u8*>(self) + 0xecu), local_buf.ptr(),
                                  0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101760c8u;
            botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                  res, local_buf.ptr(), 0xffffffffu);
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x101760e0u>("\343\202\267\343\203\274\343\202\257\343\202\273\343\203"
                                       "\263\343\202\265\343\203\274"),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                                  0x20u, 0x34u, 0x299a560u, 0x0u);
            return 0x1u;
        }
    }
}

u32 helperStack_WolfLinkNormalRoot_029965bc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_2 = botw::abi::call<u32>(0x0378da88u, res);
    if (res_2 == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a4c4u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176108u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10176114u>("\345\276\205\346\251\237\345\221\275\344\273\244"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a560u, 0x0u);
        return 0x1u;
    }
}

u32 helperStack_WolfLinkNormalRoot_029966d8(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_2 = botw::abi::call<u32>(0x0378da88u, res);
    if (res_2 == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a4c4u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1017612cu;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10176138u>("\345\276\205\346\251\237\345\221\275\344\273\244"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a560u, 0x0u);
        return 0x1u;
    }
}

u32 helperStack_WolfLinkNormalRoot_029967bc(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_2 = botw::abi::call<u32>(0x0378da88u, res);
    if (res_2 == 0) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a4c4u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176148u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10176154u>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274"
                                   "\343\203\221\343\202\271\345\276\205\346\251\237"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x299a560u, 0x0u);
        return 0x1u;
    }
}

void helperStack_WolfLinkNormalRoot_02996f58(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
    botw::abi::call<void>(0x024b7c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                          local_buf.ptr());
}

void helperStack_WolfLinkNormalRoot_02996f88(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
    botw::abi::call<void>(0x024b7c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                          local_buf.ptr());
}

void helperStack_WolfLinkNormalRoot_02996fb8(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x0u;
    botw::abi::call<void>(0x024b7c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                          local_buf.ptr());
}

void helperStack_WolfLinkNormalRoot_02997508(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x2u;
    botw::abi::call<void>(0x024b7c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                          local_buf.ptr());
}

u32 helperStack_WolfLinkNormalRoot_02998464(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x4u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x3u;
    return botw::abi::call<u32>(
        0x024b8998u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)), 0x0u, local_buf.ptr(),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0xdcu)));
}

void helperStack_WolfLinkNormalRoot_029984ac(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x4u;
    botw::abi::call<void>(0x024b7c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)),
                          local_buf.ptr());
}

void helperStack_WolfLinkRoot_0299c64c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x299cf34u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10176850u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1017685cu>("\351\200\232\345\270\270\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x299cfd0u, 0x0u);
}

void helperStack_WolfLinkRushAttack_0299d630(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299df18u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176aacu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x40u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10176aa4u>("\347\252\201\351\200\262"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299dfb4u, 0x0u);
}

void helperStack_WolfLinkSeqAttack_0299e5d8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299f914u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176cccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) + 0x850u),
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10176cd8u>("\346\224\273\346\222\203\345\211\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299f9b0u, 0x0u);
}

void helperStack_WolfLinkSeqAttack_0299e834(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299f914u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10176ce4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) + 0x850u),
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10176cf0u>(
            "\350\267\235\351\233\242\343\202\222\347\270\256\343\202\201\343\202\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x299f9b0u, 0x0u);
}

void helperStack_WolfLinkWarp_029a1934(void* self) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x2u;
    const u32 res =
        botw::abi::call<u32>(0x034cc2f8u, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    fieldAt<be<u32>>(self, 0x6cu) = res;
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x7u;
        botw::abi::call<void>(0x034c9b4cu, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x8u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x2u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x9u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0xau;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x4u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = 0xdu;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x0u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x3u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = 0x5u;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0xcu;
        botw::abi::call<void>(0x034c9b4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x48u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x48u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x44u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x38u) =
            (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u)) + 2.5f);
        fieldAt<be<f32>>(local_buf.ptr(), 0x44u) =
            (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u)) - 2.5f);
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x44u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu));
        botw::abi::call<void>(0x034c9df4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)),
                              reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u,
                              reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u);
        botw::abi::call<void>(0x034cc330u, static_cast<u32>(fieldAt<be<u32>>(self, 0x6cu)), 0x0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x5u;
        fieldAt<be<u16>>(self, 0x74u) =
            static_cast<u16>((static_cast<u16>(fieldAt<be<u16>>(self, 0x74u)) | 0x20u));
    }
}

void helperStack_ZoraHeroRelicBattleNormal_029a84a8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0)
        return;
    if (param_b == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x3u;
        botw::abi::call<void>(0x0344ba94u, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
        botw::abi::call<void>(0x0344baccu, res, local_buf.ptr());
        return;
    }
}

void helperStack_ZoraHeroRelicBattleNormal_029a851c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x029a84a8u, self, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a985cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177c58u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10177c48u>("\346\260\264\344\270\255\343\203\257\343\203\274\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a98f8u, 0x0u);
}

void helperStack_ZoraHeroRelicBattleNormal_029a85d8(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x029a84a8u, self, 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a985cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177c64u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10177c70u>(
            "\343\203\227\343\203\254\343\202\244\343\203\244\346\260\264\344\270\255"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a98f8u, 0x0u);
}

void helperStack_ZoraHeroRelicBattleNormal_029a8694(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x029a84a8u, self, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a985cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177c84u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10177c90u>(
            "\343\203\227\343\203\254\343\202\244\343\203\244\344\270\212\347\251\272"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a98f8u, 0x0u);
}

void helperStack_ZoraHeroRelicBattleNormal_029a88b8(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x029a84a8u, self, 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a985cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177ca8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10177cb4u>(
            "\343\202\250\343\203\252\343\202\242\345\244\226\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a98f8u, 0x0u);
}

void helperStack_ZoraHeroRelicBattleNormal_029a8974(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x029a84a8u, self, 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a985cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177cc8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10177cd4u>(
            "\343\202\250\343\203\252\343\202\242\345\244\226\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a98f8u, 0x0u);
}

void helperStack_ZoraHeroRelicBattleNormal_029a93d8(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x029a84a8u, self, 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a985cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10177d60u;
    const u32 res = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10177d58u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29a98f8u, 0x0u);
}

void helperStack_PlayerLadder_02d09128(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) == 0)) {
        botw::abi::call<void>(0x034676b4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        fieldAt<be<u32>>(self, 0x34u) = 0x0u;
    }
}

u32 helperStack_PlayerNormal_02d10900(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x03076dccu);
    if (res != 0) {
        return 0x0u;
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x840u)) &
             0x100u) == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x03073660u, 0x46u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x101dfd90u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x101dfd94u>());
            const u32 res_2 = botw::abi::call<u32>(
                0x0370f324u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x0u, 0x0u, 0x1u, 0x1u, local_buf.ptr(), 0x1u);
            if (res_2 == 0) {
                return 0x0u;
            } else {
                const u32 res_3 = botw::abi::call<u32>(
                    0x02d359c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_3 != 0) {
                    return 0x0u;
                } else {
                    const u32 res_4 = botw::abi::call<u32>(0x02d6e288u);
                    if (res_4 != 0) {
                        return 0x0u;
                    } else {
                        botw::abi::call<void>(0x02d0a544u, self, 0x101e0518u, 0x0u);
                        return 0x1u;
                    }
                }
            }
        }
    }
}

void helperStack_TimelineAI_032788d8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x13u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x35u;
    botw::abi::call<void>(0x032779a0u, self, local_buf.ptr(),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    botw::abi::call<void>(0x0339de98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0)) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)), 0x10u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                 0x10u)) |
             0x20000u);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
          0)) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)), 0x90u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                 0x90u)) |
             0x800u);
    }
}

void helperStack_TimelineAI_03278960(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xeu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x29u;
    botw::abi::call<void>(0x032779a0u, self, local_buf.ptr(),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    botw::abi::call<void>(0x0339db2cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          0)) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)), 0x10u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                 0x10u)) &
             0xfffdffffu);
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
          0)) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)), 0x90u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                 0x90u)) &
             0xfffff7ffu);
    }
}

void helperStack_WeaponEquipedAI_0327a954(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)
        return;
    if (param_b == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x8u;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0xau;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x2u;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0xcu;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            local_buf.ptr());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xau;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x2u;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xcu;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        return;
    }
}

void helperStack_WeaponEquipedAI_0327aa40(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)
        return;
    if (param_b == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xau;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x2u;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0xcu;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xau;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            local_buf.ptr());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x2u;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xcu;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        return;
    }
}

BOTW_EXPORT(0x0289ea60, &helperStack_ShootingEnemyFindPlayer_0289ea60);
BOTW_EXPORT(0x0289ec20, &helperStack_ShootingEnemyFindPlayer_0289ec20);
BOTW_EXPORT(0x028a1fb8, &helperStack_SimpleASBridge_028a1fb8);
BOTW_EXPORT(0x028a9c60, &helperStack_SiteBossApproachRoot_028a9c60);
BOTW_EXPORT(0x028ad7a4, &helperStack_SiteBossBowChildDeviceRoot_028ad7a4);
BOTW_EXPORT(0x028b6af0, &helperStack_SiteBossLswordAttackRoot_028b6af0);
BOTW_EXPORT(0x028b6c38, &helperStack_SiteBossLswordAttackRoot_028b6c38);
BOTW_EXPORT(0x028b6f44, &helperStack_SiteBossLswordAttackRoot_028b6f44);
BOTW_EXPORT(0x028b7004, &helperStack_SiteBossLswordAttackRoot_028b7004);
BOTW_EXPORT(0x028bcba4, &helperStack_SiteBossLswordTornadoRoot_028bcba4);
BOTW_EXPORT(0x028c42b0, &helperStack_SiteBossReflectArrowRoot_028c42b0);
BOTW_EXPORT(0x028d0b2c, &helperStack_SiteBossSpearAttackRoot_028d0b2c);
BOTW_EXPORT(0x028d0c9c, &helperStack_SiteBossSpearAttackRoot_028d0c9c);
BOTW_EXPORT(0x028d0dd0, &helperStack_SiteBossSpearAttackRoot_028d0dd0);
BOTW_EXPORT(0x028d12a8, &helperStack_SiteBossSpearAttackRoot_028d12a8);
BOTW_EXPORT(0x028d2e0c, &helperStack_SiteBossSpearLifeSelector_028d2e0c);
BOTW_EXPORT(0x028d8e6c, &helperStack_SiteBossSpearThrow_028d8e6c);
BOTW_EXPORT(0x028de3e8, &helperStack_SiteBossSwordApproachRoot_028de3e8);
BOTW_EXPORT(0x028dedc0, &helperStack_SiteBossSwordApproachRoot_028dedc0);
BOTW_EXPORT(0x028def54, &helperStack_SiteBossSwordApproachRoot_028def54);
BOTW_EXPORT(0x028df040, &helperStack_SiteBossSwordApproachRoot_028df040);
BOTW_EXPORT(0x028e5b3c, &helperStack_SiteBossThrowIceRoot_028e5b3c);
BOTW_EXPORT(0x028ebbb0, &helperStack_StalEnemyChasePart_028ebbb0);
BOTW_EXPORT(0x028ebc58, &helperStack_StalEnemyChasePart_028ebc58);
BOTW_EXPORT(0x028ebd00, &helperStack_StalEnemyChasePart_028ebd00);
BOTW_EXPORT(0x028ebe28, &helperStack_StalEnemyChasePart_028ebe28);
BOTW_EXPORT(0x028ebed0, &helperStack_StalEnemyChasePart_028ebed0);
BOTW_EXPORT(0x028ebf78, &helperStack_StalEnemyChasePart_028ebf78);
BOTW_EXPORT(0x028ed5d4, &helperStack_StalEnemyGrabShootOwnPart_028ed5d4);
BOTW_EXPORT(0x028ed688, &helperStack_StalEnemyGrabShootOwnPart_028ed688);
BOTW_EXPORT(0x028ed73c, &helperStack_StalEnemyGrabShootOwnPart_028ed73c);
BOTW_EXPORT(0x028ed8a8, &helperStack_StalEnemyGrabShootOwnPart_028ed8a8);
BOTW_EXPORT(0x028ee4b0, &helperStack_StalEnemyNoHeadWait_028ee4b0);
BOTW_EXPORT(0x028f6340, &helperStack_StalEnemySleep_028f6340);
BOTW_EXPORT(0x028f82c0, &helperStack_StalGiantEnemyRoot_028f82c0);
BOTW_EXPORT(0x02905b28, &helperStack_SubsAngleSelect_02905b28);
BOTW_EXPORT(0x02905bd0, &helperStack_SubsAngleSelect_02905bd0);
BOTW_EXPORT(0x0290a874, &helperStack_SwarmBattle_0290a874);
BOTW_EXPORT(0x0290a980, &helperStack_SwarmBattle_0290a980);
BOTW_EXPORT(0x0290ae90, &helperStack_SwarmBattle_0290ae90);
BOTW_EXPORT(0x0290cb30, &helperStack_SwarmRangeKeepCircleMove_0290cb30);
BOTW_EXPORT(0x0290ffac, &helperStack_SwimEnemyFindPlayer_0290ffac);
BOTW_EXPORT(0x0291005c, &helperStack_SwimEnemyFindPlayer_0291005c);
BOTW_EXPORT(0x02911c44, &helperStack_SwimEnemyRoam_02911c44);
BOTW_EXPORT(0x0291b800, &helperStack_TargetAttackAttitudeTgtSelect_0291b800);
BOTW_EXPORT(0x0291b8b0, &helperStack_TargetAttackAttitudeTgtSelect_0291b8b0);
BOTW_EXPORT(0x0291c7d8, &helperStack_TargetBaitTypeSelect_0291c7d8);
BOTW_EXPORT(0x0291c888, &helperStack_TargetBaitTypeSelect_0291c888);
BOTW_EXPORT(0x0291d55c, &helperStack_TargetBeatGetDrop_0291d55c);
BOTW_EXPORT(0x0291f91c, &helperStack_TargetDirLRSelect_0291f91c);
BOTW_EXPORT(0x0292942c, &helperStack_TargetPickedItem_0292942c);
BOTW_EXPORT(0x0292aafc, &helperStack_TargetPosDirLRSelect_0292aafc);
BOTW_EXPORT(0x0292aba4, &helperStack_TargetPosDirLRSelect_0292aba4);
BOTW_EXPORT(0x02931818, &helperStack_TargetStateSelect_02931818);
BOTW_EXPORT(0x029318c8, &helperStack_TargetStateSelect_029318c8);
BOTW_EXPORT(0x02931978, &helperStack_TargetStateSelect_02931978);
BOTW_EXPORT(0x02936184, &helperStack_TimidityEnemyDrawback_02936184);
BOTW_EXPORT(0x0293622c, &helperStack_TimidityEnemyDrawback_0293622c);
BOTW_EXPORT(0x029362d4, &helperStack_TimidityEnemyDrawback_029362d4);
BOTW_EXPORT(0x0294472c, &helperStack_TurnForLookingAround_0294472c);
BOTW_EXPORT(0x029448bc, &helperStack_TurnForLookingAround_029448bc);
BOTW_EXPORT(0x02944908, &helperStack_TurnForLookingAround_02944908);
BOTW_EXPORT(0x02944958, &helperStack_TurnForLookingAround_02944958);
BOTW_EXPORT(0x02945058, &helperStack_TurnPreAction_02945058);
BOTW_EXPORT(0x02945100, &helperStack_TurnPreAction_02945100);
BOTW_EXPORT(0x02946940, &helperStack_UnarmedEnemyNoiseTarget_02946940);
BOTW_EXPORT(0x02947ed8, &helperStack_UnarmedEnemyNoiseTarget_02947ed8);
BOTW_EXPORT(0x0295c8bc, &helperStack_ViewChaseSound_0295c8bc);
BOTW_EXPORT(0x0295c9dc, &helperStack_ViewChaseSound_0295c9dc);
BOTW_EXPORT(0x0295cafc, &helperStack_ViewChaseSound_0295cafc);
BOTW_EXPORT(0x0295db88, &helperStack_ViewfrustumCheckTagRoot_0295db88);
BOTW_EXPORT(0x0295e970, &helperStack_ViewMove_0295e970);
BOTW_EXPORT(0x0295ea38, &helperStack_ViewMove_0295ea38);
BOTW_EXPORT(0x02965470, &helperStack_WaitForTargetClose_02965470);
BOTW_EXPORT(0x02965518, &helperStack_WaitForTargetClose_02965518);
BOTW_EXPORT(0x02966498, &helperStack_WaitNearTarget_02966498);
BOTW_EXPORT(0x02966540, &helperStack_WaitNearTarget_02966540);
BOTW_EXPORT(0x029675f4, &helperStack_WaitNearTargetAwarenessRange_029675f4);
BOTW_EXPORT(0x0296769c, &helperStack_WaitNearTargetAwarenessRange_0296769c);
BOTW_EXPORT(0x0296fbf8, &helperStack_WeakStateSelecter_0296fbf8);
BOTW_EXPORT(0x0296fcac, &helperStack_WeakStateSelecter_0296fcac);
BOTW_EXPORT(0x02977348, &helperStack_WillBallOperated_02977348);
BOTW_EXPORT(0x0297740c, &helperStack_WillBallOperated_0297740c);
BOTW_EXPORT(0x029774fc, &helperStack_WillBallOperated_029774fc);
BOTW_EXPORT(0x02977610, &helperStack_WillBallOperated_02977610);
BOTW_EXPORT(0x029776d4, &helperStack_WillBallOperated_029776d4);
BOTW_EXPORT(0x029777b8, &helperStack_WillBallOperated_029777b8);
BOTW_EXPORT(0x029778a8, &helperStack_WillBallOperated_029778a8);
BOTW_EXPORT(0x02977960, &helperStack_WillBallOperated_02977960);
BOTW_EXPORT(0x0297be28, &helperStack_WindBoxPlace_0297be28);
BOTW_EXPORT(0x029813b4, &helperStack_WizzrobeCombat_029813b4);
BOTW_EXPORT(0x029817d0, &helperStack_WizzrobeCombat_029817d0);
BOTW_EXPORT(0x02981b3c, &helperStack_WizzrobeCombat_02981b3c);
BOTW_EXPORT(0x02981f20, &helperStack_WizzrobeCombat_02981f20);
BOTW_EXPORT(0x02983e08, &helperStack_WizzrobeCombatMove_02983e08);
BOTW_EXPORT(0x02984e58, &helperStack_WizzrobeCombatMove_02984e58);
BOTW_EXPORT(0x02986f6c, &helperStack_WizzrobeRoam_02986f6c);
BOTW_EXPORT(0x029875f0, &helperStack_WizzrobeRoam_029875f0);
BOTW_EXPORT(0x029897f4, &helperStack_WizzrobeWeatherMagic_029897f4);
BOTW_EXPORT(0x0298b834, &helperStack_WolfLinkAmiibo_0298b834);
BOTW_EXPORT(0x0298ca64, &helperStack_WolfLinkBattleRoot_0298ca64);
BOTW_EXPORT(0x0298caac, &helperStack_WolfLinkBattleRoot_0298caac);
BOTW_EXPORT(0x0298cadc, &helperStack_WolfLinkBattleRoot_0298cadc);
BOTW_EXPORT(0x0298cb8c, &helperStack_WolfLinkBattleRoot_0298cb8c);
BOTW_EXPORT(0x0298e0f0, &helperStack_WolfLinkBattleRoot_0298e0f0);
BOTW_EXPORT(0x0298e1c4, &helperStack_WolfLinkBattleRoot_0298e1c4);
BOTW_EXPORT(0x0298ee34, &helperStack_WolfLinkChainAttack_0298ee34);
BOTW_EXPORT(0x0298efec, &helperStack_WolfLinkChainAttack_0298efec);
BOTW_EXPORT(0x0298f2c0, &helperStack_WolfLinkChainAttack_0298f2c0);
BOTW_EXPORT(0x029952c4, &helperStack_WolfLinkNormalRoot_029952c4);
BOTW_EXPORT(0x0299530c, &helperStack_WolfLinkNormalRoot_0299530c);
BOTW_EXPORT(0x02995374, &helperStack_WolfLinkNormalRoot_02995374);
BOTW_EXPORT(0x02995c24, &helperStack_WolfLinkNormalRoot_02995c24);
BOTW_EXPORT(0x02995fd0, &helperStack_WolfLinkNormalRoot_02995fd0);
BOTW_EXPORT(0x02996080, &helperStack_WolfLinkNormalRoot_02996080);
BOTW_EXPORT(0x02996420, &helperStack_WolfLinkNormalRoot_02996420);
BOTW_EXPORT(0x029965bc, &helperStack_WolfLinkNormalRoot_029965bc);
BOTW_EXPORT(0x029966d8, &helperStack_WolfLinkNormalRoot_029966d8);
BOTW_EXPORT(0x029967bc, &helperStack_WolfLinkNormalRoot_029967bc);
BOTW_EXPORT(0x02996f58, &helperStack_WolfLinkNormalRoot_02996f58);
BOTW_EXPORT(0x02996f88, &helperStack_WolfLinkNormalRoot_02996f88);
BOTW_EXPORT(0x02996fb8, &helperStack_WolfLinkNormalRoot_02996fb8);
BOTW_EXPORT(0x02997508, &helperStack_WolfLinkNormalRoot_02997508);
BOTW_EXPORT(0x02998464, &helperStack_WolfLinkNormalRoot_02998464);
BOTW_EXPORT(0x029984ac, &helperStack_WolfLinkNormalRoot_029984ac);
BOTW_EXPORT(0x0299c64c, &helperStack_WolfLinkRoot_0299c64c);
BOTW_EXPORT(0x0299d630, &helperStack_WolfLinkRushAttack_0299d630);
BOTW_EXPORT(0x0299e5d8, &helperStack_WolfLinkSeqAttack_0299e5d8);
BOTW_EXPORT(0x0299e834, &helperStack_WolfLinkSeqAttack_0299e834);
BOTW_EXPORT(0x029a1934, &helperStack_WolfLinkWarp_029a1934);
BOTW_EXPORT(0x029a84a8, &helperStack_ZoraHeroRelicBattleNormal_029a84a8);
BOTW_EXPORT(0x029a851c, &helperStack_ZoraHeroRelicBattleNormal_029a851c);
BOTW_EXPORT(0x029a85d8, &helperStack_ZoraHeroRelicBattleNormal_029a85d8);
BOTW_EXPORT(0x029a8694, &helperStack_ZoraHeroRelicBattleNormal_029a8694);
BOTW_EXPORT(0x029a88b8, &helperStack_ZoraHeroRelicBattleNormal_029a88b8);
BOTW_EXPORT(0x029a8974, &helperStack_ZoraHeroRelicBattleNormal_029a8974);
BOTW_EXPORT(0x029a93d8, &helperStack_ZoraHeroRelicBattleNormal_029a93d8);
BOTW_EXPORT(0x02d09128, &helperStack_PlayerLadder_02d09128);
BOTW_EXPORT(0x02d10900, &helperStack_PlayerNormal_02d10900);
BOTW_EXPORT(0x032788d8, &helperStack_TimelineAI_032788d8);
BOTW_EXPORT(0x03278960, &helperStack_TimelineAI_03278960);
BOTW_EXPORT(0x0327a954, &helperStack_WeaponEquipedAI_0327a954);
BOTW_EXPORT(0x0327aa40, &helperStack_WeaponEquipedAI_0327aa40);

} // namespace uking::ai
