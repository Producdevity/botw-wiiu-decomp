// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_AttackGrave_02504eb4(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
         0x20u);
    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfdffffffu);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)) ==
          0)) {
        fieldAt<be<u32>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)), 0x90u) =
            (static_cast<u32>(fieldAt<be<u32>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x398u)),
                 0x90u)) &
             0xfff7ffffu);
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x250581cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d1db4u;
    const u32 res = botw::abi::call<u32>(0x02b62a40u);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d1da8u;
    const u32 res_2 = botw::abi::call<u32>(0x02b62ba8u);
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                          local_buf.ptr(), 0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100d1dc0u>("\345\205\210\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25058b8u, 0x0u);
}

void enter_AttackGraveChase_02505e0c(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x25066b4u);
    botw::abi::call<void>(0x02505cc0u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d1f6cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100d1f64u>("\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    fieldAt<u8>(self, 0x38u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x34u) = 0.0f;
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2506750u, 0x0u);
}

void calc_AttackHitCheck_025073a4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x025072c4u, self);
    if (res != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d22bcu;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (!((res_2 ^ 0x1u) == 0)) {
            botw::abi::call<void>(0x02507394u, self);
        }
    }
}

void enter_BackStepAndAttack_02509e44(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<be<u32>>(self, 0x3cu) = 0x0u;
    fieldAt<be<u32>>(self, 0x40u) = 0x0u;
    const u32 res = botw::abi::call<u32>(0x0250951cu, self);
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(0x025098a4u, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x02509d90u, self);
            return;
        } else {
            botw::abi::call<void>(0x02509cdcu, self);
            return;
        }
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0250959cu, self, local_buf.ptr());
        if (res_3 == 0) {
            const u32 res_4 = botw::abi::call<u32>(0x025098a4u, self);
            if (res_4 == 0) {
                botw::abi::call<void>(0x02509d90u, self);
                return;
            } else {
                botw::abi::call<void>(0x02509cdcu, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x025097d8u, self, local_buf.ptr());
            return;
        }
    }
}

void calc_BarrelBomb_0250c340(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d3090u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res ^ 0x1u) == 0)
        return;
    auto* res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u);
    if (res_2 == 0) {
        auto* res_3 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
        if (res_3 == 0) {
            botw::abi::call<void>(0x028a4f60u, self);
        } else {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_3, 0x0u))) > 0) {
                botw::abi::call<void>(0x028a4f60u, self);
            } else {
                if (res_2 == 0) {
                    botw::abi::call<void>(0x037970d4u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                    botw::abi::call<void>(0x028a4f60u, self);
                } else {
                    botw::abi::call<void>(0x03197c64u, res_2);
                    botw::abi::call<void>(0x028a4f60u, self);
                }
            }
        }
        return;
    } else {
        if (static_cast<s32>(fieldAt<u8>(res_2, 0x88u)) != 4) {
            auto* res_4 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
            if (res_4 == 0) {
                botw::abi::call<void>(0x028a4f60u, self);
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(res_4, 0x0u))) > 0) {
                    botw::abi::call<void>(0x028a4f60u, self);
                } else {
                    if (res_2 == 0) {
                        botw::abi::call<void>(0x037970d4u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                        botw::abi::call<void>(0x028a4f60u, self);
                    } else {
                        botw::abi::call<void>(0x03197c64u, res_2);
                        botw::abi::call<void>(0x028a4f60u, self);
                    }
                }
            }
            return;
        } else {
            botw::abi::call<void>(0x0250c2d0u, self);
            return;
        }
    }
}

void enter_BirdDead_02513ad0(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* res = botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(fieldAt<be<f32>>(res, 0xe0u));
        const u32 res_2 = botw::abi::call<u32>(0x0344a570u, res);
        if (res_2 == 0) {
            const u32 res_3 = botw::abi::call<u32>(0x0344a464u, res);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_3;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = res_3;
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) ==
                  1)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1u;
                botw::abi::call<void>(0x0344a898u, res,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            }
            botw::abi::call<void>(
                0x0344a37cu, res,
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x100d4a94u>("\347\251\272\344\270\255\346\255\273\344\272\241"), params);
            return;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
            botw::abi::call<void>(0x0344a898u, res,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x100d4a84u>("\351\200\232\345\270\270\346\255\273\344\272\241"), params);
            return;
        }
    } else {
        botw::abi::call<void>(0x030ea2e0u, self);
        return;
    }
}

void leave_BirdEscape_02514834(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02b61950u, (reinterpret_cast<u8*>(self) + 0x34u),
                                         static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02b616bcu, (reinterpret_cast<u8*>(self) + 0x34u), res);
    const u32 res_2 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_2 != 0) {
        const u32 res_3 = botw::abi::call<u32>(0x0344a464u, res_2);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_3;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_3;
        if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) == 3)) {
            const u32 res_4 = botw::abi::call<u32>(0x0344a570u, res_2);
            if (res_4 == 0) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x1u;
                botw::abi::call<void>(0x0344a898u, res_2,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                botw::abi::call<void>(0x0344a898u, res_2,
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            }
        }
    }
}

void enter_CapturedActorReactionChemical_0253396c(ksys::act::ai::Ai* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x025337dcu, self);
    if (res == 0) {
        const u32 res_2 = botw::abi::call<u32>(0x0253389cu, self);
        if (res_2 == 0) {
            botw::abi::call<void>(0x0253395cu, self, 0x0u);
            return;
        } else {
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x20u, 0x34u, 0x2533ddcu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d7f0cu;
            botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x0u, local_buf.ptr(), 0xffffffffu);
            botw::abi::call<void>(0x0253394cu, self,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                                  0x20u, 0x34u, 0x2533e78u, 0x0u);
            return;
        }
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x2533ddcu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d7f0cu;
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x0u,
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(0x0253388cu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x2533e78u, 0x0u);
        return;
    }
}

void calc_ChmCheck_025415ec(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x025414b8u, self);
    if (res == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100da600u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (!((res_2 ^ 0x1u) == 0)) {
            botw::abi::call<void>(0x02541580u, self);
        }
        return;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100da5f8u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if ((res_3 ^ 0x1u) == 0)
            return;
        botw::abi::call<void>(0x02541570u, self);
        return;
    }
}

void enter_CliffDistanceSelectThreeAction_0254bac0(ksys::act::ai::Ai* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = 0.0f;
    const u32 res = botw::abi::call<u32>(0x0254b974u, self, local_buf.ptr());
    if (res == 0) {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100dc574u>("\345\264\226\343\201\247\343\201\252\343\201\204"), params);
    } else {
        if (static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)) >
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) {
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x100dc564u>("\345\264\226\343\201\247\343\201\202\343\202\213"), params);
        } else {
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x100dc554u>("\345\264\226\350\277\221\350\267\235\351\233\242"), params);
        }
    }
}

void enter_ClusterRenderCheckTag_0254efa4(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    botw::abi::call<void>(0x0254ef94u, self);
    fieldAt<u8>(self, 0x30u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x100dccf0u>());
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
        static_cast<u32>(botw::global_at<be<u32>, 0x100dccf4u>());
    botw::abi::call<void>(0x0254f37cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), self,
                          local_buf.ptr());
    fieldAt<be<u32>>(self, 0x24u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    fieldAt<be<u32>>(self, 0x2cu) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) | 0x4u));
    fieldAt<be<u32>>(self, 0x28u) = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
}

void enter_DashAndAttack_0255bfe0(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0255b994u, self, local_buf.ptr());
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u) == 0) {
        botw::abi::call<void>(0x0255bf2cu, self, local_buf.ptr());
        return;
    } else {
        const u32 res = botw::abi::call<u32>(0x0255bb40u, self);
        if (res == 0) {
            botw::abi::call<void>(0x0255bf2cu, self, local_buf.ptr());
            return;
        } else {
            botw::abi::call<void>(0x0255be78u, self, local_buf.ptr());
            return;
        }
    }
}

void enter_DgnObj_DLC_Faucet_025621c4(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        botw::abi::call<void>(
            0x03488a30u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            local_buf.ptr());
        botw::abi::call<void>(
            0x0348cfa4u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            0.0f);
        fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    }
    fieldAt<u8>(self, 0x58u) = static_cast<u8>(0x0u);
}

void enter_DominoRoot_0256a58c(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0)) {
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = -3.40282347e+38f;
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = 3.40282347e+38f;
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = -3.40282347e+38f;
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = 3.40282347e+38f;
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = -3.40282347e+38f;
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = 3.40282347e+38f;
        botw::abi::call<void>(
            0x0348c6c4u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            local_buf.ptr());
        fieldAt<be<f32>>(self, 0x40u) =
            (((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)) -
               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
              0.5f) +
             ((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u)) -
               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
              0.5f));
        botw::abi::call<void>(
            0x0348e490u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)));
    }
    fieldAt<u8>(self, 0x48u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0x40u) =
        (static_cast<f32>(fieldAt<be<f32>>(self, 0x40u)) *
         static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u)));
    botw::abi::call<void>(0x0256a57cu, self);
}

void calc_EnemyCalledAppear_02598820(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        const u32 res_3 = virtualCall<u32>(self, 0xcu, 34u);
        if (res_3 != 0) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
                auto* res_4 =
                    botw::abi::call<void*>(0x03180344u,
                                           (static_cast<u32>(fieldAt<be<u32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
                                            0x4u),
                                           local_buf.ptr());
                if (res_4 != 0) {
                    botw::abi::call<void>(0x0294e1d0u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                          (reinterpret_cast<u8*>(res_4) + 0x4u),
                                          (reinterpret_cast<u8*>(res_4) + 0x4cu), 0x0u);
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                        (static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                         0x2000000u);
                }
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
            }
        } else {
            botw::abi::call<void>(0x030ea2ccu, self);
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) != 0) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
                auto* res_5 =
                    botw::abi::call<void*>(0x03180344u,
                                           (static_cast<u32>(fieldAt<be<u32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
                                            0x4u),
                                           local_buf.ptr());
                if (res_5 != 0) {
                    botw::abi::call<void>(0x0294e1d0u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                          (reinterpret_cast<u8*>(res_5) + 0x4u),
                                          (reinterpret_cast<u8*>(res_5) + 0x4cu), 0x0u);
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                        (static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                         0x2000000u);
                }
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
            }
        }
    } else {
        const u32 res_6 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_6 == 0) {
            virtualCall<void>(res, 0xcu, 5u);
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) == 0)) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
                auto* res_7 =
                    botw::abi::call<void*>(0x03180344u,
                                           (static_cast<u32>(fieldAt<be<u32>>(
                                                rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
                                            0x4u),
                                           local_buf.ptr());
                if (res_7 != 0) {
                    botw::abi::call<void>(0x0294e1d0u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                          (reinterpret_cast<u8*>(res_7) + 0x4u),
                                          (reinterpret_cast<u8*>(res_7) + 0x4cu), 0x0u);
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                        (static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                         0x2000000u);
                }
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
            }
        } else {
            const u32 res_8 = virtualCall<u32>(self, 0xcu, 34u);
            if (res_8 != 0) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                        0x38cu)) == 0)) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
                    auto* res_9 = botw::abi::call<void*>(
                        0x03180344u,
                        (static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
                         0x4u),
                        local_buf.ptr());
                    if (res_9 != 0) {
                        botw::abi::call<void>(0x0294e1d0u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                              (reinterpret_cast<u8*>(res_9) + 0x4u),
                                              (reinterpret_cast<u8*>(res_9) + 0x4cu), 0x0u);
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                            (static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                             0x2000000u);
                    }
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                }
            } else {
                botw::abi::call<void>(0x030ea2ccu, self);
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) != 0) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x101b175cu;
                    auto* res_10 = botw::abi::call<void*>(
                        0x03180344u,
                        (static_cast<u32>(
                             fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) +
                         0x4u),
                        local_buf.ptr());
                    if (res_10 != 0) {
                        botw::abi::call<void>(0x0294e1d0u,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                              (reinterpret_cast<u8*>(res_10) + 0x4u),
                                              (reinterpret_cast<u8*>(res_10) + 0x4cu), 0x0u);
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u) =
                            (static_cast<u32>(fieldAt<be<u32>>(
                                 rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) |
                             0x2000000u);
                    }
                    botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0x0u);
                }
            }
        }
    }
}

void calc_EnemyFortressChat_025ad360(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x100eaff8u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
        if (res_3 == 0) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100eb008u;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            if (res_4 == 0) {
                const u32 res_5 = botw::abi::call<u32>(
                    0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = ((res_5 >> 0x9u) | 0x3f800000u);
                if (!(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) <
                      ((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)) - 1.0f) *
                       100.0f))) {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025acf00u, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x025ad2b8u, self);
                return;
            }
        } else {
            const u32 res_6 = virtualCall<u32>(res, 0xcu, 3u);
            if (res_6 != 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                botw::abi::call<void>(0x025ad210u, self);
                return;
            }
        }
    } else {
        const u32 res_7 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_7 == 0) {
            const u32 res_8 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_8 != 0) {
                const u32 res_9 =
                    botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(self) + 0x28u));
                if (res_9 == 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                }
            }
            return;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x100eaff8u;
            const u32 res_10 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            if (res_10 == 0) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x100eb008u;
                const u32 res_11 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                if (res_11 == 0) {
                    const u32 res_12 = botw::abi::call<u32>(
                        0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = ((res_12 >> 0x9u) | 0x3f800000u);
                    if (!(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) <
                          ((static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)) - 1.0f) *
                           100.0f))) {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x025acf00u, self);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x025ad2b8u, self);
                    return;
                }
            } else {
                const u32 res_13 = virtualCall<u32>(res, 0xcu, 3u);
                if (res_13 != 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x025ad210u, self);
                    return;
                }
            }
        }
    }
}

void calc_EnemyPermitAttackSelect_025d3768(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_4 != 0) {
                const u32 res_5 = botw::abi::call<u32>(0x025d35f8u, self);
                if (res_5 == 0) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100ef21cu;
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                    if (!((res_6 ^ 0x1u) == 0)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x100ef21cu>(
                                "\346\224\273\346\222\203\347\246\201\346\255\242"),
                            0x0u);
                    }
                } else {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ef20cu;
                    const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    if (!((res_7 ^ 0x1u) == 0)) {
                        botw::abi::call<void>(
                            0x037b8284u, self,
                            rodataStr<0x100ef20cu>(
                                "\346\224\273\346\222\203\350\250\261\345\217\257"),
                            0x0u);
                    }
                }
            }
        }
    }
}

void enter_EnemyRoamViewItem_025e5fc0(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x688u>> local_buf;
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) == 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x25e6724u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1238u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                              0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1244u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f1230u>("\350\241\214\345\213\225"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x25e67c0u, 0x0u);
    } else {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x25e6724u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1238u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                              0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1244u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x100f1250u>("\345\244\211\345\214\226\346\204\237\347\237\245"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x25e67c0u, 0x0u);
    }
}

void calc_EnemyRoamViewItem_025e6120(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f1280u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (res_3 == 0)
            return;
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x25e6724u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1268u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                              0xffffffffu);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1274u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x100f1260u>("\350\241\214\345\213\225"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x25e67c0u, 0x0u);
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_4 == 0) {
            virtualCall<void>(res, 0xcu, 5u);
            return;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100f1280u;
            const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_5 == 0)
                return;
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  0x20u, 0x34u, 0x25e6724u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0x0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1268u;
            botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), local_buf.ptr(),
                                  0xffffffffu);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f1274u;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                                  0xffffffffu);
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x100f1260u>("\350\241\214\345\213\225"),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  0x20u, 0x34u, 0x25e67c0u, 0x0u);
            return;
        }
    }
}

void enter_EscapeOrWaitSelect_02608ef8(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x02608988u, self, local_buf.ptr());
    if (res == 0) {
        botw::abi::call<void>(0x02608e50u, self);
        return;
    } else {
        botw::abi::call<void>(0x02608d9cu, self, local_buf.ptr());
        return;
    }
}

void calc_ForkActionAndJoin_02628648(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fa4d8u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 == 0) {
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) != 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                botw::abi::call<void>(0x030ea2ccu, self);
                return;
            }
        } else {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 4u);
            fieldAt<be<u32>>(self, 0x20u) = (res_4 ^ 0x1u);
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x100fa4e0u>("\345\220\214\346\234\237\345\276\205\343\201\241"), 0x0u);
            return;
        }
    } else {
        const u32 res_5 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_5 == 0) {
            virtualCall<void>(res, 0xcu, 5u);
            return;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fa4d8u;
            const u32 res_6 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_6 == 0) {
                if (static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) != 0) {
                    botw::abi::call<void>(0x030ea2e0u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                }
            } else {
                const u32 res_7 = virtualCall<u32>(res, 0xcu, 4u);
                fieldAt<be<u32>>(self, 0x20u) = (res_7 ^ 0x1u);
                botw::abi::call<void>(
                    0x037b8284u, self,
                    rodataStr<0x100fa4e0u>("\345\220\214\346\234\237\345\276\205\343\201\241"),
                    0x0u);
                return;
            }
        }
    }
}

void enter_GanonDemoMoveSeqTwoAction_0263ba7c(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x0263b9c8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x263bd18u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd580u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x100fd58cu>("\345\276\214\350\241\214\345\213\225"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x263bdb4u, 0x0u);
}

void calc_GanonDemoMoveSeqTwoAction_0263bb2c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd598u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 4u);
            if (res_4 == 0) {
                botw::abi::call<void>(0x030ea2e0u, self);
                return;
            } else {
                botw::abi::call<void>(0x030ea2ccu, self);
                return;
            }
        } else {
            botw::abi::call<void>(0x0263b9c8u, self,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  0x20u, 0x34u, 0x263bd18u);
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100fd5a4u;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x100fd5b0u>("\345\276\214\350\241\214\345\213\225"),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  0x20u, 0x34u, 0x263bdb4u, 0x0u);
            return;
        }
    } else {
        const u32 res_5 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_5 == 0)
            return;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fd598u;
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
            botw::abi::call<void>(0x0263b9c8u, self,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  0x20u, 0x34u, 0x263bd18u);
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0x0u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100fd5a4u;
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
            botw::abi::call<void>(0x037b8284u, self,
                                  rodataStr<0x100fd5b0u>("\345\276\214\350\241\214\345\213\225"),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                                  0x20u, 0x34u, 0x263bdb4u, 0x0u);
            return;
        }
    }
}

void calc_GearRangeSelect_0264c8c4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_4 != 0) {
                if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) != 0)) {
                    const u32 res_5 = botw::abi::call<u32>(0x0264c7c8u, self);
                    if (res_5 == 0) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100ff92cu;
                        const u32 res_6 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (!((res_6 ^ 0x1u) == 0)) {
                            botw::abi::call<void>(
                                0x037b8284u, self,
                                rodataStr<0x100ff92cu>(
                                    "\344\275\216\351\200\237\343\202\256\343\202\242"),
                                0x0u);
                        }
                    } else {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ff91cu;
                        const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        if (!((res_7 ^ 0x1u) == 0)) {
                            botw::abi::call<void>(
                                0x037b8284u, self,
                                rodataStr<0x100ff91cu>(
                                    "\351\253\230\351\200\237\343\202\256\343\202\242"),
                                0x0u);
                        }
                    }
                }
            }
        }
    }
}

void calc_GolemFireREnemyBattle_0265afcc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02596facu, self);
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x50u));
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0)) {
        const u32 res = botw::abi::call<u32>(0x02d3e53cu, local_buf.ptr());
        if (!(static_cast<s32>(res) == -1)) {
            fieldAt<be<f32>>(self, 0x54u) =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
            fieldAt<be<f32>>(self, 0x50u) =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
        }
    }
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
}

void calc_GolemNoticeWorry_0265c670(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 != 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10102950u;
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_3 != 0) {
            botw::abi::call<void>(0x0265c534u, self);
            return;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10102958u;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_4 == 0) {
                botw::abi::call<void>(0x0265c534u, self);
                return;
            } else {
                const u32 res_5 = botw::abi::call<u32>(0x0265c544u, self);
                if (res_5 == 0) {
                    botw::abi::call<void>(0x0265c438u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2ccu, self);
                    return;
                }
            }
        }
    } else {
        const u32 res_6 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_6 == 0) {
            const u32 res_7 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_7 != 0) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10102958u;
                const u32 res_8 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (!((res_8 ^ 0x1u) == 0)) {
                    const u32 res_9 = botw::abi::call<u32>(0x0265c544u, self);
                    if (res_9 != 0) {
                        botw::abi::call<void>(0x0265c534u, self);
                    }
                }
            }
            return;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10102950u;
            const u32 res_10 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (res_10 != 0) {
                botw::abi::call<void>(0x0265c534u, self);
                return;
            } else {
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10102958u;
                const u32 res_11 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                if (res_11 == 0) {
                    botw::abi::call<void>(0x0265c534u, self);
                    return;
                } else {
                    const u32 res_12 = botw::abi::call<u32>(0x0265c544u, self);
                    if (res_12 == 0) {
                        botw::abi::call<void>(0x0265c438u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, self);
                        return;
                    }
                }
            }
        }
    }
}

void calc_GoronHeroSoulGiftRoot_0266f9c4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0x0u);
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x0u;
    botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
    if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0)) {
        const u32 res = botw::abi::call<u32>(0x02d3eb38u, local_buf.ptr());
        if (res != 0) {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x64u));
        }
    }
    botw::abi::call<void>(0x026a80e8u, self);
    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 0x2u);
}

void calc_GroundAngleSelect_026700d8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* res = virtualCall<void*>(self, 0xcu, 25u);
    const u32 res_2 = virtualCall<u32>(res, 0xcu, 4u);
    if (res_2 == 0) {
        const u32 res_3 = virtualCall<u32>(res, 0xcu, 3u);
        if (res_3 == 0) {
            const u32 res_4 = virtualCall<u32>(res, 0xcu, 5u);
            if (res_4 != 0) {
                if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0)) {
                    const u32 res_5 = botw::abi::call<u32>(0x0266ffacu, self);
                    if (res_5 == 0) {
                        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x10105524u;
                        const u32 res_6 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                        if (!((res_6 ^ 0x1u) == 0)) {
                            botw::abi::call<void>(
                                0x037b8284u, self,
                                rodataStr<0x10105524u>("\345\271\263\345\234\260"), 0x0u);
                        }
                    } else {
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010551cu;
                        const u32 res_7 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        if (!((res_7 ^ 0x1u) == 0)) {
                            botw::abi::call<void>(
                                0x037b8284u, self,
                                rodataStr<0x1010551cu>("\346\226\234\351\235\242"), 0x0u);
                        }
                    }
                }
            }
        }
    }
}

void enter_GuardAndRevenge_0267159c(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2671b84u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10105a94u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x10105aa0u>("\343\202\254\343\203\274\343\203\211"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<u8>(self, 0xbu) = static_cast<u8>((fieldAt<u8>(self, 0xbu) & 0xfffffffbu));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2671c20u, 0x0u);
}

void enter_GuardianRoam_026a0ba0(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6b0u>> local_buf;
    botw::abi::call<void>(0x02674a80u);
    const u32 res = botw::abi::call<u32>(0x02674b2cu, self);
    if (res != 0) {
        botw::abi::call<void>(0x0379864cu, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                              0x34u, 0x26a1404u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x6acu) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c7b8u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), local_buf.ptr(),
                              0xffffffffu);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010c7acu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x1010c7a4u>("\347\247\273\345\213\225"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
        fieldAt<be<f32>>(self, 0x2cu) = 0.0f;
        fieldAt<be<f32>>(self, 0x28u) = 0.0f;
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu), 0x20u,
                              0x34u, 0x26a14a0u, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, self);
        return;
    }
}

void enter_GuardianWait_026a42b8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x69cu>> local_buf;
    botw::abi::call<void>(0x02674a80u);
    const u32 res =
        botw::abi::call<u32>(0x033aa78cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
    if (res == 0) {
        botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26a45e0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010cf9cu;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x1010cfa8u>(
                "\343\203\251\343\203\263\343\203\200\343\203\240\347\247\273\345\213\225"),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26a467cu, 0x0u);
        return;
    } else {
        botw::abi::call<void>(
            0x037b8284u, self,
            rodataStr<0x1010cf8cu>("\343\203\254\343\203\274\343\203\253\347\247\273\345\213\225"),
            0x0u);
        return;
    }
}

void enter_HorseRideRangeKeepMove_026c7358(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    const u32 res =
        botw::abi::call<u32>(0x0294e318u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x26c7904u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10111e54u;
        const u32 res_2 =
            botw::abi::call<u32>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_2,
                              local_buf.ptr(), 0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self, rodataStr<0x10111e4cu>("\346\214\207\344\273\244"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x26c79a0u, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, self);
        return;
    }
}

void enter_InsectRoot_026d438c(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    botw::abi::call<void>(0x025342e8u, self);
    fieldAt<u8>(self, 0xb0u) = static_cast<u8>(0x0u);
    fieldAt<be<f32>>(self, 0xa8u) = 20.0f;
    fieldAt<be<f32>>(self, 0xa4u) = 20.0f;
    fieldAt<be<f32>>(self, 0xacu) = -1.0f;
    const u32 res =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        const u32 res_2 = botw::abi::call<u32>(
            0x0344ed2cu, res, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), 0x0u);
        if (res_2 != 0) {
            botw::abi::call<void>(0x0344ec58u, res, local_buf.ptr(), 0x0u);
        }
    }
}

void enter_InTerritorySelector_026d4ed8(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    const u32 res = botw::abi::call<u32>(0x026d4d9cu, self);
    if (res == 0) {
        botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26d5240u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0x0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101140a0u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                              0xffffffffu);
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x101140acu>("\347\257\204\345\233\262\345\244\226"),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                              0x34u, 0x26d52dcu, 0x0u);
        return;
    } else {
        botw::abi::call<void>(0x037b8284u, self,
                              rodataStr<0x10114094u>("\347\257\204\345\233\262\345\206\205"),
                              params);
        return;
    }
}

void calc_InvisibleKorokRailMove_026d7b50(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    botw::abi::call<void>(0x026eec5cu, self);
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
    botw::abi::call<void>(0x0383f3d8u, (reinterpret_cast<u8*>(self) + 0x7cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
}

void leave_InWaterKeepSelect_026d7fec(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10114a78u;
    const u32 res = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u) = static_cast<u8>(res);
    botw::abi::call<void>(0x026d8580u, self);
}

void calc_IsPlacementAreaEnemy_026d8a6c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) =
        static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const u32 res =
        botw::abi::call<u32>(0x026d88f0u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
    auto* res_2 = virtualCall<void*>(self, 0xcu, 25u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10114d88u;
    const u32 res_3 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (res_3 == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x10263910u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = 0x10114d90u;
        const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        if (res_4 != 0) {
            if (res != 0) {
                const u32 res_5 = virtualCall<u32>(res_2, 0xcu, 5u);
                if (res_5 != 0) {
                    botw::abi::call<void>(0x037b8284u, self,
                                          rodataStr<0x10114d88u>("\350\250\261\345\217\257"), 0x0u);
                }
            }
        }
    } else {
        if (res == 0) {
            const u32 res_6 = virtualCall<u32>(res_2, 0xcu, 5u);
            if (res_6 != 0) {
                botw::abi::call<void>(0x037b8284u, self,
                                      rodataStr<0x10114d90u>("\347\246\201\346\255\242"), 0x0u);
            }
        }
    }
}

void enter_ItemRoot_026dc578(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu)) == 0) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) ==
              0)) {
            botw::abi::call<void>(0x033ed2b8u,
                                  static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()),
                                  static_cast<u32>(fieldAt<be<u32>>(
                                      rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)));
        }
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0)) {
            if (!(static_cast<s32>(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a4u))) <= 0)) {
                botw::abi::call<void>(0x03489294u,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                      0x0u);
                const u32 res = botw::abi::call<u32>(
                    0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xf9c66decu);
                if (res != 0) {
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
                } else {
                    const u32 res_2 = botw::abi::call<u32>(
                        0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xf321a28cu);
                    if (res_2 != 0) {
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
                }
            }
        }
    } else {
        const u32 res_3 =
            botw::abi::call<u32>(0x0339a288u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_3 != 0) {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)) == 0)) {
                botw::abi::call<void>(0x033ed2b8u,
                                      static_cast<u32>(botw::global_at<be<u32>, 0x1046f37cu>()),
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x330u)));
            }
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)) {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a4u))) <= 0)) {
                    botw::abi::call<void>(0x03489294u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                          0x0u);
                    const u32 res_4 = botw::abi::call<u32>(
                        0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0xf9c66decu);
                    if (res_4 != 0) {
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
                    } else {
                        const u32 res_5 = botw::abi::call<u32>(
                            0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            0xf321a28cu);
                        if (res_5 != 0) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
                            botw::abi::call<void>(
                                0x034878b0u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                local_buf.ptr());
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xau;
                            botw::abi::call<void>(
                                0x034878b0u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                        }
                    }
                }
            }
        } else {
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) == 0)) {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) != 0) {
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a4u))) <= 0)) {
                        botw::abi::call<void>(0x03489294u,
                                              static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                              0x0u);
                        const u32 res_6 = botw::abi::call<u32>(
                            0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            0xf9c66decu);
                        if (res_6 != 0) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
                            botw::abi::call<void>(
                                0x034878b0u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                local_buf.ptr());
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xau;
                            botw::abi::call<void>(
                                0x034878b0u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                        } else {
                            const u32 res_7 = botw::abi::call<u32>(
                                0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                0xf321a28cu);
                            if (res_7 != 0) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
                                botw::abi::call<void>(
                                    0x034878b0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                    local_buf.ptr());
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xau;
                                botw::abi::call<void>(
                                    0x034878b0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x03489294u,
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                          0x1u);
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a4u))) <= 0)) {
                        botw::abi::call<void>(0x03489294u,
                                              static_cast<u32>(fieldAt<be<u32>>(
                                                  rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                              0x0u);
                        const u32 res_8 = botw::abi::call<u32>(
                            0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                            0xf9c66decu);
                        if (res_8 != 0) {
                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
                            botw::abi::call<void>(
                                0x034878b0u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                local_buf.ptr());
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xau;
                            botw::abi::call<void>(
                                0x034878b0u,
                                static_cast<u32>(fieldAt<be<u32>>(
                                    rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                        } else {
                            const u32 res_9 = botw::abi::call<u32>(
                                0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                0xf321a28cu);
                            if (res_9 != 0) {
                                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x8u;
                                botw::abi::call<void>(
                                    0x034878b0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                    local_buf.ptr());
                                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xau;
                                botw::abi::call<void>(
                                    0x034878b0u,
                                    static_cast<u32>(fieldAt<be<u32>>(
                                        rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
                            }
                        }
                    }
                }
            }
        }
    }
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0x0u);
    virtualCall<void>(self, 0xcu, 33u);
}

bool init_KeeseNormal_026e1124(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res = botw::abi::call<u32>(0x025c2384u, self);
    if (res != 0) {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b17090u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = res_2;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_2;
        botw::abi::call<void>(0x02b17830u, local_buf.ptr(),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        const u32 res_3 =
            botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (res_3 != 0) {
            botw::abi::call<void>(0x0344f68cu, res_3, 0x0u);
        }
        return true;
    } else {
        return false;
    }
}

void enter_KeeseRoam_026e3044(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0x0u);
    fieldAt<be<u32>>(self, 0x40u) = 0x8u;
    const u32 res = botw::abi::call<u32>(0x026e2a9cu, self, local_buf.ptr());
    if (res == 0) {
        botw::abi::call<void>(0x026e3034u, self);
        return;
    } else {
        botw::abi::call<void>(0x026e2f80u, self, local_buf.ptr());
        return;
    }
}

void enter_KorokFlowerColorRoot_026e9e6c(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) == 0)
        return;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10117e18u;
    botw::abi::call<void>(
        0x0370dcf8u,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
        local_buf.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);
    const u32 res =
        botw::abi::call<u32>(0x0339a0d0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res == 0) {
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10117dd8u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10117dd4u>());
        botw::abi::call<void>(
            0x0370e720u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x0u, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0.0f);
        return;
    } else {
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(0x1u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10117dd4u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
            static_cast<u32>(botw::global_at<be<u32>, 0x10117dd8u>());
        botw::abi::call<void>(
            0x0370e720u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
            0x0u, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1.0f);
        return;
    }
}

void enter_KorokFlowerRoot_026ea58c(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    botw::abi::call<void>(
        0x037b8284u, self,
        rodataStr<0x10118020u>(
            "\343\202\263\343\203\255\343\202\260\350\212\261\345\207\272\347\217\276"),
        0x0u);
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u) != 0)) {
        botw::abi::call<void>(0x0383e968u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              0x10118010u, 0x2u, (reinterpret_cast<u8*>(self) + 0x28u));
    }
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) == 0)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0)) {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10118018u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(
                0x0370dcf8u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                local_buf.ptr(), 0u, 0u, 1u, -1.0f, -1.0f);
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) =
                static_cast<u32>(botw::global_at<be<u32>, 0x10117fd0u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
                static_cast<u32>(botw::global_at<be<u32>, 0x10117fd4u>());
            botw::abi::call<void>(
                0x0370e720u,
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)),
                0x0u, 0x0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1.0f);
        }
    }
}

void leave_LastBossBeamAttackRoot_0271928c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x02717a38u, self, local_buf.ptr());
    const u32 res =
        botw::abi::call<u32>(0x0294c4acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res != 0) {
        botw::abi::call<void>(0x0318e6c0u, res);
        botw::abi::call<void>(0x0318e788u, res);
        botw::abi::call<void>(0x0318e850u, res);
        botw::abi::call<void>(0x0318e8e0u, res);
        botw::abi::call<void>(0x0318eb90u, res);
        botw::abi::call<void>(0x0318ec58u, res);
        botw::abi::call<void>(0x0318ed20u, res);
        botw::abi::call<void>(0x0318edb0u, res);
    }
    botw::abi::call<void>(0x029505e4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          local_buf.ptr());
    botw::abi::call<void>(0x0294c588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
}

bool init_LineCheckTag_0272f9c4(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xfu;
    const u32 res = botw::abi::call<u32>(0x034cc2f8u, 0x0u, local_buf.ptr());
    fieldAt<be<u32>>(self, 0x20u) = res;
    botw::abi::call<void>(0x0272f7c4u, self);
    return true;
}

void calc_LineCheckTag_0272fb28(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 106u);
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xfu;
        const u32 res = botw::abi::call<u32>(0x034cc2f8u, 0x0u, local_buf.ptr());
        fieldAt<be<u32>>(self, 0x20u) = res;
        return;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x034cc344u, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)));
        if (res_2 != 0)
            return;
        if (!((((static_cast<u32>(
                     fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x50u)) ^
                 0x1u) == 0u
                    ? 32u
                    : static_cast<u32>(
                          __builtin_clz((static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x50u)) ^
                                         0x1u)))) >>
               0x5u) == 0)) {
            botw::abi::call<void>(0x0272fa60u, self,
                                  fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x20u));
        }
        botw::abi::call<void>(0x0272f7c4u, self);
        botw::abi::call<void>(0x034cc330u, static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), 0x0u);
        return;
    }
}

void enter_LynelTackleMove_02753398(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x68cu>> local_buf;
    fieldAt<be<f32>>(self, 0x30u) = 5.0f;
    fieldAt<be<f32>>(self, 0x38u) = -1.0f;
    fieldAt<be<f32>>(self, 0x34u) = 5.0f;
    botw::abi::call<void>(0x02753294u, self);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x275432cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0x0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10124530u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)), local_buf.ptr(),
                          0xffffffffu);
    botw::abi::call<void>(0x037b8284u, self,
                          rodataStr<0x1012453cu>("\350\277\221\343\201\245\343\201\215"),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27543c8u, 0x0u);
}

BOTW_EXPORT(0x02504eb4, &enter_AttackGrave_02504eb4);
BOTW_EXPORT(0x02505e0c, &enter_AttackGraveChase_02505e0c);
BOTW_EXPORT(0x025073a4, &calc_AttackHitCheck_025073a4);
BOTW_EXPORT(0x02509e44, &enter_BackStepAndAttack_02509e44);
BOTW_EXPORT(0x0250c340, &calc_BarrelBomb_0250c340);
BOTW_EXPORT(0x02513ad0, &enter_BirdDead_02513ad0);
BOTW_EXPORT(0x02514834, &leave_BirdEscape_02514834);
BOTW_EXPORT(0x0253396c, &enter_CapturedActorReactionChemical_0253396c);
BOTW_EXPORT(0x025415ec, &calc_ChmCheck_025415ec);
BOTW_EXPORT(0x0254bac0, &enter_CliffDistanceSelectThreeAction_0254bac0);
BOTW_EXPORT(0x0254efa4, &enter_ClusterRenderCheckTag_0254efa4);
BOTW_EXPORT(0x0255bfe0, &enter_DashAndAttack_0255bfe0);
BOTW_EXPORT(0x025621c4, &enter_DgnObj_DLC_Faucet_025621c4);
BOTW_EXPORT(0x0256a58c, &enter_DominoRoot_0256a58c);
BOTW_EXPORT(0x02598820, &calc_EnemyCalledAppear_02598820);
BOTW_EXPORT(0x025ad360, &calc_EnemyFortressChat_025ad360);
BOTW_EXPORT(0x025d3768, &calc_EnemyPermitAttackSelect_025d3768);
BOTW_EXPORT(0x025e5fc0, &enter_EnemyRoamViewItem_025e5fc0);
BOTW_EXPORT(0x025e6120, &calc_EnemyRoamViewItem_025e6120);
BOTW_EXPORT(0x02608ef8, &enter_EscapeOrWaitSelect_02608ef8);
BOTW_EXPORT(0x02628648, &calc_ForkActionAndJoin_02628648);
BOTW_EXPORT(0x0263ba7c, &enter_GanonDemoMoveSeqTwoAction_0263ba7c);
BOTW_EXPORT(0x0263bb2c, &calc_GanonDemoMoveSeqTwoAction_0263bb2c);
BOTW_EXPORT(0x0264c8c4, &calc_GearRangeSelect_0264c8c4);
BOTW_EXPORT(0x0265afcc, &calc_GolemFireREnemyBattle_0265afcc);
BOTW_EXPORT(0x0265c670, &calc_GolemNoticeWorry_0265c670);
BOTW_EXPORT(0x0266f9c4, &calc_GoronHeroSoulGiftRoot_0266f9c4);
BOTW_EXPORT(0x026700d8, &calc_GroundAngleSelect_026700d8);
BOTW_EXPORT(0x0267159c, &enter_GuardAndRevenge_0267159c);
BOTW_EXPORT(0x026a0ba0, &enter_GuardianRoam_026a0ba0);
BOTW_EXPORT(0x026a42b8, &enter_GuardianWait_026a42b8);
BOTW_EXPORT(0x026c7358, &enter_HorseRideRangeKeepMove_026c7358);
BOTW_EXPORT(0x026d438c, &enter_InsectRoot_026d438c);
BOTW_EXPORT(0x026d4ed8, &enter_InTerritorySelector_026d4ed8);
BOTW_EXPORT(0x026d7b50, &calc_InvisibleKorokRailMove_026d7b50);
BOTW_EXPORT(0x026d7fec, &leave_InWaterKeepSelect_026d7fec);
BOTW_EXPORT(0x026d8a6c, &calc_IsPlacementAreaEnemy_026d8a6c);
BOTW_EXPORT(0x026dc578, &enter_ItemRoot_026dc578);
BOTW_EXPORT(0x026e1124, &init_KeeseNormal_026e1124);
BOTW_EXPORT(0x026e3044, &enter_KeeseRoam_026e3044);
BOTW_EXPORT(0x026e9e6c, &enter_KorokFlowerColorRoot_026e9e6c);
BOTW_EXPORT(0x026ea58c, &enter_KorokFlowerRoot_026ea58c);
BOTW_EXPORT(0x0271928c, &leave_LastBossBeamAttackRoot_0271928c);
BOTW_EXPORT(0x0272f9c4, &init_LineCheckTag_0272f9c4);
BOTW_EXPORT(0x0272fb28, &calc_LineCheckTag_0272fb28);
BOTW_EXPORT(0x02753398, &enter_LynelTackleMove_02753398);

} // namespace uking::ai
