// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_MoveToTargetCollisionFeedback_0277c240(ksys::act::ai::Ai* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<u32>>(self, 0x60u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    fieldAt<be<u32>>(self, 0x64u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x4u));
    fieldAt<be<u32>>(self, 0x68u) =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277cf18u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012af48u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x60u), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1012af40u>("\347\247\273\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<f32>>(self, 0x6cu) = 1.0f;
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x277cfb4u, 0x0u);
}

void calc_NormalHumanEquipableShield_027886d4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 5u);
    if (res_2 != 0) {
        const u32 res_3 = botw::abi::call<u32>(0x027885dcu, self);
        if (res_3 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1012ca64u;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (!((res_4 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1012ca64u>(
                        "\347\233\276\350\243\205\345\202\231\344\270\215\350\203\275"),
                    0x0u);
            }
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012ca54u;
            const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (!((res_5 ^ 0x1u) == 0)) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1012ca54u>(
                        "\347\233\276\350\243\205\345\202\231\345\217\257\350\203\275"),
                    0x0u);
            }
        }
    }
}

void calc_NPCReturnRestPosRoot_027b5dbc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6f4u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10130770u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
        if (res_3 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = 0x10130778u;
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
            if (res_4 != 0) {
                botw::abi::call<void>(0x030ea2ccu, self);
            }
            return;
        } else {
            botw::abi::call<void>(0x037985e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
            botw::abi::call<void>(0x037cd9b8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x10549df4u,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x10549de8u);
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = 0.0f;
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
                (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)) *
                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = 0.0f;
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  0x20u, 0x34u, 0x27b619cu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x6f0u) = 0x0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10130780u;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                                  0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013078cu;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                                  0xffffffffu);
            botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10130778u>("Turn"),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  0x20u, 0x34u, 0x27b6238u, 0x0u);
            return;
        }
    } else {
        const u32 res_5 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_5 == 0)
            return;
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = 0x10130770u;
        const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
        if (res_6 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x30u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = 0x10130778u;
            const u32 res_7 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
            if (res_7 != 0) {
                botw::abi::call<void>(0x030ea2ccu, self);
            }
            return;
        } else {
            botw::abi::call<void>(0x037985e0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x40u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u));
            botw::abi::call<void>(0x037cd9b8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x34u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x10549df4u,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x10549de8u);
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = 0.0f;
            fieldAt<be<f32>>(local_buf.ptr(), 0x18u) =
                (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)) *
                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = 0.0f;
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  0x20u, 0x34u, 0x27b619cu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x6f0u) = 0x0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10130780u;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                                  0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013078cu;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                                  0xffffffffu);
            botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10130778u>("Turn"),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x70u),
                                  0x20u, 0x34u, 0x27b6238u, 0x0u);
            return;
        }
    }
}

void enter_NPCSearch_027c6170(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0x0u);
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x27c7098u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131d24u;
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                              local_buf.ptr(), 0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131d18u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x10131d3cu>("\343\203\227\343\203\254\343\202\244\343\203"
                                                     "\244\343\203\274\347\231\272\350\246\213"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x27c7134u, 0x0u);
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x27c7098u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131d30u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                              0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10131d18u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x10131d54u>("\351\237\263\346\260\227\343\201\245\343\201\215"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x27c7134u, 0x0u);
    }
}

void enter_PlayerSetTarget_027e9478(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    const u32 res = botw::abi::call<u32>(0x02b62ba8u);
    const u32 res_2 = botw::abi::call<u32>(0x030e3a9cu, local_buf.ptr());
    const u32 res_3 = botw::abi::call<u32>(0x030e3b74u, local_buf.ptr());
    botw::abi::call<void>(0x0294e1d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), res, res_2,
                          res_3);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10137168u>("\350\241\214\345\213\225"),
                          params);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
}

bool handleMessage_PreyRoot_027fc748(ksys::act::ai::Ai* self, const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101399c8u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res ^ 0x1u) == 0) {
        return false;
    } else {
        if ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
             0x40000000u) != 0) {
            return false;
        } else {
            if (fieldAt<u8>(self, 0xc4u) != 0) {
                return false;
            } else {
                const u32 res_2 = botw::abi::call<u32>(
                    0x02b35f3cu, (reinterpret_cast<u8*>(self) + 0xa8u), message);
                if (res_2 == 0) {
                    return false;
                } else {
                    botw::abi::call<void>(0x02b36050u, (reinterpret_cast<u8*>(self) + 0xa8u),
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                    return true;
                }
            }
        }
    }
}

void enter_PriestBossActorGiantFouthRoot_02800e34(ksys::act::ai::Ai* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x028045bcu, self, params);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 33u);
    if (res_2 == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
        botw::abi::call<void>(0x02802944u, self, local_buf.ptr());
        fieldAt<be<f32>>(self, 0xb4u) = 0.0f;
        fieldAt<be<f32>>(self, 0xbcu) = -1.0f;
        fieldAt<be<f32>>(self, 0xb8u) = 0.0f;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x9u;
        botw::abi::call<void>(0x02802944u, self, local_buf.ptr());
        fieldAt<be<f32>>(self, 0xb8u) = 0.0f;
        fieldAt<be<f32>>(self, 0xbcu) = -1.0f;
        fieldAt<be<f32>>(self, 0xb4u) = 0.0f;
    }
}

void calc_PriestBossActorPhaseSecondStart_0280bf60(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013b5b4u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res ^ 0x1u) == 0) {
        auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
        const u32 res_3 = virtualCall<u32>(res_2, 0xcu, 4u);
        if (res_3 != 0) {
            botw::abi::call<void>(0x02b50b50u, 0x1u,
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            botw::abi::call<void>(0x030ea2ccu, self);
        } else {
            const u32 res_4 = virtualCall<u32>(res_2, 0xcu, 3u);
            if (res_4 != 0) {
                botw::abi::call<void>(0x02b50b50u, 0x1u,
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                botw::abi::call<void>(0x030ea2ccu, self);
            }
        }
        return;
    } else {
        botw::abi::call<void>(0x0280bdb8u, self);
        return;
    }
}

void enter_PriestBossAfterImageRoot_0280c6d4(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x0u);
    botw::abi::call<void>(
        0x03828af8u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
        local_buf.ptr());
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xffffffdfu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1013b898u>("\351\200\232\345\270\270"),
                          0x0u);
}

void calc_PriestBossAfterImageRoot_0280c740(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02b62774u);
    if (res != 0) {
        if (!(fieldAt<u8>(
                  rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                  0x57u) != 0)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
            botw::abi::call<void>(
                0x0382bde4u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                local_buf.ptr());
        }
        if (!((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
               0x20u) != 0)) {
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                (static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                 0x20u);
        }
        fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
    } else {
        if (!(fieldAt<u8>(self, 0x20u) == 0)) {
            if (!(fieldAt<u8>(
                      rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                      0x57u) != 0)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
                botw::abi::call<void>(0x0382bde4u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                                      local_buf.ptr());
            }
            if (!((static_cast<u32>(
                       fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
                   0x20u) != 0)) {
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                    (static_cast<u32>(
                         fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                     0x20u);
            }
            fieldAt<u8>(self, 0x20u) = static_cast<u8>(0x1u);
        }
    }
}

void enter_PriestBossCircleFormationRush_0281055c(ksys::act::ai::Ai* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x0281b80cu, self);
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x4u;
        botw::abi::call<void>(0x0344ba94u, res, local_buf.ptr());
    }
    virtualCall<void>(self, 0xcu, 42u);
}

void calc_PriestBossGiantStageRotRoot_028235e4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    botw::abi::call<void>(0x027fea34u);
    botw::abi::call<void>(0x02b51878u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02823310u, self);
    auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
    if (res_2 == 0)
        return;
    const u32 res_3 = virtualCall<u32>(self, 0xcu, 33u);
    if (res_3 == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1013f1ecu;
        const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_4 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1013f1fcu;
            const u32 res_5 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            if (res_5 == 0) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x1013f1dcu;
                const u32 res_6 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                if (res_6 != 0) {
                    const u32 res_7 = virtualCall<u32>(res_2, 0xcu, 4u);
                    if (res_7 != 0) {
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u) = -1.0f;
                        botw::abi::call<void>(0x030ea2ccu, self);
                    } else {
                        const u32 res_8 = virtualCall<u32>(res_2, 0xcu, 3u);
                        if (res_8 != 0) {
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u) =
                                -1.0f;
                            botw::abi::call<void>(0x030ea2ccu, self);
                        }
                    }
                }
                return;
            } else {
                const u32 res_9 = virtualCall<u32>(res_2, 0xcu, 4u);
                if (res_9 != 0) {
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u) = 7.0f;
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x1013f1dcu>(
                            "\345\234\260\345\275\242\343\202\222\346\210\273\343\201\231"),
                        0x0u);
                    return;
                } else {
                    const u32 res_10 = virtualCall<u32>(res_2, 0xcu, 3u);
                    if (res_10 == 0)
                        return;
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u) = 7.0f;
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x1013f1dcu>(
                            "\345\234\260\345\275\242\343\202\222\346\210\273\343\201\231"),
                        0x0u);
                    return;
                }
            }
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x1013f0a8u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x1013f0acu>());
            const u32 res_11 = botw::abi::call<u32>(
                0x0370f324u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x47u, 0x0u, 0x0u, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x1u);
            if (res_11 != 0) {
                botw::abi::call<void>(0x02822e14u, self);
            }
            const u32 res_13 = virtualCall<u32>(res_2, 0xcu, 4u);
            if (res_13 != 0) {
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1013f1fcu>(
                        "\345\234\260\345\275\242\343\202\222\343\203\255\343\203\274\343\203\253"),
                    0x0u);
                return;
            } else {
                const u32 res_14 = virtualCall<u32>(res_2, 0xcu, 3u);
                if (res_14 == 0)
                    return;
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1013f1fcu>(
                        "\345\234\260\345\275\242\343\202\222\343\203\255\343\203\274\343\203\253"),
                    0x0u);
                return;
            }
        }
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013f1dcu;
        const u32 res_15 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if ((res_15 ^ 0x1u) == 0) {
            const u32 res_16 = virtualCall<u32>(res_2, 0xcu, 4u);
            if (res_16 != 0) {
                botw::abi::call<void>(0x030ea2ccu, self);
                return;
            } else {
                const u32 res_17 = virtualCall<u32>(res_2, 0xcu, 3u);
                if (res_17 == 0)
                    return;
                botw::abi::call<void>(0x030ea2ccu, self);
                return;
            }
        } else {
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x1013f1dcu>(
                    "\345\234\260\345\275\242\343\202\222\346\210\273\343\201\231"),
                0x0u);
            return;
        }
    }
}

void calc_PriestBossLineFormationAppear_0282ba1c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x02898520u, self);
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0)
        return;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10140084u;
    const u32 res_2 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    if (res_2 == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x8u;
        botw::abi::call<void>(0x0344baccu, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
        botw::abi::call<void>(0x0344ba94u, res, local_buf.ptr());
        return;
    }
}

void leave_PriestBossLineFormationAppear_0282bacc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
        botw::abi::call<void>(0x0344baccu, res, local_buf.ptr());
    }
}

void enter_PriestBossLineFormationRush_0282d064(ksys::act::ai::Ai* self,
                                                ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x0281b80cu, self);
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x4u;
        botw::abi::call<void>(0x0344ba94u, res, local_buf.ptr());
    }
    virtualCall<void>(self, 0xcu, 42u);
}

void leave_PriestBossPhaseFirst_02837e80(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02835490u, self);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
    const u32 res = botw::abi::call<u32>(0x0282ff38u, self, 0x0u, local_buf.ptr());
    if (res != 0) {
        botw::abi::call<void>(0x030e0bd0u, local_buf.ptr(), 0x0u);
    }
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
}

void enter_PriestBossPhaseSelector_0283ade4(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x027fea30u);
    auto* res = botw::abi::call<void*>(0x027fe888u, self);
    if (res != 0) {
        fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(res, 0x28u));
        fieldAt<be<u32>>(self, 0x28u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x28u));
        botw::abi::call<void>(0x0283ad80u, self, local_buf.ptr());
    }
}

void calc_PriestBossPhaseSelector_0283ae3c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x027fea34u);
    auto* res = botw::abi::call<void*>(0x027fe888u, self);
    if (res == 0)
        return;
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<be<u32>>(self, 0x28u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x28u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) ==
          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)))) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
            botw::abi::call<void>(0x0283ad80u, self, local_buf.ptr());
        } else {
            if (!(fieldAt<u8>(self, 0x30u) != 0)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
                botw::abi::call<void>(0x0283ad80u, self, local_buf.ptr());
            }
        }
    }
    auto* res_4 = virtualCall<void*>(self, 0xcu, 25u);
    if (res_4 == 0)
        return;
    const u32 res_5 = virtualCall<u32>(res_4, 0xcu, 4u);
    if (res_5 == 0) {
        const u32 res_6 = virtualCall<u32>(res_4, 0xcu, 3u);
        if (res_6 != 0) {
            botw::abi::call<void>(0x030ea2e0u, self);
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2ccu, self);
        return;
    }
}

void enter_RangeAttackSelect_0284da80(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) == 0)) {
        botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x4u,
                              (reinterpret_cast<u8*>(self) + 0x30u));
    }
    const u32 res = botw::abi::call<u32>(0x0284d984u, self);
    if (res == 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x284e05cu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101458d0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x101458ecu>("\343\203\254\343\203\263\343\202\270\345\206\205"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x284e0f8u, 0x0u);
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x284e05cu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101458d0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x101458dcu>("\343\203\254\343\203\263\343\202\270\345\244\226"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x284e0f8u, 0x0u);
    }
}

void calc_RemainsElectricRoot_0285c288(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    botw::abi::call<void>(0x0286322cu, self);
    auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_3 = virtualCall<u32>(res_2, 0xcu, 4u);
    if (res_3 != 0) {
        virtualCall<void>(self, 0xcu, 35u);
    } else {
        const u32 res_4 = virtualCall<u32>(res_2, 0xcu, 3u);
        if (res_4 != 0) {
            virtualCall<void>(self, 0xcu, 35u);
        }
    }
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
    botw::abi::call<void>(0x0367a0e4u, static_cast<u32>(botw::global_at<be<u32>, 0x1047be88u>()),
                          reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu);
}

void enter_RemainsFireRoot_02861b50(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x02862ffcu, self);
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0) {
        botw::abi::call<void>(0x030ea2e0u, self);
        return;
    } else {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u) ==
            botw::global_at<u8, 0x10263a00u>()) {
            const u32 res = botw::abi::call<u32>(0x02861904u, self);
            botw::abi::call<void>(0x02861890u, self, res);
            botw::abi::call<void>(0x02861970u, local_buf.ptr(), self);
            fieldAt<be<f32>>(self, 0x3cu) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<f32>>(self, 0x38u) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<u32>>(self, 0x40u) = 0x0u;
            fieldAt<be<f32>>(self, 0x34u) =
                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            return;
        } else {
            botw::abi::call<void>(
                0x0370e85cu,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                (reinterpret_cast<u8*>(self) + 0x2cu));
            if (static_cast<s32>(static_cast<s16>(fieldAt<be<s16>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                    0xcu))) == -1) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                if (static_cast<s32>(static_cast<s16>(
                        fieldAt<be<s16>>(rawPtr(fieldAt<gptr<void>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                                         0xeu))) != -1) {
                    const u32 res_2 = botw::abi::call<u32>(0x02861904u, self);
                    botw::abi::call<void>(0x02861890u, self, res_2);
                    botw::abi::call<void>(0x02861970u, local_buf.ptr(), self);
                    fieldAt<be<f32>>(self, 0x3cu) =
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
                    fieldAt<be<f32>>(self, 0x38u) =
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
                    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
                    fieldAt<be<f32>>(self, 0x34u) =
                        static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                }
            }
        }
    }
}

void calc_RemainsFireRoot_028620c4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0286322cu, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10148a0cu;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!((res ^ 0x1u) == 0)) {
        botw::abi::call<void>(0x0286200cu, self);
    }
}

void calc_ReturnFromReactionSelect_028745fc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)
            return;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014afa8u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if ((res_3 ^ 0x1u) == 0)
            return;
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1014afa8u>("\351\200\232\345\270\270"),
                              0x0u);
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_4 == 0) {
            virtualCall<void>(res, 0xcu, 5u);
            return;
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0)
                return;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014afa8u;
            const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if ((res_5 ^ 0x1u) == 0)
                return;
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x1014afa8u>("\351\200\232\345\270\270"), 0x0u);
            return;
        }
    }
}

void calc_SeqFirstPointTwo_028903c0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014f5b8u;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_4 == 0) {
                const u32 res_5 = virtualCall<u32>(res, 0xcu, 4u);
                if (res_5 == 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x2890740u);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1014f5c4u;
                botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      (reinterpret_cast<u8*>(self) + 0x28u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1014f5d0u>("\345\276\214\350\241\214\345\213\225"),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x28907dcu, 0x0u);
                return;
            }
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) != 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014f5b8u;
                const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (res_6 == 0) {
                    const u32 res_7 = virtualCall<u32>(res, 0xcu, 4u);
                    if (res_7 == 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                                          0x34u, 0x2890740u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1014f5c4u;
                    botw::abi::call<void>(
                        0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                        (reinterpret_cast<u8*>(self) + 0x28u),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x1014f5d0u>("\345\276\214\350\241\214\345\213\225"),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                                          0x34u, 0x28907dcu, 0x0u);
                    return;
                }
            }
        }
    } else {
        const u32 res_8 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_8 == 0)
            return;
        const u32 res_9 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_9 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014f5b8u;
            const u32 res_10 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_10 == 0) {
                const u32 res_11 = virtualCall<u32>(res, 0xcu, 4u);
                if (res_11 == 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x2890740u);
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1014f5c4u;
                botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      (reinterpret_cast<u8*>(self) + 0x28u),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x1014f5d0u>("\345\276\214\350\241\214\345\213\225"),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                      0x20u, 0x34u, 0x28907dcu, 0x0u);
                return;
            }
        } else {
            if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) != 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014f5b8u;
                const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (res_12 == 0) {
                    const u32 res_13 = virtualCall<u32>(res, 0xcu, 4u);
                    if (res_13 == 0) {
                        botw::abi::call<void>(0x030ea2e0u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x0420cbd8u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                                          0x34u, 0x2890740u);
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1014f5c4u;
                    botw::abi::call<void>(
                        0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                        (reinterpret_cast<u8*>(self) + 0x28u),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x1014f5d0u>("\345\276\214\350\241\214\345\213\225"),
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    botw::abi::call<void>(0x0420cd64u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                                          0x34u, 0x28907dcu, 0x0u);
                    return;
                }
            }
        }
    }
}

void enter_SeqTargetTwoAction_028958a8(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2895e3cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101509a4u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x101509b0u>("\345\205\210\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2895ed8u, 0x0u);
}

void enter_SetTargetPosForAngryKokko_0289a984(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(self, 0x48u) = 0x0u;
    const u32 res = botw::abi::call<u32>(0x0289a33cu, self, local_buf.ptr());
    if (res == 0) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289af14u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10151e7cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10151e88u>(
            "\345\255\220\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289afb0u, 0x0u);
}

void enter_SetTargetPosToPlayer_0289cad4(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<be<u32>>(self, 0x44u) = 0x0u;
    const u32 res = botw::abi::call<u32>(0x0289c6a0u, self, local_buf.ptr());
    if (res == 0) {
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289cef0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x1015224cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10152258u>(
            "\345\255\220\343\202\242\343\202\257\343\202\267\343\203\247\343\203\263"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x289cf8cu, 0x0u);
}

void calc_StoneShootEnemyBattle_02902458(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02596facu, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015fcb8u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!((res ^ 0x1u) == 0)) {
        const u32 res_2 = botw::abi::call<u32>(0x0378c7b0u, (reinterpret_cast<u8*>(self) + 0x54u));
        if (res_2 == 0) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x54u)) != 0)) {
                if (!(fieldAt<u8>(self, 0x58u) != 0)) {
                    botw::abi::call<void>(0x02902310u, self);
                }
            }
        } else {
            botw::abi::call<void>(0x0378c840u, (reinterpret_cast<u8*>(self) + 0x54u));
            botw::abi::call<void>(0x02902310u, self);
        }
    }
}

bool handleMessage_SunazarashiRoot_0290905c(ksys::act::ai::Ai* self, const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10161190u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res ^ 0x1u) == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x027fc748u, self, message);
        return (res_2 != 0);
    } else {
        if (fieldAt<u8>(self, 0x180u) == 0) {
            const u32 res_3 =
                botw::abi::call<u32>(0x02b343fcu, (reinterpret_cast<u8*>(self) + 0x164u), message);
            if (res_3 == 0) {
                const u32 res_4 = botw::abi::call<u32>(0x027fc748u, self, message);
                return (res_4 != 0);
            } else {
                return true;
            }
        } else {
            return false;
        }
    }
}

void enter_SwarmEscapeDie_0290bee0(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    const u32 res = botw::abi::call<u32>(0x03191c58u, local_buf.ptr());
    if (res == 0) {
        botw::abi::call<void>(0x0290bcd8u, self);
        return;
    } else {
        botw::abi::call<void>(0x0290bb58u, self);
        return;
    }
}

bool init_SwitchHit_02913cb0(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x0291296cu);
    if (res != 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0)) {
            if (!(static_cast<s32>(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a4u))) <= 0)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
                botw::abi::call<void>(0x034878b0u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                      local_buf.ptr());
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xau;
                botw::abi::call<void>(0x034878b0u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            }
            botw::abi::call<void>(
                0x0348d300u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                0x0u);
        }
        return true;
    } else {
        return false;
    }
}

void enter_TargetMyUp_0292716c(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    if (!(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u)) >
          static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x2927478u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10167714u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016770cu>("\350\241\214\345\213\225"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x2927514u, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10167704u>("\347\265\202\344\272\206"),
                              0x0u);
        return;
    }
}

void enter_TargetNPCTypeSelector_02927794(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2927c38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10167894u;
    const u32 res_2 =
        botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    if (res == 0) {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1016788cu>("\344\270\200\350\210\254"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x2927cd4u, 0x0u);
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x02b71914u, res);
        if (res_3 == 0) {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x1016788cu>("\344\270\200\350\210\254"),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x20u, 0x34u, 0x2927cd4u, 0x0u);
        } else {
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x10167884u>("\346\210\246\345\243\253"),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x20u, 0x34u, 0x2927cd4u, 0x0u);
        }
    }
}

void enter_TargetPosTracking_0292f278(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x2cu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
    fieldAt<be<f32>>(self, 0x30u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x4u));
    fieldAt<be<f32>>(self, 0x34u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x292fa38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10168f34u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x2cu), local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10168f40u>("\350\277\275\350\267\241\350\241\214\345\213\225"),
        (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x292fad4u, 0x0u);
}

void enter_TargetRepeat_02930c38(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931184u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10169404u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101693fcu>("\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2931220u, 0x0u);
}

void leave_Towing_0293a0a0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0344afc8u, res, 0x10549dd0u);
        botw::abi::call<void>(0x03448b44u, res, 0.0f);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
        botw::abi::call<void>(0x0344a898u, res, local_buf.ptr());
        botw::abi::call<void>(0x0344a37cu, res, 1.0f);
    }
}

void enter_WeaponOnetimeUse_02970e10(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2971410u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101711e8u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101711e0u>("\346\212\234\345\210\200"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x29714acu, 0x0u);
}

void calc_WeaponRangeKindSelect_02971e50(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 5u);
    if (res_2 != 0) {
        const u32 res_3 = botw::abi::call<u32>(
            0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
        if (static_cast<s32>(res_3) != -1) {
            const u32 res_4 = botw::abi::call<u32>(
                0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
            if (res_4 == 0xffffffffu) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1017151cu;
                const u32 res_5 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (!((res_5 ^ 0x1u) == 0)) {
                    botw::abi::call<void>(
                        0x037b8284u, self,
                        rodataStr<0x1017151cu>(
                            "\351\235\236\346\255\246\345\231\250\350\243\205\345\202\231"),
                        0x0u);
                }
            } else {
                if (res_4 != 0x3u) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x1017153cu;
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    if (!((res_6 ^ 0x1u) == 0)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x1017153cu>(
                                "\350\277\221\346\216\245\346\255\246\345\231\250"),
                            0x0u);
                    }
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1017152cu;
                    const u32 res_7 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!((res_7 ^ 0x1u) == 0)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x1017152cu>(
                                "\351\201\240\351\232\224\346\255\246\345\231\250"),
                            0x0u);
                    }
                }
            }
        } else {
            const u32 res_8 =
                botw::abi::call<u32>(0x02951000u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if ((((res_8 >> 0x1fu) & 0x1u) ^ 0x1u) != 0) {
                const u32 res_9 = botw::abi::call<u32>(
                    0x029511c0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                    static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
                if (res_9 == 0xffffffffu) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x1017151cu;
                    const u32 res_10 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                    if (!((res_10 ^ 0x1u) == 0)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x1017151cu>(
                                "\351\235\236\346\255\246\345\231\250\350\243\205\345\202\231"),
                            0x0u);
                    }
                } else {
                    if (res_9 != 0x3u) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x1017153cu;
                        const u32 res_11 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                        if (!((res_11 ^ 0x1u) == 0)) {
                            botw::abi::call<void>(
                                0x037b8284u, self,
                                rodataStr<0x1017153cu>(
                                    "\350\277\221\346\216\245\346\255\246\345\231\250"),
                                0x0u);
                        }
                    } else {
                        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1017152cu;
                        const u32 res_12 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (!((res_12 ^ 0x1u) == 0)) {
                            botw::abi::call<void>(
                                0x037b8284u, self,
                                rodataStr<0x1017152cu>(
                                    "\351\201\240\351\232\224\346\255\246\345\231\250"),
                                0x0u);
                        }
                    }
                }
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10171514u;
                const u32 res_13 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                if (!((res_13 ^ 0x1u) == 0)) {
                    botw::abi::call<void>(0x037b8284u, self,
                                          rodataStr<0x10171514u>("\347\264\240\346\211\213"), 0x0u);
                }
            }
        }
    }
}

void calc_WeaponTrueFormSelect_029738c4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_4 != 0) {
                const u32 res_5 = botw::abi::call<u32>(0x029737ccu, self);
                if (res_5 == 0) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10171c14u;
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!((res_6 ^ 0x1u) == 0)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x10171c14u>("\344\273\256\343\201\256\345\247\277"), 0x0u);
                    }
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10171c08u;
                    const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    if (!((res_7 ^ 0x1u) == 0)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x10171c08u>("\347\234\237\343\201\256\345\247\277"), 0x0u);
                    }
                }
            }
        }
    }
}

void calc_WolfLinkNormalRoot_02999af4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x20u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x214u));
    fieldAt<be<u32>>(self, 0x108u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x224u));
    fieldAt<be<u32>>(self, 0x104u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(self, 0x10cu) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    auto* res = botw::abi::call<void*>(0x02b62a40u);
    fieldAt<be<u32>>(self, 0x110u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x0u));
    fieldAt<be<u32>>(self, 0x114u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x4u));
    fieldAt<be<u32>>(self, 0x118u) = static_cast<u32>(fieldAt<be<u32>>(res, 0x8u));
    botw::abi::call<void>(0x02997104u, self);
    botw::abi::call<void>(0x02997d98u, self);
    botw::abi::call<void>(0x029983dcu, self);
    botw::abi::call<void>(0x029984dcu, self);
    botw::abi::call<void>(0x02998d68u, self);
    auto* res_3 = virtualCall<void*>(self, 0xcu, 25u);
    if (res_3 == 0)
        return;
    const u32 res_4 = virtualCall<u32>(res_3, 0xcu, 4u);
    if (res_4 != 0) {
        const u32 target = virtualCall<u32>(res_3, 0xcu, 4u);
        botw::abi::call<void>(0x029990b4u, self, target);
        const u32 res_6 = botw::abi::call<u32>(0x02999590u, self);
        if (res_6 != 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                static_cast<u32>(fieldAt<be<u32>>(self, 0x120u));
            const u32 res_7 = botw::abi::call<u32>(
                0x02996a98u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0x0u);
            if (res_7 == 0) {
                botw::abi::call<void>(0x02995d34u, self);
            }
        }
    } else {
        const u32 res_8 = virtualCall<u32>(res_3, 0xcu, 3u);
        if (res_8 != 0) {
            const u32 target = virtualCall<u32>(res_3, 0xcu, 4u);
            botw::abi::call<void>(0x029990b4u, self, target);
            const u32 res_10 = botw::abi::call<u32>(0x02999590u, self);
            if (res_10 != 0) {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x120u));
                const u32 res_11 = botw::abi::call<u32>(
                    0x02996a98u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0x0u);
                if (res_11 == 0) {
                    botw::abi::call<void>(0x02995d34u, self);
                }
            }
        }
    }
    const u32 res_12 = botw::abi::call<u32>(0x02999590u, self);
    if (res_12 != 0)
        return;
    const u32 res_13 = botw::abi::call<u32>(0x02995728u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = res_13;
    const u32 res_14 =
        botw::abi::call<u32>(0x0299962cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    if (res_14 == 0)
        return;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = res_13;
    const u32 res_15 =
        botw::abi::call<u32>(0x029998d4u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    if (res_15 == 0) {
        fieldAt<be<u32>>(self, 0x120u) = res_13;
        botw::abi::call<void>(0x0299999cu, self);
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = res_13;
        const u32 res_16 = botw::abi::call<u32>(
            0x02996a98u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x0u);
        if (res_16 != 0)
            return;
        botw::abi::call<void>(0x02995d34u, self);
        return;
    }
}

void leave_WolfLinkWarp_029a2604(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x029a0a30u, self);
    botw::abi::call<void>(0x029a0a78u, self);
    fieldAt<be<u16>>(self, 0x74u) = static_cast<u16>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xau;
    botw::abi::call<void>(0x024b7c10u, static_cast<u32>(fieldAt<be<u32>>(self, 0x68u)),
                          local_buf.ptr());
}

void leave_PlayerBarrierBlow_02d00178(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = 0.0f;
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = 1.0f;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = 0.0f;
    botw::abi::call<void>(0x02d68cecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr(), 2.0f);
}

void leave_PlayerClimb_02d02b68(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x83cu) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x83cu)) &
         0xfffffffdu);
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1b80u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x123cu));
    if ((static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1ae4u)) ==
         0.0f)) {
        botw::abi::call<void>(0x02d5a5d8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              local_buf.ptr());
        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1694u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    }
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1804u) = -1.0f;
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x1800u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x17fcu) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    if (!((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x844u)) &
           0x80000u) == 0)) {
        botw::abi::call<void>(0x02d4ad40u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              rodataStr<0x101debd0u>("Fall"), 0x1u, -1.0f);
    }
}

void leave_PlayerLadder_02d0897c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
        botw::abi::call<void>(0x0344a898u, res, local_buf.ptr());
    }
}

void enter_PlayerSit_02d2bde4(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x3u;
        botw::abi::call<void>(0x0344a898u, res, local_buf.ptr());
    }
    botw::abi::call<void>(0x02d816bcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_2 = botw::abi::call<u32>(0x037b7cacu, self);
    if (res_2 == 0) {
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x101e1cbcu>("\351\226\213\345\247\213"),
                              0x0u);
        return;
    } else {
        botw::abi::call<void>(0x037b7e9cu, self, static_cast<u16>(fieldAt<be<u16>>(self, 0x14u)),
                              0x0u);
        return;
    }
}

void leave_PlayerSit_02d2bf64(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x02d8173cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1u;
        botw::abi::call<void>(0x0344a898u, res, local_buf.ptr());
    }
}

BOTW_EXPORT(0x0277c240, &enter_MoveToTargetCollisionFeedback_0277c240);
BOTW_EXPORT(0x027886d4, &calc_NormalHumanEquipableShield_027886d4);
BOTW_EXPORT(0x027b5dbc, &calc_NPCReturnRestPosRoot_027b5dbc);
BOTW_EXPORT(0x027c6170, &enter_NPCSearch_027c6170);
BOTW_EXPORT(0x027e9478, &enter_PlayerSetTarget_027e9478);
BOTW_EXPORT(0x027fc748, &handleMessage_PreyRoot_027fc748);
BOTW_EXPORT(0x02800e34, &enter_PriestBossActorGiantFouthRoot_02800e34);
BOTW_EXPORT(0x0280bf60, &calc_PriestBossActorPhaseSecondStart_0280bf60);
BOTW_EXPORT(0x0280c6d4, &enter_PriestBossAfterImageRoot_0280c6d4);
BOTW_EXPORT(0x0280c740, &calc_PriestBossAfterImageRoot_0280c740);
BOTW_EXPORT(0x0281055c, &enter_PriestBossCircleFormationRush_0281055c);
BOTW_EXPORT(0x028235e4, &calc_PriestBossGiantStageRotRoot_028235e4);
BOTW_EXPORT(0x0282ba1c, &calc_PriestBossLineFormationAppear_0282ba1c);
BOTW_EXPORT(0x0282bacc, &leave_PriestBossLineFormationAppear_0282bacc);
BOTW_EXPORT(0x0282d064, &enter_PriestBossLineFormationRush_0282d064);
BOTW_EXPORT(0x02837e80, &leave_PriestBossPhaseFirst_02837e80);
BOTW_EXPORT(0x0283ade4, &enter_PriestBossPhaseSelector_0283ade4);
BOTW_EXPORT(0x0283ae3c, &calc_PriestBossPhaseSelector_0283ae3c);
BOTW_EXPORT(0x0284da80, &enter_RangeAttackSelect_0284da80);
BOTW_EXPORT(0x0285c288, &calc_RemainsElectricRoot_0285c288);
BOTW_EXPORT(0x02861b50, &enter_RemainsFireRoot_02861b50);
BOTW_EXPORT(0x028620c4, &calc_RemainsFireRoot_028620c4);
BOTW_EXPORT(0x028745fc, &calc_ReturnFromReactionSelect_028745fc);
BOTW_EXPORT(0x028903c0, &calc_SeqFirstPointTwo_028903c0);
BOTW_EXPORT(0x028958a8, &enter_SeqTargetTwoAction_028958a8);
BOTW_EXPORT(0x0289a984, &enter_SetTargetPosForAngryKokko_0289a984);
BOTW_EXPORT(0x0289cad4, &enter_SetTargetPosToPlayer_0289cad4);
BOTW_EXPORT(0x02902458, &calc_StoneShootEnemyBattle_02902458);
BOTW_EXPORT(0x0290905c, &handleMessage_SunazarashiRoot_0290905c);
BOTW_EXPORT(0x0290bee0, &enter_SwarmEscapeDie_0290bee0);
BOTW_EXPORT(0x02913cb0, &init_SwitchHit_02913cb0);
BOTW_EXPORT(0x0292716c, &enter_TargetMyUp_0292716c);
BOTW_EXPORT(0x02927794, &enter_TargetNPCTypeSelector_02927794);
BOTW_EXPORT(0x0292f278, &enter_TargetPosTracking_0292f278);
BOTW_EXPORT(0x02930c38, &enter_TargetRepeat_02930c38);
BOTW_EXPORT(0x0293a0a0, &leave_Towing_0293a0a0);
BOTW_EXPORT(0x02970e10, &enter_WeaponOnetimeUse_02970e10);
BOTW_EXPORT(0x02971e50, &calc_WeaponRangeKindSelect_02971e50);
BOTW_EXPORT(0x029738c4, &calc_WeaponTrueFormSelect_029738c4);
BOTW_EXPORT(0x02999af4, &calc_WolfLinkNormalRoot_02999af4);
BOTW_EXPORT(0x029a2604, &leave_WolfLinkWarp_029a2604);
BOTW_EXPORT(0x02d00178, &leave_PlayerBarrierBlow_02d00178);
BOTW_EXPORT(0x02d02b68, &leave_PlayerClimb_02d02b68);
BOTW_EXPORT(0x02d0897c, &leave_PlayerLadder_02d0897c);
BOTW_EXPORT(0x02d2bde4, &enter_PlayerSit_02d2bde4);
BOTW_EXPORT(0x02d2bf64, &leave_PlayerSit_02d2bf64);

} // namespace uking::ai
