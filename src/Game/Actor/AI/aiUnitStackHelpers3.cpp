// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void helperStack_LynelNavMoveTarget_0274650c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x220u));
    botw::abi::call<void>(
        0x02b6882cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), local_buf.ptr(), 0x0u, 0x1u,
        0x0u, static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)));
}

void helperStack_LynelNavMoveTarget_02746564(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2746f60u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101229f4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101229ecu>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2746ffcu, 0x0u);
}

void helperStack_LynelNavMoveTarget_027469d0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2746f60u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10122a0cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10122a18u>("\350\246\213\343\201\276\343\202\217\343\201\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2746ffcu, 0x0u);
}

void helperStack_LynelNavMoveTarget_02746a78(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2746f60u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10122a28u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10122a34u>("\343\203\226\343\203\254\343\203\274\343\202\255"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2746ffcu, 0x0u);
}

void helperStack_LynelNormal_027478c8(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x0294ef2cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2747b38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10122c98u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10122ca4u>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\350"
                               "\246\213\345\244\261\343\201\204"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2747bd4u, 0x0u);
}

void helperStack_LynelNoticeAttacked_02748170(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2748a0cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10122fb0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10122fbcu>("\346\234\252\347\231\272\350\246\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2748aa8u, 0x0u);
}

void helperStack_LynelOnNoNavMeshPos_027496e8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2749fecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10123338u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10123344u>("\343\202\270\343\203\243\343\203\263\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274a088u, 0x0u);
}

void helperStack_LynelOnNoNavMeshPos_02749798(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2749fecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10123364u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10123354u>("\350\266\205\343\202\270\343\203\243\343\203\263\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274a088u, 0x0u);
}

void helperStack_LynelOnNoNavMeshPos_02749848(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2749fecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10123378u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10123370u>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274a088u, 0x0u);
}

void helperStack_LynelRecognizeTarget_0274b2a4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274cc10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10123660u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10123658u>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0274b08cu, self);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274ccacu, 0x0u);
}

void helperStack_LynelRecognizeTarget_0274b5a0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<f32>>(self, 0x8cu) = 0.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274cc10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012369cu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101236a8u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274ccacu, 0x0u);
}

void helperStack_LynelRecognizeTarget_0274b8c8(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274cc10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101236b4u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101236c0u>("\346\210\246\351\227\230\351\226\213\345\247\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0274b08cu, self);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274ccacu, 0x0u);
}

void helperStack_LynelRecognizeTarget_0274bb28(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x274cc10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101236e0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101236d8u>("\345\270\260\351\202\204"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x274ccacu, 0x0u);
}

void helperStack_LynelRecognizeTarget_0274bbdc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x2000000u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274cc10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101236ecu;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101236f8u>(
            "\345\274\267\345\210\266\346\210\246\351\227\230\351\226\213\345\247\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0274b08cu, self);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x274ccacu, 0x0u);
}

void helperStack_LynelRepeatAttack_0274eb7c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2750534u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10123c18u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10123c10u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27505d0u, 0x0u);
}

void helperStack_LynelTackleMove_02754c8c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27556ecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124750u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1012475cu>("\344\270\255\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2755788u, 0x0u);
}

void helperStack_LynelTackleMove_02754d34(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27556ecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124768u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10124774u>("\345\276\214\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2755788u, 0x0u);
}

void helperStack_MoriblinSpearBattle_0276a8b0(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c0f8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101292e0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101292ecu>("\350\277\221\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c194u, 0x0u);
}

void helperStack_MoriblinSpearBattle_0276ab60(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x50u));
    botw::abi::call<void>(0x0276aa8cu, self);
    fieldAt<be<f32>>(self, 0x44u) = 10.0f;
    fieldAt<be<f32>>(self, 0x48u) = 10.0f;
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c0f8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012930cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10129304u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c194u, 0x0u);
}

void helperStack_MoriblinSpearBattle_0276b0b8(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c0f8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10129330u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10129320u>("\345\274\267\345\210\266\345\260\217\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c194u, 0x0u);
}

void helperStack_MoriblinSpearBattle_0276b39c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c0f8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10129340u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1012934cu>("\344\270\255\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276c194u, 0x0u);
}

void helperStack_MoriblinSpearNearBattle_0276c9e8(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276d318u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10129594u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012958cu>("\345\276\214\351\200\200"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276d3b4u, 0x0u);
}

void helperStack_MoriblinSpearNearBattle_0276caac(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276d318u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101295a0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101295acu;
    botw::abi::call<void>(0x030ec67cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x64u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101295b8u>(
            "\343\203\220\343\203\203\343\202\257\343\202\271\343\203\206\343\203\203\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276d3b4u, 0x0u);
}

void helperStack_MoriblinSpearNearBattle_0276cb9c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276d318u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101295d0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101295dcu>("\345\244\247\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276d3b4u, 0x0u);
}

void helperStack_MoriblinSpearNearBattle_0276db40(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                          (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276f170u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10129828u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10129820u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276f20cu, 0x0u);
}

void helperStack_MoriblinSpearNearBattle_0276dd08(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<be<f32>>(self, 0x48u) = 10.0f;
    fieldAt<be<f32>>(self, 0x4cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x44u) = 10.0f;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276f170u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10129840u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10129838u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x276f20cu, 0x0u);
}

void helperStack_MotorcycleRoot_027700c0(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2772990u);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10129d3cu;
    virtualCall<void>(param_c, 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u, 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10129d34u>("\346\266\210\345\244\261"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    botw::abi::call<void>(0x0339bd70u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(param_b, 0x0u) = 0x200u;
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<u8>(self, 0x45u) = static_cast<u8>((fieldAt<u8>(self, 0x45u) | 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104637c0u>()) == 0)) {
        const u32 res = botw::abi::call<u32>(
            0x02a33ebcu, static_cast<u32>(botw::global_at<be<u32>, 0x104637c0u>()),
            static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res != 0) {
            if (!(static_cast<s32>(fieldAt<u8>(self, 0x44u)) == 1)) {
                fieldAt<u8>(rawPtr(botw::global_at<gptr<void>, 0x104637c0u>()), 0xfeu) =
                    static_cast<u8>(0x0u);
            }
        }
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x5u;
    fieldAt<u8>(self, 0x45u) = static_cast<u8>((fieldAt<u8>(self, 0x45u) | 0x20u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x2772a2cu, 0x0u);
}

void helperStack_MoveAroundTarget_02774bd4(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27752e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x02774138u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012a2d8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012a2d0u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2775384u, 0x0u);
}

void helperStack_MoveLOSFeedback_02775950(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2776164u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012a4a4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012a49cu>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2776200u, 0x0u);
}

void helperStack_MoveToCameraFrontXZ_0277aa64(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277bcc8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012acc0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x4cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012acb8u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277bd64u, 0x0u);
}

void helperStack_MoveToCameraFrontXZ_0277ad18(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0277ab0cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          param_b, param_c);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x277bcc8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012ace8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012acccu>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\345"
                               "\233\236\351\201\277\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x277bd64u, 0x0u);
}

u32 helperStack_MoveToCameraFrontXZ_0277b280(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = 0.0f;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
        botw::abi::call<void>(
            0x0398749cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
            local_buf.ptr());
        botw::abi::call<void>(0x03c6fdb4u);
        const u32 res =
            botw::abi::call<u32>(0x03191d34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)));
        return res;
    } else {
        return 0x0u;
    }
}

void helperStack_NavMeshTurnAwayFromHitPos_0277dc08(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277e33cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012b334u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x34u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012b32cu>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277e3d8u, 0x0u);
}

void helperStack_NavMeshTurnAwayFromHitPos_0277dde0(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277e33cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012b348u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x34u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012b340u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277e3d8u, 0x0u);
}

void helperStack_NavMoveTarget_02781470(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x02781220u, self);
    auto* res_2 = virtualCall<void*>(self, 0xcu, 33u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(res_2, 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2783be0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012bb14u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012bb20u>("\350\246\213\343\201\276\343\202\217\343\201\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2783c7cu, 0x0u);
}

void helperStack_NavMoveTarget_027819f4(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x25cu)), 0x4u) = 0xffffffffu;
    fieldAt<be<f32>>(self, 0x268u) = -1.0f;
    fieldAt<be<f32>>(self, 0x264u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x240u)), 0x0u));
    fieldAt<be<f32>>(self, 0x260u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x240u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x4u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2783be0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012bb50u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012bb48u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2783c7cu, 0x0u);
}

u32 helperStack_NavMoveTargetWithJumpWater_02784c34(u32 self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02b639bcu, local_buf.ptr(), param_c);
    const u32 res_2 =
        botw::abi::call<u32>(0x02b636b4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), param_c);
    if (((((res ^ 0x2u) == 0u ? 32u : static_cast<u32>(__builtin_clz((res ^ 0x2u)))) >> 0x5u) &
         (((res_2 ^ 0x2u) == 0u ? 32u : static_cast<u32>(__builtin_clz((res_2 ^ 0x2u)))) >>
          0x5u)) != 0) {
        fieldAt<be<f32>>(param_b, 0x0u) =
            (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)) -
             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)));
        return 0x1u;
    } else {
        fieldAt<be<f32>>(param_b, 0x0u) = 0.0f;
        return 0x0u;
    }
}

void helperStack_NavMoveTargetWithJumpWater_0278528c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2785640u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012bf40u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012bf4cu>("\343\202\270\343\203\243\343\203\263\343\203\227"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27856dcu, 0x0u);
}

void helperStack_NavViewMove_02785d50(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2786890u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012c130u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012c128u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x278692cu, 0x0u);
}

void helperStack_NavViewMove_02785fbc(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2786890u);
    botw::abi::call<void>(0x02785e04u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012c148u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012c140u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x278692cu, 0x0u);
}

void helperStack_NPCAttack_0278cc9c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0xb34u)) |
         0x1000u);
    botw::abi::call<void>(
        0x03713060u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x9u,
        0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x278f274u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012d304u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012d2fcu>("\346\216\245\350\277\221"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x278f310u, 0x0u);
}

void helperStack_NPCChasePlayerBlueFire_027945bc(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x279578cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012db54u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012db4cu>("Wander"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2795828u, 0x0u);
}

void helperStack_NPCClerkRoot_02795c88(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    const u32 res =
        botw::abi::call<u32>(0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 =
        botw::abi::call<u32>(0x0339ac84u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             local_buf.ptr(), res, 0x0u, 0x0u);
    fieldAt<u8>(self, 0x1a0u) = static_cast<u8>(res_2);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
}

void helperStack_NPCConfrontEnemy_0279b948(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0339bf38u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<f32>>(self, 0x5cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x54u) = 5.0f;
    fieldAt<be<f32>>(self, 0x58u) = 5.0f;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x279ef78u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012e724u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012e734u;
    const u32 res = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012e71cu>("\343\201\212\347\244\274"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x279f014u, 0x0u);
}

void helperStack_NPCConfrontEnemy_0279c9f0(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<f32>>(self, 0x60u) = 600.0f;
    fieldAt<be<f32>>(self, 0x68u) = -1.0f;
    fieldAt<be<f32>>(self, 0x64u) = 600.0f;
    botw::abi::call<void>(0x0294c7ecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x0339c020u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0xb7cu) = 0x2u;
    botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0xb6cu) = 0x0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x279ef78u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012e7a4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012e7b0u>(
            "\346\260\227\347\265\266\345\211\215\346\214\257\343\202\212\345\220\221\343\201\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x279f014u, 0x0u);
}

void helperStack_NPCMamonoShopRoot_027a9708(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    if (param_c == 0) {
        botw::abi::call<void>(0x027a87d8u, self, 0x1u, 0x0u);
        botw::abi::call<void>(0x027a8cfcu, self, 0x1u, 0x0u);
    }
    botw::abi::call<void>(0x027a8210u, self);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<f32>>(self, 0x170u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(self, 0x174u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
    fieldAt<be<f32>>(self, 0x178u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x27b0760u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1012f990u;
    virtualCall<void>(param_b, 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0x0u, 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1012f99cu>("\351\201\267\347\247\273\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x27b07fcu, 0x0u);
}

u32 helperStack_NpcMoveToAnchor_027b0cd0(void* self, void* param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = botw::abi::call<void*>(0x0339a630u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                       (reinterpret_cast<u8*>(self) + 0x28u),
                                       (reinterpret_cast<u8*>(self) + 0x30u), 0x0u);
    if (res == 0) {
        return 0x0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x38u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x3cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x40u));
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        botw::abi::call<void>(0x031380f0u, local_buf.ptr(), res);
        fieldAt<be<f32>>(param_c, 0x0u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(param_c, 0x4u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(param_c, 0x8u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        return 0x1u;
    }
}

void helperStack_NPCRoot_027c09bc(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<f32>>(self, 0x5cu) = 300.0f;
    fieldAt<be<f32>>(self, 0x64u) = -1.0f;
    fieldAt<be<f32>>(self, 0x60u) = 300.0f;
    botw::abi::call<void>(0x02b41780u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c41c8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131564u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131574u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1013155cu>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c4264u, 0x0u);
}

void helperStack_NPCRoot_027c1b24(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) == 0)) {
        if (fieldAt<u8>(self, 0x4cu) == 0) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0xb7cu) = 0x1u;
            botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x1u);
        } else {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0xb7cu) = 0x0u;
            botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  0x0u);
        }
    }
    fieldAt<be<f32>>(self, 0x68u) = 5.0f;
    fieldAt<be<f32>>(self, 0x70u) = -1.0f;
    fieldAt<be<f32>>(self, 0x6cu) = 5.0f;
    botw::abi::call<void>(0x02b41780u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c41c8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101315e4u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101315f4u;
    const u32 res = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101315dcu>("\343\201\212\347\244\274"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c4264u, 0x0u);
}

void helperStack_NPCRoot_027c2028(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)) == 0)) {
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0xb7cu) = 0x2u;
        botw::abi::call<void>(0x02b41cd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x2u);
    }
    fieldAt<be<f32>>(self, 0x8cu) = 600.0f;
    fieldAt<be<f32>>(self, 0x94u) = -1.0f;
    fieldAt<be<f32>>(self, 0x90u) = 600.0f;
    botw::abi::call<void>(0x0294c72cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    botw::abi::call<void>(0x0294c7ecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c41c8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131630u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1013163cu>(
            "\346\260\227\347\265\266\345\211\215\346\214\257\343\202\212\345\220\221\343\201\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c4264u, 0x0u);
}

void helperStack_NPCTravelerRoot_027d2c1c(void* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    fieldAt<u8>(self, 0x83u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x027c4eb0u, self, 0x1u, 0x0u);
    botw::abi::call<void>(0x027c4d04u, self, 0x1u, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x27d5fe8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
    botw::abi::call<void>(0x027d1b60u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10133474u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x027d2a64u, self, local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10133480u;
    virtualCall<void>(local_buf.ptr(), 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u, 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10133490u>("\351\233\250\345\256\277\343\202\212\345\234\260\347\202\271\343"
                               "\201\253\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x27d6084u, 0x0u);
}

void helperStack_NPCTravelerRoot_027d2d40(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x027d2634u, self, 0x0u, 0x1u);
    botw::abi::call<void>(0x027c4eb0u, self, 0x0u, 0x1u);
    botw::abi::call<void>(0x027c4d04u, self, 0x0u, 0x1u);
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x7cu)), 0x591u) = static_cast<u8>(0x1u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101334acu;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) ==
          0)) {
        if (!(fieldAt<u8>(
                  rawPtr(fieldAt<gptr<void>>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)),
                      0xd8u)),
                  0x0u) == botw::global_at<u8, 0x10263a00u>())) {
            botw::abi::call<void>(0x030b0cb8u, local_buf.ptr(),
                                  (static_cast<u32>(fieldAt<be<u32>>(
                                       rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
                                   0xd8u));
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27d5fe8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x101334b4u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
    virtualCall<void>(local_buf.ptr(), 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u, 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101334c0u>("\351\233\250\345\256\277\343\202\212"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27d6084u, 0x0u);
}

void helperStack_NPCTravelerRoot_027d2e8c(void* self) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x27d5fe8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0x0u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101334ccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101334d8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(self) + 0xa8u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101334e4u>("\346\214\257\343\202\212\345\220\221\343\201\217"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x27d6084u, 0x0u);
}

void helperStack_NPCTravelerRoot_027d32a8(void* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    fieldAt<u8>(self, 0x83u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x027c4d04u, self, 0x1u, 0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x27d5fe8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
    botw::abi::call<void>(0x027d1b60u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10133518u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x027d2a64u, self, local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10133524u;
    virtualCall<void>(local_buf.ptr(), 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u, 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10133510u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x27d6084u, 0x0u);
}

void helperStack_OctarockHideEscape_027d8e38(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x027d9fb8u, self);
    botw::abi::call<void>(
        0x027d8a18u, self, local_buf.ptr(), static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)),
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)));
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27d8f68u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10133facu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10133fa4u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27d9004u, 0x0u);
}

void helperStack_OctarockServiceHideWait_027ddde8(void* self) {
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
    botw::abi::call<void>(0x03191d34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 1.0f);
}

void helperStack_OctarockServiceHideWait_027de27c(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x027ddc70u, self, 0x1u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27de8e4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10134c6cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10134c78u>("\346\260\227\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27de980u, 0x0u);
}

void helperStack_OnCliffEnemyBattle_027e12bc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e1f84u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013539cu;
    const u32 res =
        botw::abi::call<u32>(0x0294ecd8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10135394u>("\350\277\275\350\267\241"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e2020u, 0x0u);
}

void helperStack_OnCliffEnemyBattle_027e1524(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e1f84u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101353c4u;
    const u32 res =
        botw::abi::call<u32>(0x0294ecd8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101353bcu>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27e2020u, 0x0u);
}

void helperStack_OnCliffSurfaceSelect_027e2420(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    botw::abi::call<void>(0x037985e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr());
    botw::abi::call<void>(0x027e23f8u, self, local_buf.ptr());
}

void helperStack_OutOfScreen_027e4c64(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x027e4954u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27e5114u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013600cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10136004u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27e51b0u, 0x0u);
}

u32 helperStack_PreyNormal_027f1e6c(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res = virtualCall<u32>(self, 0xcu, 5u);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x027f1c9cu, self);
        return res_2;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x027f1224u, self);
        if (res_3 == 0) {
            const u32 res_4 = botw::abi::call<u32>(0x027f1c9cu, self);
            return res_4;
        } else {
            const u32 res_5 = virtualCall<u32>(self, 0xcu, 37u);
            if (res_5 == 0) {
                const u32 res_6 = botw::abi::call<u32>(0x027f1c9cu, self);
                return res_6;
            } else {
                fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = 0.0f;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                    static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                    static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
                botw::abi::call<void>(0x0398749cu,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)),
                                      local_buf.ptr());
                if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u) != 0) {
                    const u32 res_7 = botw::abi::call<u32>(0x027f10c0u, self);
                    if (res_7 == 0) {
                        const u32 res_8 = botw::abi::call<u32>(0x027f1c9cu, self);
                        return res_8;
                    } else {
                        auto* res_9 = virtualCall<void*>(self, 0xcu, 25u);
                        const u32 res_10 = virtualCall<u32>(res_9, 0xcu, 4u);
                        if (res_10 != 0) {
                            const u32 res_11 = botw::abi::call<u32>(0x027f1c9cu, self);
                            return res_11;
                        } else {
                            const u32 res_12 = virtualCall<u32>(res_9, 0xcu, 3u);
                            if (res_12 != 0) {
                                const u32 res_13 = botw::abi::call<u32>(0x027f1c9cu, self);
                                return res_13;
                            } else {
                                return res_7;
                            }
                        }
                    }
                } else {
                    const u32 res_14 = botw::abi::call<u32>(
                        0x03191da0u, local_buf.ptr(),
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)), 0.00999999978f,
                        (static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) +
                         static_cast<f32>(
                             fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                    if (res_14 == 0) {
                        const u32 res_15 = botw::abi::call<u32>(0x027f1c9cu, self);
                        return res_15;
                    } else {
                        const u32 res_16 = botw::abi::call<u32>(0x027f10c0u, self);
                        if (res_16 == 0) {
                            const u32 res_17 = botw::abi::call<u32>(0x027f1c9cu, self);
                            return res_17;
                        } else {
                            auto* res_18 = virtualCall<void*>(self, 0xcu, 25u);
                            const u32 res_19 = virtualCall<u32>(res_18, 0xcu, 4u);
                            if (res_19 != 0) {
                                const u32 res_20 = botw::abi::call<u32>(0x027f1c9cu, self);
                                return res_20;
                            } else {
                                const u32 res_21 = virtualCall<u32>(res_18, 0xcu, 3u);
                                if (res_21 != 0) {
                                    const u32 res_22 = botw::abi::call<u32>(0x027f1c9cu, self);
                                    return res_22;
                                } else {
                                    return res_16;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void helperStack_PreyRoot_027fc0f0(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27fde10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10139884u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10139890u>("\351\200\232\345\270\270\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27fdeacu, 0x0u);
}

void helperStack_PreyRoot_027fcfe8(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x027fb8b0u, self);
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27fde10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10139a30u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10139a3cu>("\346\260\264\344\270\255\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27fdeacu, 0x0u);
}

void helperStack_PreyRoot_027fd60c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27fde10u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10139aa8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10139aa0u>("\350\220\275\344\270\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x27fdeacu, 0x0u);
}

void helperStack_PriestBossActorGiantFouthRoot_02801168(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 33u);
    if (res_2 == 0) {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x54u))) != 9)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x1u;
            botw::abi::call<void>(0x02802944u, self,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            const u32 res_4 = virtualCall<u32>(self, 0xcu, 45u);
            fieldAt<be<u32>>(self, 0x58u) = res_4;
        }
        const u32 res_5 = virtualCall<u32>(self, 0xcu, 47u);
        if (res_5 == 0) {
            const u32 res_6 = virtualCall<u32>(res, 0xcu, 4u);
            if (res_6 != 0) {
                fieldAt<be<f32>>(self, 0xb8u) = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa4u)), 0x0u));
                fieldAt<be<f32>>(self, 0xb4u) = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa4u)), 0x0u));
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x58u));
                fieldAt<be<f32>>(self, 0xbcu) = -1.0f;
                botw::abi::call<void>(0x02802944u, self,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                const u32 res_8 = virtualCall<u32>(self, 0xcu, 45u);
                fieldAt<be<u32>>(self, 0x58u) = res_8;
            } else {
                const u32 res_9 = virtualCall<u32>(res, 0xcu, 3u);
                if (res_9 != 0) {
                    fieldAt<be<f32>>(self, 0xb8u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa4u)), 0x0u));
                    fieldAt<be<f32>>(self, 0xb4u) = static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xa4u)), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                        static_cast<u32>(fieldAt<be<u32>>(self, 0x58u));
                    fieldAt<be<f32>>(self, 0xbcu) = -1.0f;
                    botw::abi::call<void>(0x02802944u, self,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    const u32 res_11 = virtualCall<u32>(self, 0xcu, 45u);
                    fieldAt<be<u32>>(self, 0x58u) = res_11;
                }
            }
            return;
        } else {
            fieldAt<be<u32>>(self, 0x58u) = 0xau;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xau;
            botw::abi::call<void>(0x02802944u, self,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            const u32 res_13 = virtualCall<u32>(self, 0xcu, 45u);
            fieldAt<be<u32>>(self, 0x58u) = res_13;
            return;
        }
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x54u))) == 9)
            return;
        botw::abi::call<void>(0x030ea2ccu, res);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x9u;
        botw::abi::call<void>(0x02802944u, self, local_buf.ptr());
        return;
    }
}

f32 helperStack_PriestBossActorGiantRoot_02801e94(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x027fe90cu, self);
    if (res != 0) {
        return 0.0f;
    } else {
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        auto* res_2 =
            botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (static_cast<f32>(fieldAt<be<f32>>(res_2, 0x4u)) >
            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) {
            return 0.0f;
        } else {
            const u32 res_3 = botw::abi::call<u32>(0x02801c38u, self);
            if (res_3 != 0) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x4u;
                const f32 val_4 = botw::abi::call<f32>(
                    0x02801b90u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                return val_4;
            } else {
                return 0.0f;
            }
        }
    }
}

f32 helperStack_PriestBossActorGiantRoot_02801f7c(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<f32>(fieldAt<be<f32>>(self, 0x8cu)) > 1.1920929e-07f) {
        return 0.0f;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x50u))) != 4) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x7u;
            const f32 val = botw::abi::call<f32>(0x02801b90u, self, local_buf.ptr());
            return val;
        } else {
            return 0.0f;
        }
    }
}

f32 helperStack_PriestBossActorNormalMode_02805c40(void* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x028058c0u, self);
    if (res != 0) {
        return 0.0f;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02805864u, self);
        if (res_2 != 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x5u;
            const f32 val_3 = botw::abi::call<f32>(0x02805a48u, self, local_buf.ptr());
            return val_3;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x0280599cu, self);
            if (res_4 == 0) {
                return 0.0f;
            } else {
                if (static_cast<s32>(static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u))) == 1) {
                    return 0.0f;
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u))) != -1) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x5u;
                        const f32 val_5 = botw::abi::call<f32>(0x02805a48u, self, local_buf.ptr());
                        return val_5;
                    } else {
                        const u32 res_6 = botw::abi::call<u32>(0x02805bfcu, self);
                        if (res_6 != 0) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x5u;
                            const f32 val_7 =
                                botw::abi::call<f32>(0x02805a48u, self, local_buf.ptr());
                            return val_7;
                        } else {
                            return 0.0f;
                        }
                    }
                }
            }
        }
    }
}

f32 helperStack_PriestBossActorNormalMode_02805cec(void* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x028058c0u, self);
    if (res != 0) {
        return 0.0f;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02805864u, self);
        if (res_2 != 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x6u;
            const f32 val_3 = botw::abi::call<f32>(0x02805a48u, self, local_buf.ptr());
            return val_3;
        } else {
            const u32 res_4 = botw::abi::call<u32>(0x0280599cu, self);
            if (res_4 == 0) {
                return 0.0f;
            } else {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u)) != 0) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x6u;
                    const f32 val_5 = botw::abi::call<f32>(0x02805a48u, self, local_buf.ptr());
                    return val_5;
                } else {
                    return 0.0f;
                }
            }
        }
    }
}

u32 helperStack_PriestBossActorNormalMode_02806f90(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02805924u, self);
    if (res == 0) {
        return 0x0u;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x027fe888u, self);
        if (res_2 == 0) {
            return 0x0u;
        } else {
            botw::abi::call<void>(0x0378dca0u, local_buf.ptr());
            fieldAt<u8>(local_buf.ptr(), 0x10u) = static_cast<u8>(0x0u);
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = 0.0f;
            botw::abi::call<void>(0x0378dce8u, local_buf.ptr(),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = 10000.0f;
            auto* res_3 = botw::abi::call<void*>(0x027fe888u, self);
            const u32 res_4 = botw::abi::call<u32>(
                0x02a264fcu, (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u),
                local_buf.ptr(), static_cast<u32>(fieldAt<be<u32>>(res_3, 0x78u)));
            botw::abi::call<void>(0x0378da14u, local_buf.ptr());
            return res_4;
        }
    }
}

void helperStack_PriestBossActorNormalMode_02807670(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* res = botw::abi::call<void*>(0x027fe888u, self);
    if (res != 0) {
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res, 0x28u))) != 3)) {
            const u32 res_2 = botw::abi::call<u32>(0x02b48700u, res,
                                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x90u)));
            if (res_2 == 0) {
                const u32 res_3 = botw::abi::call<u32>(0x02806e78u, self);
                fieldAt<be<u32>>(self, 0xd4u) = res_3;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
                botw::abi::call<void>(0x0280662cu, self, local_buf.ptr());
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x0280740cu, self);
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u) = res_4;
                botw::abi::call<void>(0x02806f90u, self);
                const u32 res_5 = botw::abi::call<u32>(0x02806e78u, self);
                fieldAt<be<u32>>(self, 0xd4u) = res_5;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xcu;
                botw::abi::call<void>(0x0280662cu, self, local_buf.ptr());
            }
        }
    }
}

u32 helperStack_PriestBossEyeBeam_028167d0(void* self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0xa4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xfu;
    botw::abi::call<void>(0x034cc1f8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x4u;
    botw::abi::call<void>(0x034c9b4cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    botw::abi::call<void>(0x034c9df4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x5cu) = 0x0u;
    const u32 res =
        botw::abi::call<u32>(0x037a7f44u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                             rodataStr<0x1013d438u>("Body"), rodataStr<0x1013d434u>("Hat"));
    if (res == 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x034cc2ccu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x2u);
        return res_2;
    } else {
        const u32 res_4 =
            botw::abi::call<u32>(0x034cc2d8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x034cc278u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x2u);
        return res_4;
    }
}

void helperStack_PriestBossEyeBeamFourth_02817b40(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0281797cu, self);
    if (res != 0) {
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
        botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
        const u32 res_2 = botw::abi::call<u32>(0x02d3eb38u, local_buf.ptr());
        if (res_2 != 0) {
            fieldAt<u8>(self, 0xa1u) = static_cast<u8>(0x1u);
        }
        fieldAt<u8>(self, 0xa0u) = static_cast<u8>(0x1u);
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
    }
}

void helperStack_PriestBossEyeBeamStandAim_02818e6c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28199e4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013d9d0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1013d9dcu>("\350\277\221\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2819a80u, 0x0u);
}

void helperStack_PriestBossFastWarpAttack_0281af58(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x02c1a484u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    virtualCall<void>(self, 0xcu, 34u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x281b3b4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013de60u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x58u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1013de6cu>("\347\247\273\345\213\225\351\226\213\345\247\213"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x281b450u, 0x0u);
}

void helperStack_PriestBossIronBall_02824a98(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x1013f5d8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x1013f5dcu>());
    botw::abi::call<void>(
        0x0370f324u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x47u,
        0x0u, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
}

void helperStack_PriestBossIronBall_02825b3c(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x1013f5e0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x1013f5e4u>());
    const u32 res = botw::abi::call<u32>(
        0x0370f324u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x34u,
        0x0u, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
    if (res == 0) {
        botw::abi::call<void>(0x02825874u, self);
        return;
    } else {
        botw::abi::call<void>(0x028255acu, self);
        return;
    }
}

void helperStack_PriestBossIronBallRoot_02828118(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xeu;
        const u32 res = botw::abi::call<u32>(0x034b9fb0u, 0x0u, local_buf.ptr());
        const u32 res_2 = botw::abi::call<u32>(
            0x03487148u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_2;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = res_2;
        botw::abi::call<void>(
            0x034877bcu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), res);
    }
}

void helperStack_PriestBossIronBallRoot_028284fc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        const u32 res = botw::abi::call<u32>(
            0x03487148u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = res;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res;
        botw::abi::call<void>(
            0x034877bcu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            local_buf.ptr(), 0x0u);
    }
}

void helperStack_PriestBossPhaseFourth_0283836c() {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0351a68cu);
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
        botw::abi::call<void>(0x035313a4u, res, local_buf.ptr());
    }
}

void helperStack_PriestBossShadowCloneThrow_0283e0b4(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10142f8cu>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10142f90u>());
    botw::abi::call<void>(
        0x0370f324u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)), 0x47u,
        0x0u, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
}

void helperStack_PriestBossWalkAttack_02841e34(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2842c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10143964u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014395cu>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2842d34u, 0x0u);
}

void helperStack_PriestBossWalkAttack_02841edc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2842c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10143978u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10143970u>("\345\276\205\346\251\237"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2842d34u, 0x0u);
}

void helperStack_PriestBossWalkAttack_028421ec(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x02842120u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2842c98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014398cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10143984u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2842d34u, 0x0u);
}

void helperStack_PriestBossWalkAttack_02842298(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x101438f0u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x101438f4u>());
        botw::abi::call<void>(
            0x0370f324u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x2eu, 0x0u, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
    }
}

u32 helperStack_PriestBossWalkAttack_028422fc(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0) {
        return 0x0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x101438f8u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x101438fcu>());
        const u32 res = botw::abi::call<u32>(
            0x0370f324u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x3u, param_b, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
        if (res == 0) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}

u32 helperStack_PriestBossWalkAttack_0284243c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0) {
        return 0x0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10143900u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10143904u>());
        const u32 res = botw::abi::call<u32>(
            0x0370f324u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x3u, param_b, 0x0u, 0x0u, local_buf.ptr(), 0x1u);
        if (res == 0) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}

void helperStack_PullOutTree_02844ce0(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28459c4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x02844b44u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10143ff8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10143ff0u>("\345\233\236\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2845a60u, 0x0u);
}

void helperStack_PullOutTree_02844d94(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28459c4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x02844b44u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014400cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10144004u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2845a60u, 0x0u);
}

void helperStack_PullOutTree_02845094(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28459c4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x02844b44u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10144038u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10144044u>("\347\224\237\346\210\220\345\276\205\346\251\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2845a60u, 0x0u);
}

void helperStack_RailMoveObject_0284709c(void* self) {
    botw::GuestLocal<LocalStorage<0x6b0u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x2847244u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0)) {
        botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014434cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10144358u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10144344u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x28472e0u, 0x0u);
}

void helperStack_RailMoveObject_02847680(void* self) {
    botw::GuestLocal<LocalStorage<0x6b0u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x28485d4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) == 0)) {
        botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        botw::abi::call<void>(0x0314e300u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101444e4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101444f0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101444dcu>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                          0x34u, 0x2848670u, 0x0u);
}

void helperStack_RailMoveRemains_02849e00(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x033a5e98u, static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)));
    if (res == 0) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x284a9a8u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    } else {
        auto* res_2 = botw::abi::call<void*>(0x033a6198u);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(fieldAt<be<f32>>(res_2, 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(fieldAt<be<f32>>(res_2, 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(fieldAt<be<f32>>(res_2, 0x8u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x284a9a8u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10144928u;
    botw::abi::call<void>(
        0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0xffffffffu,
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10144934u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10144940u>("\344\270\200\346\231\202\345\201\234\346\255\242"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x284aa44u, 0x0u);
}

void helperStack_RailMoveRndIgnrStopPlayAS_0284b6dc(u32 self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x284b868u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10144e58u;
    virtualCall<void>(param_b, 0x4u, 2u);
    botw::abi::call<void>(0x030ec604u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)), local_buf.ptr(), 0x0u,
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10144e64u>("\357\274\241\357\274\263\345\206\215\347\224\237"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x284b904u, 0x0u);
}

void helperStack_RailMoveRndIgnrStopPlayAS_0284b7a8(u32 self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* res = botw::abi::call<void*>(0x0284b6a4u, self);
    if (res == 0) {
        botw::abi::call<void>(0x02848954u, self);
        return;
    } else {
        fieldAt<gptr<void>>(local_buf.ptr(), 0x0u) = res;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        if (fieldAt<u8>(res, 0x0u) == botw::global_at<u8, 0x10263a00u>()) {
            botw::abi::call<void>(0x02848954u, self);
            return;
        } else {
            botw::abi::call<void>(0x0284b6dcu, self, local_buf.ptr());
            return;
        }
    }
}

void helperStack_RailMoveWithClose_0284bc78(u32 self, u32 param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x284c22cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10145010u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10145034u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10145004u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_c,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014501cu>(
            "\343\203\254\343\203\274\343\203\253\343\201\253\345\220\221\343\201\213\343\201\206"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x284c2c8u, 0x0u);
}

void helperStack_RangeObstacleCheck_0284f7ec(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x38u) = 0xau;
    fieldAt<be<u32>>(self, 0x3cu) = 0xfu;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2850004u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10145f38u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10145f44u>("\343\203\254\343\203\263\343\202\270\345\244\226"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28500a0u, 0x0u);
}

void helperStack_RangeObstacleCheck_0284f8a4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x38u) = 0xau;
    fieldAt<be<u32>>(self, 0x3cu) = 0xfu;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2850004u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10145f54u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10145f60u>("\343\203\254\343\203\263\343\202\270\345\206\205"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28500a0u, 0x0u);
}

void helperStack_RangeSelectAction_02851314(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x285176cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101462f4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10146300u>("\350\277\221\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2851808u, 0x0u);
}

void helperStack_RangeSelectAction_028513bc(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x285176cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014630cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10146318u>("\344\270\255\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2851808u, 0x0u);
}

void helperStack_RangeSelectAction_02851464(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x285176cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10146324u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10146330u>("\351\201\240\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2851808u, 0x0u);
}

void helperStack_RangeSelectTwoAction_02851ca8(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2851f5cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101464dcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101464e8u>("\350\277\221\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2851ff8u, 0x0u);
}

void helperStack_RangeSelectTwoAction_02851d50(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2851f5cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101464f4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10146500u>("\351\201\240\350\267\235\351\233\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2851ff8u, 0x0u);
}

void helperStack_ReflectableEscape_028561d8(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2856fecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10146ee8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10146ee0u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2857088u, 0x0u);
}

void helperStack_ReflectableEscape_028562f0(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2856fecu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10146f00u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10146ef8u>("\345\217\215\350\273\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2857088u, 0x0u);
}

u32 helperStack_RemainElectricCannonRoot_0285accc(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    const u32 res = botw::abi::call<u32>(0x02d3f234u, local_buf.ptr());
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
    if (res != 0) {
        return 0x0u;
    } else {
        auto* res_2 = botw::abi::call<void*>(0x02b62a40u);
        if (!((static_cast<f32>(fieldAt<be<f32>>(res_2, 0x4u)) -
               static_cast<f32>(
                   fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))) > 0.0f)) {
            const u32 res_3 = botw::abi::call<u32>(0x02715330u, self);
            return res_3;
        } else {
            return 0x0u;
        }
    }
}

void helperStack_RemainsFireBattleMove_0285ce18(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x10u) =
        (static_cast<u32>(fieldAt<be<u32>>(
             rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)), 0x10u)) |
         0x40u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x285d610u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0285cdd4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101480e8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101480e0u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x285d6acu, 0x0u);
}

void helperStack_RemainsFireBattleStepSelector_0285f248(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x286132cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10148678u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014866cu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), 0xffffffffu, 120.0f);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10148664u>("\345\201\234\346\255\242"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28613c8u, 0x0u);
}

void helperStack_RemainsRoot_0286322c(void* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (!(fieldAt<u8>(self, 0x28u) == 0)) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        botw::abi::call<void>(
            0x0247ddd0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)),
            local_buf.ptr());
    }
}

void helperStack_RemainsWaterBattleRoot_02863ee0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<u8>(self, 0x6du) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x40u) = 0.0f;
    fieldAt<be<f32>>(self, 0x3cu) = 0.0f;
    fieldAt<be<f32>>(self, 0x44u) = 0.0f;
    fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x64u) = -1.0f;
    fieldAt<be<f32>>(self, 0x5cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<f32>>(self, 0x60u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    auto* res = botw::abi::call<void*>(0x028638fcu, self);
    if (res != 0) {
        fieldAt<u8>(res, 0x18u) = static_cast<u8>(0x1u);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2864a98u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10148f98u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10148fa8u>("\343\203\221\343\202\252\343\203\274\343\203\263"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2864b34u, 0x0u);
}

void helperStack_RemainsWaterBulletController_028665a4(u32 self) {
    botw::GuestLocal<LocalStorage<0x680u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x28680a0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10149310u>("\350\252\230\345\260\216\345\274\276\347\231\272\345\260\204"),
        local_buf.ptr());
    botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x286813cu, 0x0u);
}

void helperStack_RemainsWaterBulletController_02866628(u32 self) {
    botw::GuestLocal<LocalStorage<0x680u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x28680a0u);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10149320u>("\351\255\232\351\233\267\347\231\272\345\260\204"),
        local_buf.ptr());
    botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x286813cu, 0x0u);
}

void helperStack_RemainsWaterChaseBulletRoot_028686e4(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)
        return;
    if (param_b == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x3u;
        botw::abi::call<void>(
            0x034878b0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
        botw::abi::call<void>(
            0x0348792cu,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            local_buf.ptr());
        return;
    }
}

void helperStack_RemainsWaterChaseBulletRoot_02868748(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x286a430u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10149644u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x28u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014963cu>("\345\276\251\346\264\273"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x286a4ccu, 0x0u);
}

void helperStack_RemainsWaterNormal_0286aa94(u32 self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x286afb0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101498e8u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x101498f8u>("\343\203\221\343\202\252\343\203\274\343\203\263"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x286b04cu, 0x0u);
}

u32 helperStack_RemainsWaterWeakPointRoot_0286c1d8(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0286be54u);
    if (res == 0) {
        return 0x0u;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xfcu)) !=
            0) {
            return 0x0u;
        } else {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                const u32 res_2 = botw::abi::call<u32>(0x02d41c94u, local_buf.ptr());
                if (res_2 == 0) {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
                    return 0x1u;
                } else {
                    const u32 res_3 = botw::abi::call<u32>(0x02d3fb60u, local_buf.ptr());
                    if (res_3 == 0) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
                        return 0x1u;
                    } else {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
                        return 0x0u;
                    }
                }
            } else {
                if ((static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)),
                                          0x0u)) &
                     0x20000u) == 0) {
                    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
                    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                    const u32 res_4 = botw::abi::call<u32>(0x02d41c94u, local_buf.ptr());
                    if (res_4 == 0) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
                        return 0x1u;
                    } else {
                        const u32 res_5 = botw::abi::call<u32>(0x02d3fb60u, local_buf.ptr());
                        if (res_5 == 0) {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
                            return 0x1u;
                        } else {
                            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
                            return 0x0u;
                        }
                    }
                } else {
                    return 0x0u;
                }
            }
        }
    }
}

void helperStack_RemainsWindBatteryAttack_0286d020(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x286dc24u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10149fccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10149fd8u>("\343\203\201\343\203\243\343\203\274\343\202\270"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x286dcc0u, 0x0u);
}

void helperStack_RemainsWindBatteryRoot_0286fc74(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28704d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014a278u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x74u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014a270u>("\350\277\275\350\267\241"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(self, 0x20u) = 0x0u;
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x1u);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x287056cu, 0x0u);
}

void helperStack_RodEnemyFindPlayer_02875f84(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2876ae4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014b5c8u;
    const u32 res =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014b5b8u>("\343\203\255\343\203\203\343\203\211\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2876b80u, 0x0u);
}

void helperStack_SafeMoveAroundTarget_0287aca0(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287b574u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0287a54cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014c1b0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014c1a8u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287b610u, 0x0u);
}

void helperStack_SandwormAttackMove_0287c558(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x287d4c0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014c5dcu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x38u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014c5e8u>("\346\224\273\346\222\203\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x287d55cu, 0x0u);
}

void helperStack_SandwormAttackMove_0287c6dc(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0287c64cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287d4c0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014c600u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014c5f8u>("\351\233\242\350\204\261"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287d55cu, 0x0u);
}

void helperStack_SandwormBattle_0287df24(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287e884u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0287dcbcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014c81cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014c828u>("\346\210\246\351\227\230\346\224\273\346\222\203"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287e920u, 0x0u);
}

void helperStack_SandwormBattle_0287dff8(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287e884u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    botw::abi::call<void>(0x0287dcbcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014c83cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014c848u>("\346\210\246\351\227\230\346\272\226\345\202\231"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x287e920u, 0x0u);
}

void helperStack_SandwormCircleMoveTarget_0287f93c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x8u));
    botw::abi::call<void>(0x0287f870u, self, local_buf.ptr(), param_b, 3.5999999f);
}

void helperStack_SandwormCircleMoveTarget_02880188(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0287fad4u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28821b8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014cd00u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014cd0cu>("\351\201\240\343\201\226\343\201\213\343\202\212"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2882254u, 0x0u);
}

void helperStack_SandwormFindTarget_02882b84(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    auto* res = botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2883430u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014cf50u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014cf48u>("\345\250\201\345\232\207"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28834ccu, 0x0u);
}

void helperStack_SandwormFindTarget_02882c4c(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    auto* res = botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2883430u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014cf64u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014cf5cu>("\346\210\246\351\227\230"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28834ccu, 0x0u);
}

void helperStack_SandwormNavSearchWait_028840e0(u32 self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x02883f5cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2884750u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014d370u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014d368u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x28847ecu, 0x0u);
}

void helperStack_SandwormNoticeSound_02885950(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288728cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014d7ccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014d7d8u>("\346\214\257\343\202\212\345\220\221\343\201\215"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2887328u, 0x0u);
}

void helperStack_SandwormNoticeSound_02885b84(void* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1014d7f0u;
    const u32 res =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (res != 0) {
        if (!(fieldAt<u8>(self, 0x41u) != 0)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
            if (!((((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)) -
                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                    (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)) -
                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))) +
                   ((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)) -
                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))) *
                    (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu)) -
                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u))))) >
                  (static_cast<f32>(
                       fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) *
                   static_cast<f32>(
                       fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) {
                botw::abi::call<void>(0x02885b20u, self);
            }
        }
    }
}

void helperStack_SandwormNoticeSound_02885c6c(void* self) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0x0u);
    fieldAt<u8>(self, 0x41u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(0x02885b84u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288728cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014d800u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014d7f8u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2887328u, 0x0u);
}

void helperStack_SandwormNoticeSound_02885e6c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288728cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014d844u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x5cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014d834u>("\346\224\273\346\222\203\345\276\214\345\247\213\346\234\253"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2887328u, 0x0u);
}

void helperStack_SandwormNoticeSound_02886044(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x02885a2cu, self);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x68u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288728cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014d854u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1014d860u>("\350\246\213\345\244\261\343\201\204"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2887328u, 0x0u);
}

void helperStack_SelfXRotSelector_0288d69c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e6d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014ee34u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x28u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1014ee40u>("\346\224\273\346\222\203\345\211\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e76cu, 0x0u);
}

void helperStack_SelfXRotSelector_0288d84c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e6d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014ee58u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x28u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014ee50u>("\346\224\273\346\222\203"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e76cu, 0x0u);
}

void helperStack_SelfXRotSelector_0288d8f4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e6d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014ee64u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x28u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014ee70u>(
            "\346\224\273\346\222\203\343\203\222\343\203\203\343\203\210\345\276\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e76cu, 0x0u);
}

void helperStack_SelfXRotSelector_0288d99c(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e6d0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014ee84u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x28u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x1014ee90u>(
            "\346\224\273\346\222\203\343\203\217\343\202\272\343\203\254\345\276\214"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x288e76cu, 0x0u);
}

void helperStack_SetTargetPosForAngryKokko_0289b8a4(void* self) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x289bfe4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015207cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10152088u>("\351\200\232\351\201\216\347\247\273\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x289c080u, 0x0u);
}

u32 helperStack_ShootingEnemyBattle_0289d8a8(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    const u32 res = botw::abi::call<u32>(
        0x03191ca8u, local_buf.ptr(), 0.100000001f,
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)));
    return ((res ^ 0x1u) & 0xffu);
}

void helperStack_ShootingEnemyFindPlayer_0289e998(void* self) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289fcfcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    auto* res = botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101527e8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101527f4u>("\351\232\240\343\202\214\343\202\213"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289fd98u, 0x0u);
}

BOTW_EXPORT(0x0274650c, &helperStack_LynelNavMoveTarget_0274650c);
BOTW_EXPORT(0x02746564, &helperStack_LynelNavMoveTarget_02746564);
BOTW_EXPORT(0x027469d0, &helperStack_LynelNavMoveTarget_027469d0);
BOTW_EXPORT(0x02746a78, &helperStack_LynelNavMoveTarget_02746a78);
BOTW_EXPORT(0x027478c8, &helperStack_LynelNormal_027478c8);
BOTW_EXPORT(0x02748170, &helperStack_LynelNoticeAttacked_02748170);
BOTW_EXPORT(0x027496e8, &helperStack_LynelOnNoNavMeshPos_027496e8);
BOTW_EXPORT(0x02749798, &helperStack_LynelOnNoNavMeshPos_02749798);
BOTW_EXPORT(0x02749848, &helperStack_LynelOnNoNavMeshPos_02749848);
BOTW_EXPORT(0x0274b2a4, &helperStack_LynelRecognizeTarget_0274b2a4);
BOTW_EXPORT(0x0274b5a0, &helperStack_LynelRecognizeTarget_0274b5a0);
BOTW_EXPORT(0x0274b8c8, &helperStack_LynelRecognizeTarget_0274b8c8);
BOTW_EXPORT(0x0274bb28, &helperStack_LynelRecognizeTarget_0274bb28);
BOTW_EXPORT(0x0274bbdc, &helperStack_LynelRecognizeTarget_0274bbdc);
BOTW_EXPORT(0x0274eb7c, &helperStack_LynelRepeatAttack_0274eb7c);
BOTW_EXPORT(0x02754c8c, &helperStack_LynelTackleMove_02754c8c);
BOTW_EXPORT(0x02754d34, &helperStack_LynelTackleMove_02754d34);
BOTW_EXPORT(0x0276a8b0, &helperStack_MoriblinSpearBattle_0276a8b0);
BOTW_EXPORT(0x0276ab60, &helperStack_MoriblinSpearBattle_0276ab60);
BOTW_EXPORT(0x0276b0b8, &helperStack_MoriblinSpearBattle_0276b0b8);
BOTW_EXPORT(0x0276b39c, &helperStack_MoriblinSpearBattle_0276b39c);
BOTW_EXPORT(0x0276c9e8, &helperStack_MoriblinSpearNearBattle_0276c9e8);
BOTW_EXPORT(0x0276caac, &helperStack_MoriblinSpearNearBattle_0276caac);
BOTW_EXPORT(0x0276cb9c, &helperStack_MoriblinSpearNearBattle_0276cb9c);
BOTW_EXPORT(0x0276db40, &helperStack_MoriblinSpearNearBattle_0276db40);
BOTW_EXPORT(0x0276dd08, &helperStack_MoriblinSpearNearBattle_0276dd08);
BOTW_EXPORT(0x027700c0, &helperStack_MotorcycleRoot_027700c0);
BOTW_EXPORT(0x02774bd4, &helperStack_MoveAroundTarget_02774bd4);
BOTW_EXPORT(0x02775950, &helperStack_MoveLOSFeedback_02775950);
BOTW_EXPORT(0x0277aa64, &helperStack_MoveToCameraFrontXZ_0277aa64);
BOTW_EXPORT(0x0277ad18, &helperStack_MoveToCameraFrontXZ_0277ad18);
BOTW_EXPORT(0x0277b280, &helperStack_MoveToCameraFrontXZ_0277b280);
BOTW_EXPORT(0x0277dc08, &helperStack_NavMeshTurnAwayFromHitPos_0277dc08);
BOTW_EXPORT(0x0277dde0, &helperStack_NavMeshTurnAwayFromHitPos_0277dde0);
BOTW_EXPORT(0x02781470, &helperStack_NavMoveTarget_02781470);
BOTW_EXPORT(0x027819f4, &helperStack_NavMoveTarget_027819f4);
BOTW_EXPORT(0x02784c34, &helperStack_NavMoveTargetWithJumpWater_02784c34);
BOTW_EXPORT(0x0278528c, &helperStack_NavMoveTargetWithJumpWater_0278528c);
BOTW_EXPORT(0x02785d50, &helperStack_NavViewMove_02785d50);
BOTW_EXPORT(0x02785fbc, &helperStack_NavViewMove_02785fbc);
BOTW_EXPORT(0x0278cc9c, &helperStack_NPCAttack_0278cc9c);
BOTW_EXPORT(0x027945bc, &helperStack_NPCChasePlayerBlueFire_027945bc);
BOTW_EXPORT(0x02795c88, &helperStack_NPCClerkRoot_02795c88);
BOTW_EXPORT(0x0279b948, &helperStack_NPCConfrontEnemy_0279b948);
BOTW_EXPORT(0x0279c9f0, &helperStack_NPCConfrontEnemy_0279c9f0);
BOTW_EXPORT(0x027a9708, &helperStack_NPCMamonoShopRoot_027a9708);
BOTW_EXPORT(0x027b0cd0, &helperStack_NpcMoveToAnchor_027b0cd0);
BOTW_EXPORT(0x027c09bc, &helperStack_NPCRoot_027c09bc);
BOTW_EXPORT(0x027c1b24, &helperStack_NPCRoot_027c1b24);
BOTW_EXPORT(0x027c2028, &helperStack_NPCRoot_027c2028);
BOTW_EXPORT(0x027d2c1c, &helperStack_NPCTravelerRoot_027d2c1c);
BOTW_EXPORT(0x027d2d40, &helperStack_NPCTravelerRoot_027d2d40);
BOTW_EXPORT(0x027d2e8c, &helperStack_NPCTravelerRoot_027d2e8c);
BOTW_EXPORT(0x027d32a8, &helperStack_NPCTravelerRoot_027d32a8);
BOTW_EXPORT(0x027d8e38, &helperStack_OctarockHideEscape_027d8e38);
BOTW_EXPORT(0x027ddde8, &helperStack_OctarockServiceHideWait_027ddde8);
BOTW_EXPORT(0x027de27c, &helperStack_OctarockServiceHideWait_027de27c);
BOTW_EXPORT(0x027e12bc, &helperStack_OnCliffEnemyBattle_027e12bc);
BOTW_EXPORT(0x027e1524, &helperStack_OnCliffEnemyBattle_027e1524);
BOTW_EXPORT(0x027e2420, &helperStack_OnCliffSurfaceSelect_027e2420);
BOTW_EXPORT(0x027e4c64, &helperStack_OutOfScreen_027e4c64);
BOTW_EXPORT(0x027f1e6c, &helperStack_PreyNormal_027f1e6c);
BOTW_EXPORT(0x027fc0f0, &helperStack_PreyRoot_027fc0f0);
BOTW_EXPORT(0x027fcfe8, &helperStack_PreyRoot_027fcfe8);
BOTW_EXPORT(0x027fd60c, &helperStack_PreyRoot_027fd60c);
BOTW_EXPORT(0x02801168, &helperStack_PriestBossActorGiantFouthRoot_02801168);
BOTW_EXPORT(0x02801e94, &helperStack_PriestBossActorGiantRoot_02801e94);
BOTW_EXPORT(0x02801f7c, &helperStack_PriestBossActorGiantRoot_02801f7c);
BOTW_EXPORT(0x02805c40, &helperStack_PriestBossActorNormalMode_02805c40);
BOTW_EXPORT(0x02805cec, &helperStack_PriestBossActorNormalMode_02805cec);
BOTW_EXPORT(0x02806f90, &helperStack_PriestBossActorNormalMode_02806f90);
BOTW_EXPORT(0x02807670, &helperStack_PriestBossActorNormalMode_02807670);
BOTW_EXPORT(0x028167d0, &helperStack_PriestBossEyeBeam_028167d0);
BOTW_EXPORT(0x02817b40, &helperStack_PriestBossEyeBeamFourth_02817b40);
BOTW_EXPORT(0x02818e6c, &helperStack_PriestBossEyeBeamStandAim_02818e6c);
BOTW_EXPORT(0x0281af58, &helperStack_PriestBossFastWarpAttack_0281af58);
BOTW_EXPORT(0x02824a98, &helperStack_PriestBossIronBall_02824a98);
BOTW_EXPORT(0x02825b3c, &helperStack_PriestBossIronBall_02825b3c);
BOTW_EXPORT(0x02828118, &helperStack_PriestBossIronBallRoot_02828118);
BOTW_EXPORT(0x028284fc, &helperStack_PriestBossIronBallRoot_028284fc);
BOTW_EXPORT(0x0283836c, &helperStack_PriestBossPhaseFourth_0283836c);
BOTW_EXPORT(0x0283e0b4, &helperStack_PriestBossShadowCloneThrow_0283e0b4);
BOTW_EXPORT(0x02841e34, &helperStack_PriestBossWalkAttack_02841e34);
BOTW_EXPORT(0x02841edc, &helperStack_PriestBossWalkAttack_02841edc);
BOTW_EXPORT(0x028421ec, &helperStack_PriestBossWalkAttack_028421ec);
BOTW_EXPORT(0x02842298, &helperStack_PriestBossWalkAttack_02842298);
BOTW_EXPORT(0x028422fc, &helperStack_PriestBossWalkAttack_028422fc);
BOTW_EXPORT(0x0284243c, &helperStack_PriestBossWalkAttack_0284243c);
BOTW_EXPORT(0x02844ce0, &helperStack_PullOutTree_02844ce0);
BOTW_EXPORT(0x02844d94, &helperStack_PullOutTree_02844d94);
BOTW_EXPORT(0x02845094, &helperStack_PullOutTree_02845094);
BOTW_EXPORT(0x0284709c, &helperStack_RailMoveObject_0284709c);
BOTW_EXPORT(0x02847680, &helperStack_RailMoveObject_02847680);
BOTW_EXPORT(0x02849e00, &helperStack_RailMoveRemains_02849e00);
BOTW_EXPORT(0x0284b6dc, &helperStack_RailMoveRndIgnrStopPlayAS_0284b6dc);
BOTW_EXPORT(0x0284b7a8, &helperStack_RailMoveRndIgnrStopPlayAS_0284b7a8);
BOTW_EXPORT(0x0284bc78, &helperStack_RailMoveWithClose_0284bc78);
BOTW_EXPORT(0x0284f7ec, &helperStack_RangeObstacleCheck_0284f7ec);
BOTW_EXPORT(0x0284f8a4, &helperStack_RangeObstacleCheck_0284f8a4);
BOTW_EXPORT(0x02851314, &helperStack_RangeSelectAction_02851314);
BOTW_EXPORT(0x028513bc, &helperStack_RangeSelectAction_028513bc);
BOTW_EXPORT(0x02851464, &helperStack_RangeSelectAction_02851464);
BOTW_EXPORT(0x02851ca8, &helperStack_RangeSelectTwoAction_02851ca8);
BOTW_EXPORT(0x02851d50, &helperStack_RangeSelectTwoAction_02851d50);
BOTW_EXPORT(0x028561d8, &helperStack_ReflectableEscape_028561d8);
BOTW_EXPORT(0x028562f0, &helperStack_ReflectableEscape_028562f0);
BOTW_EXPORT(0x0285accc, &helperStack_RemainElectricCannonRoot_0285accc);
BOTW_EXPORT(0x0285ce18, &helperStack_RemainsFireBattleMove_0285ce18);
BOTW_EXPORT(0x0285f248, &helperStack_RemainsFireBattleStepSelector_0285f248);
BOTW_EXPORT(0x0286322c, &helperStack_RemainsRoot_0286322c);
BOTW_EXPORT(0x02863ee0, &helperStack_RemainsWaterBattleRoot_02863ee0);
BOTW_EXPORT(0x028665a4, &helperStack_RemainsWaterBulletController_028665a4);
BOTW_EXPORT(0x02866628, &helperStack_RemainsWaterBulletController_02866628);
BOTW_EXPORT(0x028686e4, &helperStack_RemainsWaterChaseBulletRoot_028686e4);
BOTW_EXPORT(0x02868748, &helperStack_RemainsWaterChaseBulletRoot_02868748);
BOTW_EXPORT(0x0286aa94, &helperStack_RemainsWaterNormal_0286aa94);
BOTW_EXPORT(0x0286c1d8, &helperStack_RemainsWaterWeakPointRoot_0286c1d8);
BOTW_EXPORT(0x0286d020, &helperStack_RemainsWindBatteryAttack_0286d020);
BOTW_EXPORT(0x0286fc74, &helperStack_RemainsWindBatteryRoot_0286fc74);
BOTW_EXPORT(0x02875f84, &helperStack_RodEnemyFindPlayer_02875f84);
BOTW_EXPORT(0x0287aca0, &helperStack_SafeMoveAroundTarget_0287aca0);
BOTW_EXPORT(0x0287c558, &helperStack_SandwormAttackMove_0287c558);
BOTW_EXPORT(0x0287c6dc, &helperStack_SandwormAttackMove_0287c6dc);
BOTW_EXPORT(0x0287df24, &helperStack_SandwormBattle_0287df24);
BOTW_EXPORT(0x0287dff8, &helperStack_SandwormBattle_0287dff8);
BOTW_EXPORT(0x0287f93c, &helperStack_SandwormCircleMoveTarget_0287f93c);
BOTW_EXPORT(0x02880188, &helperStack_SandwormCircleMoveTarget_02880188);
BOTW_EXPORT(0x02882b84, &helperStack_SandwormFindTarget_02882b84);
BOTW_EXPORT(0x02882c4c, &helperStack_SandwormFindTarget_02882c4c);
BOTW_EXPORT(0x028840e0, &helperStack_SandwormNavSearchWait_028840e0);
BOTW_EXPORT(0x02885950, &helperStack_SandwormNoticeSound_02885950);
BOTW_EXPORT(0x02885b84, &helperStack_SandwormNoticeSound_02885b84);
BOTW_EXPORT(0x02885c6c, &helperStack_SandwormNoticeSound_02885c6c);
BOTW_EXPORT(0x02885e6c, &helperStack_SandwormNoticeSound_02885e6c);
BOTW_EXPORT(0x02886044, &helperStack_SandwormNoticeSound_02886044);
BOTW_EXPORT(0x0288d69c, &helperStack_SelfXRotSelector_0288d69c);
BOTW_EXPORT(0x0288d84c, &helperStack_SelfXRotSelector_0288d84c);
BOTW_EXPORT(0x0288d8f4, &helperStack_SelfXRotSelector_0288d8f4);
BOTW_EXPORT(0x0288d99c, &helperStack_SelfXRotSelector_0288d99c);
BOTW_EXPORT(0x0289b8a4, &helperStack_SetTargetPosForAngryKokko_0289b8a4);
BOTW_EXPORT(0x0289d8a8, &helperStack_ShootingEnemyBattle_0289d8a8);
BOTW_EXPORT(0x0289e998, &helperStack_ShootingEnemyFindPlayer_0289e998);

} // namespace uking::ai
