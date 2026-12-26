// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool isFailedSiteBossSwordApproachRoot_028da464(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015a158u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if ((res_1 ^ 0x1u) == 0u) {
        return ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u);
    } else {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        if (child_2 == nullptr) {
            return ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u);
        } else {
            auto* child_3 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_4 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
            if (flag_4) {
                return (static_cast<u32>(fieldAt<u8>(self, 0x54u)) != 0u);
            } else {
                const bool flag_5 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
                if (!flag_5) {
                    return ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u);
                } else {
                    return (static_cast<u32>(fieldAt<u8>(self, 0x54u)) != 0u);
                }
            }
        }
    }
}

void calc_StalHeadPartRoot_028fbb18(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x025e75c4u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1015e87cu>("\346\234\235\343\201\214\346\235\245\343\201\237");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015e88cu;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_7 = 0u;
        if (!(res_2 != 0u)) {
            const u32 res_3 = virtualCall<u32>(self, 0xcu, 34u);
            u32 val_6 = 0u;
            if (!(res_3 != 0u)) {
                const u32 res_4 = botw::abi::call<u32>(
                    0x03399fdcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                u32 val_5 = 0u;
                if (!(res_4 == 0u)) {
                    val_5 = 1u;
                }
                val_6 = val_5;
            }
            val_7 = val_6;
        }
        if (!(val_7 == 0u)) {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x1015e87cu>("\346\234\235\343\201\214\346\235\245\343\201\237"),
                nullptr);
        }
        botw::abi::call<void>(0x025e7950u, self);
    }
    return;
}

void enter_StunWithDamageReaction_02904fc0(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_1 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ^
         0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_1;
    const f32 ftmp_4 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_4);
    void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10160608u;
        ptr_val_9 = tmp_8;
    }
    if (!(ptr_val_9 == nullptr)) {
        const u32 res_10 = virtualCall<u32>(ptr_val_9, 0xe8u, 0u, 0x104867b8u);
        if (!(res_10 == 0u)) {
            if (!(ptr_val_9 == nullptr)) {
                const u32 tmp_11 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_9, 0xa0cu)) | 0x8u);
                fieldAt<be<u32>>(ptr_val_9, 0xa0cu) = tmp_11;
            }
        }
    }
    botw::abi::call<void>(0x02904fb0u, self, params);
    fieldAt<u8>(self, 0x2cu) = static_cast<u8>(1u);
    return;
}

bool init_AssassinRoot_025017ec(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    botw::abi::call<void>(0x027b83f0u, self);
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486a90u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486a90u>() = 1u;
        botw::global_at<be<u32>, 0x10486a94u>() = 0x100d1470u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10486a94u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                const f32 ftmp_6 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
                const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x214u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_9);
                const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
                const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x224u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_12);
                const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_11;
                fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_8;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_14;
                const u32 res_15 =
                    botw::abi::call<u32>(0x033aa188u, (reinterpret_cast<u8*>(self) + 0x1ccu),
                                         reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu);
                if (!(res_15 == 0u)) {
                    fieldAt<gptr<void>>(ptr_val_3, 0x53cu) = (reinterpret_cast<u8*>(self) + 0x1ccu);
                }
            }
        }
    }
    return true;
}

void leave_AwnSeal_02507d78(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025c6c00u, self);
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0u)) {
        u32 val_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2a4u)), 0x0u)) ==
              0u)) {
            u32 val_2 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
            if (!((static_cast<u32>(fieldAt<u8>(self, 0x2b8u)) & 0x1u) == 0u)) {
                const u32 tmp_1 = static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
                botw::abi::call<void>(0x0317f7bcu,
                                      static_cast<u32>(fieldAt<be<u32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)),
                                      0u);
                val_2 = tmp_1;
            }
            val_3 = val_2;
        }
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2a8u)), 0x0u)) ==
              0u)) {
            if (!(((static_cast<u32>(fieldAt<u8>(self, 0x2b8u)) >> 1u) & 0x1u) == 0u)) {
                botw::abi::call<void>(0x0317f7bcu, val_3, 1u);
            }
        }
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2acu)), 0x0u)) ==
              0u)) {
            if (!(((static_cast<u32>(fieldAt<u8>(self, 0x2b8u)) >> 2u) & 0x1u) == 0u)) {
                botw::abi::call<void>(0x0317f7bcu, val_3, 2u);
            }
        }
        if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2b0u)), 0x0u)) ==
              0u)) {
            if (!(((static_cast<u32>(fieldAt<u8>(self, 0x2b8u)) >> 3u) & 0x1u) == 0u)) {
                botw::abi::call<void>(0x0317f7bcu, val_3, 3u);
            }
        }
    }
    return;
}

void calc_ClusterRenderCheckTag_0254f030(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_6 = static_cast<u32>(botw::global_at<be<u32>, 0x1047c318u>());
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    if (!(tmp_6 == 0u)) {
        botw::abi::call<void>(0x037c6810u, tmp_6, local_buf.ptr(),
                              (reinterpret_cast<u8*>(self) + 0x20u),
                              static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x274u)));
    }
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x30u)) != 0u)) {
        virtualCall<void>(tmp_1, 0xe8u, 106u);
    }
    u32 val_14 = 0u;
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x30u)) == 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10263910u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
            rodataStr<0x100dcd68u>("\343\202\252\343\203\263");
        const u32 res_12 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
        u32 val_13 = 0u;
        if (!(res_12 != 0u)) {
            val_13 = 1u;
        }
        val_14 = val_13;
    }
    if (!(val_14 == 0u)) {
        botw::abi::call<void>(0x0254f020u, self);
    }
    return;
}

void enter_EnemyChemicalSelect_0259d2b0(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02b17090u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u) {
        if (static_cast<s32>(res_1) != 1) {
            if (static_cast<s32>(res_1) != 2) {
                if (static_cast<s32>(res_1) != 3) {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x100e90c4u>("\343\203\216\343\203\274\343\203\236\343\203\253"),
                        reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                } else {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100e90a8u>("\343\202\242\343\202\244\343\202\271"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                }
            } else {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x100e909cu>("\343\202\250\343\203\254\343\202\255"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            }
        } else {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x100e90b4u>("\343\203\225\343\202\241\343\202\244\343\202\242"),
                reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        }
    } else {
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_1;
        const u32 res_5 = botw::abi::call<u32>(0x02b17410u, local_buf.ptr(), tmp_4);
        if (res_5 == 0u) {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x100e90c4u>("\343\203\216\343\203\274\343\203\236\343\203\253"),
                reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        } else {
            if (static_cast<s32>(res_1) != 1) {
                if (static_cast<s32>(res_1) != 2) {
                    if (static_cast<s32>(res_1) != 3) {
                        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                         rodataStr<0x100e90c4u>(
                                             "\343\203\216\343\203\274\343\203\236\343\203\253"),
                                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                    } else {
                        aiChangeChildRaw(
                            reinterpret_cast<ksys::act::ai::Ai*>(self),
                            rodataStr<0x100e90a8u>("\343\202\242\343\202\244\343\202\271"),
                            reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                    }
                } else {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100e909cu>("\343\202\250\343\203\254\343\202\255"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                }
            } else {
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x100e90b4u>("\343\203\225\343\202\241\343\202\244\343\202\242"),
                    reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            }
        }
    }
    return;
}

void enter_EnemyConfuse_0259dfa8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6a4u>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_2 ^ 0x80000000u);
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const f32 ftmp_4 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_4);
    botw::abi::call<void>(0x0379864cu, tmp_3, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x259e240u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e93f8u>("CentralPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e93f0u>("\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x259e2dcu, 0u);
    return;
}

void enter_FromPopPoolDamageSelect_0262ad20(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    auto* ptr_res_1 =
        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u, params);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486254u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486254u>() = 1u;
        botw::global_at<be<u32>, 0x10486510u>() = 0x100fad68u;
    }
    if (ptr_res_1 == nullptr) {
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x100fad78u>("\351\235\236\343\202\271\343\203\210\343\203\203\343\203\227"
                                   "\343\202\277\343\202\244\343\203\236\343\203\274"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0x1cu, 0u, 0x10486510u);
        if (res_4 == 0u) {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x100fad78u>("\351\235\236\343\202\271\343\203\210\343\203\203\343\203"
                                       "\227\343\202\277\343\202\244\343\203\236\343\203\274"),
                reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        } else {
            if (ptr_res_1 == nullptr) {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x100fad78u>(
                                     "\351\235\236\343\202\271\343\203\210\343\203\203\343\203\227"
                                     "\343\202\277\343\202\244\343\203\236\343\203\274"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x40u))) != 9) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100fad78u>(
                                         "\351\235\236\343\202\271\343\203\210\343\203\203\343\203"
                                         "\227\343\202\277\343\202\244\343\203\236\343\203\274"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                } else {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x100fad94u>("\343\202\271\343\203\210\343\203\203\343\203\227"
                                               "\343\202\277\343\202\244\343\203\236\343\203\274"),
                        reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                }
            }
        }
    }
    return;
}

bool init_NPCArtistRoot_0278bb70(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x027b83f0u, self);
    if (res_1 != 0u) {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104868f4u>() = 1u;
            botw::global_at<be<u32>, 0x104868f8u>() = 0x1012d084u;
            ptr_val_3 = tmp_2;
        }
        void* ptr_val_6 = nullptr;
        if (ptr_val_3 == nullptr) {
            ptr_val_6 = nullptr;
        } else {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104868f8u);
            void* ptr_val_5 = ptr_val_3;
            if (!(res_4 != 0u)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        fieldAt<gptr<void>>(self, 0x230u) = ptr_val_6;
        botw::abi::call<void>(0x03124a4cu, (reinterpret_cast<u8*>(self) + 0x1a8u), 0x104e4638u);
        botw::abi::call<void>(0x0379888cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              (reinterpret_cast<u8*>(self) + 0x1a8u), 0u);
        botw::abi::call<void>(0x0278bae8u, self, 0u);
        return true;
    } else {
        return false;
    }
}

void enter_GanonApproachOnWallRoot_02630584(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    fieldAt<be<u32>>(self, 0x38u) = 3u;
    const u32 res_1 = botw::abi::call<u32>(0x026303e0u, self);
    if (!(res_1 == 0u)) {
        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
    }
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const f32 ftmp_4 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(ftmp_4);
    auto* ptr_res_6 = botw::abi::call<void*>(0x037966a8u, tmp_3);
    if (!(ptr_res_6 == nullptr)) {
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x40u));
        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_7);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x44u));
        const f32 ftmp_11 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x44u))) *
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x44u))));
        fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_9);
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x48u));
        const f32 ftmp_15 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x48u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x48u)))) +
             static_cast<f64>(
                 static_cast<f32>(((static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7)) +
                                   static_cast<f64>(ftmp_11))))));
        fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_13);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x48u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_6, 0x48u)))) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7)) +
                          static_cast<f64>(ftmp_11))))))) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_17 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))))) *
                            static_cast<f64>(ftmp_15)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_18 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x40u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))))) *
                            static_cast<f64>(ftmp_15)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_19 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))))) *
                            static_cast<f64>(ftmp_15)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_15)))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_19);
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_17);
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_18);
        }
    }
    return;
}

void enter_GolemChemicalVanishedSelect_02659974(ksys::act::ai::Ai* self,
                                                ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        botw::global_at<be<u32>, 0x10488914u>() = 1u;
        botw::global_at<be<u32>, 0x10488918u>() = 0x10101c5cu;
        ptr_val_3 = tmp_2;
    }
    const char* child_name_12 = nullptr;
    if (ptr_val_3 == nullptr) {
        const u32 res_4 = botw::abi::call<u32>(0x02b328b8u, 0u);
        const char* child_name_5 = rodataStr<0x10101c6cu>("\351\200\232\345\270\270");
        if (!(res_4 == 0u)) {
            child_name_5 = rodataStr<0x10101c74u>(
                "\343\202\261\343\203\237\343\202\253\343\203\253\346\266\210\345\244\261");
        }
        child_name_12 = child_name_5;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_3, 0x0u, 0u, 0x10488918u);
        const char* child_name_11 = nullptr;
        if (res_6 == 0u) {
            const u32 res_7 = botw::abi::call<u32>(0x02b328b8u, 0u);
            const char* child_name_8 = rodataStr<0x10101c6cu>("\351\200\232\345\270\270");
            if (!(res_7 == 0u)) {
                child_name_8 = rodataStr<0x10101c74u>(
                    "\343\202\261\343\203\237\343\202\253\343\203\253\346\266\210\345\244\261");
            }
            child_name_11 = child_name_8;
        } else {
            const u32 res_9 = botw::abi::call<u32>(0x02b328b8u, ptr_val_3);
            const char* child_name_10 = rodataStr<0x10101c6cu>("\351\200\232\345\270\270");
            if (!(res_9 == 0u)) {
                child_name_10 = rodataStr<0x10101c74u>(
                    "\343\202\261\343\203\237\343\202\253\343\203\253\346\266\210\345\244\261");
            }
            child_name_11 = child_name_10;
        }
        child_name_12 = child_name_11;
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_12,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    return;
}

void leave_LandHumEnemyFindBait_026f49c4(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0277eed0u, self);
    botw::abi::call<void>(0x02950880u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x026f3814u, self);
    botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u);
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) == 0u)) {
        const u32 res_1 =
            botw::abi::call<u32>(0x0294df04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(res_1 != 0u)) {
            void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x10119440u;
                ptr_val_4 = tmp_2;
            }
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
                if (!(res_5 == 0u)) {
                    if (!(ptr_val_4 == nullptr)) {
                        botw::abi::call<void>(0x02008214u, ptr_val_4, 0x10549dd0u, 0u, 0u, 0u, 0u);
                    }
                }
            }
        }
    }
    return;
}

bool handleMessage_RememberMesOneActorEnemyRoot_02871204(ksys::act::ai::Ai* self,
                                                         const ksys::Message* message) {
    const u32 res_1 = botw::abi::call<u32>(0x025e85f0u, self, message);
    if (res_1 != 0u) {
        return true;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b37b68u, (reinterpret_cast<u8*>(self) + 0x138u), message);
        if (res_2 == 0u) {
            return false;
        } else {
            void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
                auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104867bcu>() = 1u;
                botw::global_at<be<u32>, 0x104867b8u>() = 0x1014a6a0u;
                ptr_val_5 = tmp_3;
            }
            if (!(ptr_val_5 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u, 0x104867b8u);
                if (!(res_6 == 0u)) {
                    if (!(ptr_val_5 == nullptr)) {
                        botw::abi::call<void>(0x03127004u,
                                              (reinterpret_cast<u8*>(ptr_val_5) + 0xbf0u),
                                              (reinterpret_cast<u8*>(self) + 0x130u),
                                              (reinterpret_cast<u8*>(self) + 0x15cu));
                    }
                }
            }
            return true;
        }
    }
}

void enter_RodRoot_02878070(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0327b808u, self);
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x1014b910u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104864a4u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                void* ptr_val_5 = rawPtr(
                    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_3, 0x39cu)), 0x78u)),
                                        0x244u));
                if (!(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_3, 0x39cu)),
                                                     0x78u)),
                          0x240u)) <= 0xdu)) {
                    ptr_val_5 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(
                                         rawPtr(fieldAt<gptr<void>>(ptr_val_3, 0x39cu)), 0x78u)),
                                     0x244u))) +
                                 0x34u);
                }
                if (!(rawPtr(fieldAt<gptr<void>>(ptr_val_5, 0x0u)) == nullptr)) {
                    const u32 tmp_8 = static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_val_5, 0x0u)), 0x40u));
                    fieldAt<be<u32>>(self, 0xc0u) = tmp_8;
                }
            }
        }
    }
    fieldAt<be<u32>>(self, 0xbcu) = 0xffffffffu;
    botw::abi::call<void>(0x02877314u, self);
    botw::abi::call<void>(0x028777fcu, self);
    botw::abi::call<void>(0x0287800cu, self);
    return;
}

void enter_ChildSelector_02540ed8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100da434u;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u, 0x10485cdcu);
        void* ptr_val_4 = ptr_res_1;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    const u32 res_6 = virtualCall<u32>(self, 0xcu, 33u, ptr_val_5);
    const char* child_name_7 = rodataStr<0x100da44cu>("\351\235\236\346\210\220\347\253\213");
    if (!(res_6 == 0u)) {
        child_name_7 = rodataStr<0x100da444u>("\346\210\220\347\253\213");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_7,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    return;
}

void leave_KokkoAngry_026e5cb4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10117014u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_6 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xa0cu)) & 0xffffffbfu);
                fieldAt<be<u32>>(ptr_val_4, 0xa0cu) = tmp_6;
            }
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10117058u>("Kokko_Event_Running");
    botw::abi::call<void>(0x02e1cb18u, 0u, local_buf.ptr(), 0x0u);
    const u32 res_7 = botw::abi::call<u32>(0x035195f0u);
    if (!(res_7 == 0u)) {
        botw::abi::call<void>(0x03517470u, res_7, 0u);
    }
    botw::abi::call<void>(0x02558990u, self);
    return;
}

void loadParams_PriestBossIronBallRoot_028294b0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x027fea3cu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013fbc8u>("AttackPower");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1013fbecu>("AttackPowerForPlayer");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013fbd4u>("AtMinDamage");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x2cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013fc04u;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x30u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1013fbe0u;
    botw::abi::call<void>(0x030e9facu, self, (reinterpret_cast<u8*>(self) + 0x34u),
                          local_buf.ptr());
    return;
}

void enter_SwarmReaction_0290d744(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104879bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104879bcu>() = 1u;
        botw::global_at<be<u32>, 0x104879c8u>() = 0x10161c74u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104879c8u);
        if (res_3 == 0u) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            if (ptr_val_2 != nullptr) {
                const u32 tmp_4 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x364u)) | 0x80000000u);
                fieldAt<be<u32>>(ptr_val_2, 0x364u) = tmp_4;
                fieldAt<u8>(self, 0x20u) = static_cast<u8>(1u);
                botw::abi::call<void>(0x0290d6e4u, self);
                virtualCall<void>(self, 0xcu, 34u);
                return;
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void enter_WizzrobeRoam_029876b0(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfdffffffu);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_4 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    fieldAt<be<u32>>(tmp_3, 0x364u) = tmp_4;
    void* ptr_val_7 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048e314u>()) != 0u)) {
        auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        botw::global_at<be<u32>, 0x1048e314u>() = 1u;
        botw::global_at<be<u32>, 0x1048e310u>() = 0x10174518u;
        ptr_val_7 = tmp_6;
    }
    if (!(ptr_val_7 == nullptr)) {
        const u32 res_8 = virtualCall<u32>(ptr_val_7, 0x0u, 0u, 0x1048e310u);
        if (!(res_8 == 0u)) {
            if (!(ptr_val_7 == nullptr)) {
                if (!(static_cast<u32>(fieldAt<u8>(ptr_val_7, 0xcu)) == 0u)) {
                    botw::abi::call<void>(0x02b828b0u, ptr_val_7);
                }
            }
        }
    }
    const u32 res_9 = botw::abi::call<u32>(0x02986da8u, self);
    fieldAt<be<u32>>(self, 0x48u) = res_9;
    botw::abi::call<void>(0x02986e20u, self);
    botw::abi::call<void>(0x029875f0u, self);
    return;
}

void enter_ForbidDoubleNoticeSelect_0261cf1c(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f84f8u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x100f8514u>("\350\247\243\347\246\201"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        if (res_4 == 0u) {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x100f8514u>("\350\247\243\347\246\201"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        } else {
            if (ptr_val_3 == nullptr) {
                aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                 rodataStr<0x100f8514u>("\350\247\243\347\246\201"),
                                 reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
            } else {
                if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_3, 0xa00u))) >
                      static_cast<f64>(0.0f))) {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100f8514u>("\350\247\243\347\246\201"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                } else {
                    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                                     rodataStr<0x100f850cu>("\347\246\201\346\255\242"),
                                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
                }
            }
        }
    }
    return;
}

void dtor_HorseNotRidden_026b7ac8(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x10110158u>("");
        if (!(static_cast<u32>(fieldAt<u8>(self, 0xf4u)) == 0u)) {
            botw::abi::call<void>(0x03205fbcu);
        }
        if (!((reinterpret_cast<u8*>(self) + 0xbcu) == nullptr)) {
            fieldAt<gptr<const char>>((reinterpret_cast<u8*>(self) + 0xbcu), 0xcu) =
                rodataStr<0x1010fd14u>("");
            if (!(static_cast<u32>(fieldAt<u8>((reinterpret_cast<u8*>(self) + 0xbcu), 0x38u)) ==
                  0u)) {
                if (!(rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(self) + 0xbcu), 0x1cu)) ==
                      nullptr)) {
                    auto* tmp_3 =
                        rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(self) + 0xbcu), 0x1cu));
                    fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0xbcu), 0x1cu) = 0u;
                    botw::abi::call<void>(
                        0x0308e808u,
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0xbcu)) + 0x10u));
                    fieldAt<be<u32>>(tmp_3, 0x8u) =
                        (static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0x8u)) + 0xffffffffu);
                }
                fieldAt<u8>((reinterpret_cast<u8*>(self) + 0xbcu), 0x38u) = static_cast<u8>(0u);
            }
            botw::abi::call<void>(0x030a5ab4u, (reinterpret_cast<u8*>(self) + 0xbcu), 0u);
        }
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x94u));
        botw::abi::call<void>(0x037b7d90u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

bool isFinishedLastBossBeamAttackRoot_0271754c(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    u32 val_9 = 0u;
    if (!(child_1 == nullptr)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011c3ccu;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_8 = 0u;
        if (!(res_2 == 0u)) {
            auto* child_3 =
                reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
            const bool flag_4 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
            u32 val_7 = 0u;
            if (flag_4) {
                val_7 = 1u;
            } else {
                const bool flag_5 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
                u32 val_6 = 0u;
                if (!(!flag_5)) {
                    val_6 = 1u;
                }
                val_7 = val_6;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    return (((~(val_9 + 0xffffffffu)) + val_9 +
             ((static_cast<u64>(val_9) + 0xffffffffull) >> 32)) != 0u);
}

bool init_MagneGrabbedPartsRangeSelector_02758140(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x02787c90u, self);
    if (res_1 == 0u) {
        return false;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10125188u;
            ptr_val_3 = tmp_2;
        }
        if (ptr_val_3 == nullptr) {
            return false;
        } else {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
            if (res_4 == 0u) {
                return false;
            } else {
                if (ptr_val_3 != nullptr) {
                    botw::abi::call<void>(0x03126af4u, (reinterpret_cast<u8*>(ptr_val_3) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x2cu), heap);
                    return true;
                } else {
                    return false;
                }
            }
        }
    }
}

bool init_OneMemoryMagicBattle_027e367c(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x02756798u, self);
    if (res_1 != 0u) {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10135968u;
            ptr_val_3 = tmp_2;
        }
        if (!(ptr_val_3 == nullptr)) {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
            if (!(res_4 == 0u)) {
                if (!(ptr_val_3 == nullptr)) {
                    botw::abi::call<void>(0x03126af4u, (reinterpret_cast<u8*>(ptr_val_3) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x74u), heap);
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

bool init_RememberMesOneActorEnemyRoot_028710cc(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x025e7548u, self, heap);
    if (res_1 != 0u) {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x1014a6a0u;
            ptr_val_3 = tmp_2;
        }
        if (!(ptr_val_3 == nullptr)) {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
            if (!(res_4 == 0u)) {
                if (!(ptr_val_3 == nullptr)) {
                    botw::abi::call<void>(0x03126af4u, (reinterpret_cast<u8*>(ptr_val_3) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x130u), heap);
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

bool init_StoneBall_BRoot_02900000(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
        botw::global_at<be<u32>, 0x10485ce4u>() = 0x1015f460u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return false;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10485ce4u);
        if (res_4 == 0u) {
            return false;
        } else {
            if (ptr_val_3 != nullptr) {
                fieldAt<gptr<void>>(ptr_val_3, 0x70cu) = (reinterpret_cast<u8*>(self) + 0x2cu);
                auto* ptr_res_5 = botw::abi::call<void*>(
                    0x03799d7cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x0u);
                if (!(ptr_res_5 == nullptr)) {
                    fieldAt<be<f32>>(ptr_res_5, 0x114u) = static_cast<f32>(0.0f);
                }
                fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
                return true;
            } else {
                return false;
            }
        }
    }
}

void enter_TargetKnockBackBasePos_02924248(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 =
        botw::abi::call<u32>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02959f64u, (reinterpret_cast<u8*>(self) + 0x24u), tmp_1, res_2);
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_4 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) *
                         static_cast<f64>(-3.0f));
    const f32 ftmp_8 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))) *
                         static_cast<f64>(-3.0f));
    const f32 ftmp_9 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) *
                         static_cast<f64>(-3.0f));
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_9);
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(self, 0x24u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(self, 0x28u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_15);
    const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_17;
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_20;
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_14;
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(ftmp_10) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))));
    const f32 ftmp_24 = static_cast<f32>(
        static_cast<f64>(ftmp_11) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))));
    fieldAt<be<f32>>(self, 0x2cu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_4) + static_cast<f64>(ftmp_21)));
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_23);
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_24);
    botw::abi::call<void>(0x0291990cu, self);
    return;
}

bool init_TargetPartsPos_0292896c(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x02919904u);
    if (res_1 != 0u) {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10167c18u;
            ptr_val_3 = tmp_2;
        }
        if (!(ptr_val_3 == nullptr)) {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
            if (!(res_4 == 0u)) {
                if (!(ptr_val_3 == nullptr)) {
                    botw::abi::call<void>(0x03126af4u, (reinterpret_cast<u8*>(ptr_val_3) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x24u), heap);
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

void leave_ZoraHeroWarp2Player_029acaa0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1017853cu>("Ride");
    botw::abi::call<void>(0x0339bd18u, tmp_1, local_buf.ptr());
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x101784fcu;
    }
    if (!(tmp_1 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(tmp_1, 0xe8u, 0u, 0x104868f8u);
        if (!(res_3 == 0u)) {
            if (!(tmp_1 == nullptr)) {
                const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xb34u)) & 0xefffffffu);
                fieldAt<be<u32>>(tmp_1, 0xb34u) = tmp_4;
            }
        }
    }
    if (!(((~(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) + 0xffffffffu)) +
           static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u)) +
           ((static_cast<u64>(static_cast<u32>(fieldAt<u8>(tmp_1, 0x437u))) + 0xffffffffull) >>
            32)) != 0u)) {
        const u32 res_5 = botw::abi::call<u32>(0x02b1702cu, tmp_1);
        if (!(res_5 == 0u)) {
            botw::abi::call<void>(0x02b16f7cu, tmp_1);
        }
    }
    return;
}

void enter_DragonIceWaitRunel_02574fbc(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e3688u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        const u32 tmp_4 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
        fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_4);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867c0u);
        if (res_5 == 0u) {
            const u32 tmp_6 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
            fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_6);
        } else {
            if (ptr_val_3 == nullptr) {
                const u32 tmp_7 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
                fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_7);
            } else {
                const u32 res_8 = botw::abi::call<u32>(0x02013b4cu, ptr_val_3);
                if (res_8 == 0u) {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x100e36a8u>("\346\255\243\345\270\270\345\276\205\346\251\237"),
                        nullptr);
                    const u32 tmp_9 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
                    fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_9);
                } else {
                    aiChangeChildRaw(
                        reinterpret_cast<ksys::act::ai::Ai*>(self),
                        rodataStr<0x100e3698u>("\346\200\250\345\277\265\345\276\205\346\251\237"),
                        nullptr);
                    const u32 tmp_10 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
                    fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_10);
                }
            }
        }
    }
    return;
}

void calc_KeeseSwarmRoam_026e4824(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10116b7cu>("\347\247\273\345\213\225");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_1 == 0u)) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    if (val_5 == 0u) {
        botw::abi::call<void>(0x02546dfcu, self);
        return;
    } else {
        botw::abi::call<void>(0x026e42c4u, self, static_cast<f32>(fieldAt<be<f32>>(self, 0x30u)));
        const f32 ftmp_6 = (-(static_cast<f32>(fieldAt<be<f32>>(self, 0x34u))));
        fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_6);
        botw::abi::call<void>(0x02546c10u, self, 1u);
        return;
    }
}

void enter_PriestBossIronBall_02825d18(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x1013f7b0u>(
            "\346\272\226\345\202\231\345\256\214\344\272\206\345\276\205\343\201\241"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
    fieldAt<u8>(self, 0x50u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(self, 0x4f4u) = 0u;
    fieldAt<be<u32>>(self, 0x4f8u) = 0u;
    fieldAt<u8>(self, 0x51u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x52u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x53u) = static_cast<u8>(0u);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(tmp_1, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(tmp_1, 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x1013f680u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0x0u, 0u, 0x1048712cu);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_4, 0x284u) = 0u;
                fieldAt<u8>(ptr_val_4, 0x2ecu) = static_cast<u8>(1u);
                fieldAt<be<f32>>(ptr_val_4, 0x2e8u) = static_cast<f32>(0.0f);
            }
        }
    }
    return;
}

void enter_BeeSwarmReaction_0250f838(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104879bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104879bcu>() = 1u;
        botw::global_at<be<u32>, 0x104879c8u>() = 0x100d3fe0u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104879c8u);
        if (res_4 == 0u) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            if (ptr_val_3 != nullptr) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x364u)) | 0x80000000u);
                fieldAt<be<u32>>(ptr_val_3, 0x364u) = tmp_5;
                fieldAt<u8>(self, 0x20u) = static_cast<u8>(1u);
                botw::abi::call<void>(0x0250f23cu, self);
                botw::abi::call<void>(0x0250f57cu, self);
                return;
            } else {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    }
}

void leave_EnemyFortressChat_025ad550(ksys::act::ai::Ai* self) {
    const u32 res_1 = botw::abi::call<u32>(0x030ea310u, self);
    if (!(res_1 != 0u)) {
        void* ptr_val_5 =
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488178u>()) != 0u)) {
            auto* tmp_3 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
            botw::global_at<be<u32>, 0x10488178u>() = 1u;
            botw::global_at<be<u32>, 0x1048817cu>() = 0x100eaf94u;
            ptr_val_5 = tmp_3;
        }
        if (!(ptr_val_5 == nullptr)) {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u, 0x1048817cu);
            if (!(res_6 == 0u)) {
                if (!(ptr_val_5 == nullptr)) {
                    if (!((reinterpret_cast<u8*>(ptr_val_5) + 0x24u) ==
                          (reinterpret_cast<u8*>(ptr_val_5) + 0x224u))) {
                        void* loop_ptr_7 = (reinterpret_cast<u8*>(ptr_val_5) + 0x24u);
                        while (true) {
                            botw::abi::call<void>(
                                0x02b38a6cu, (reinterpret_cast<u8*>(self) + 0x34u), loop_ptr_7, 1u);
                            if ((reinterpret_cast<u8*>(loop_ptr_7) + 0x10u) !=
                                (reinterpret_cast<u8*>(ptr_val_5) + 0x224u)) {
                                loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x10u);
                                continue;
                            } else {
                                loop_ptr_7 = (reinterpret_cast<u8*>(loop_ptr_7) + 0x10u);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return;
}

bool init_LandHumGourmandEnemyNormal_02711ee8(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011b390u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return false;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        if (res_5 == 0u) {
            return false;
        } else {
            if (ptr_val_4 != nullptr) {
                auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x2e4u));
                fieldAt<gptr<void>>(tmp_6, 0x0u) = (reinterpret_cast<u8*>(self) + 0x2ecu);
                const u32 res_7 = botw::abi::call<u32>(0x026fb104u, self, heap);
                return (res_7 != 0u);
            } else {
                return false;
            }
        }
    }
}

void dtor_MagneGrabbedPartsRangeSelector_02758070(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x101251bcu>("");
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10125188u;
            ptr_val_3 = tmp_2;
        }
        if (!(ptr_val_3 == nullptr)) {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
            if (!(res_4 == 0u)) {
                if (!(ptr_val_3 == nullptr)) {
                    botw::abi::call<void>(0x03126cb0u, (reinterpret_cast<u8*>(ptr_val_3) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x2cu));
                }
            }
        }
        botw::abi::call<void>(0x02787c3cu, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_OneMemoryMagicBattle_027e35ac(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x1013599cu>("");
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10135968u;
            ptr_val_3 = tmp_2;
        }
        if (!(ptr_val_3 == nullptr)) {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
            if (!(res_4 == 0u)) {
                if (!(ptr_val_3 == nullptr)) {
                    botw::abi::call<void>(0x03126cb0u, (reinterpret_cast<u8*>(ptr_val_3) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x74u));
                }
            }
        }
        botw::abi::call<void>(0x0275673cu, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void dtor_TargetPartsPos_0292889c(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x10167c48u>("");
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10167c18u;
            ptr_val_3 = tmp_2;
        }
        if (!(ptr_val_3 == nullptr)) {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
            if (!(res_4 == 0u)) {
                if (!(ptr_val_3 == nullptr)) {
                    botw::abi::call<void>(0x03126cb0u, (reinterpret_cast<u8*>(ptr_val_3) + 0xbf0u),
                                          (reinterpret_cast<u8*>(self) + 0x24u));
                }
            }
        }
        botw::abi::call<void>(0x029198b0u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_TornadoRoot_02937db8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016af2cu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_7 = 0u;
    if (!(res_1 == 0u)) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        u32 val_6 = 0u;
        if (flag_3) {
            val_6 = 1u;
        } else {
            const bool flag_4 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
            u32 val_5 = 0u;
            if (!(!flag_4)) {
                val_5 = 1u;
            }
            val_6 = val_5;
        }
        val_7 = val_6;
    }
    if (!(val_7 == 0u)) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1016af34u>("\345\211\212\351\231\244"), nullptr);
    }
    return;
}

void enter_AssassinBossAttackSeq_024ea5e8(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100cd5b0u;
    const u32 res_2 = botw::abi::call<u32>(0x024ebddcu, tmp_1, local_buf.ptr(), 2u);
    u32 val_5 = 1u;
    if (!(res_2 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100cd5a4u;
        const u32 res_3 = botw::abi::call<u32>(0x024ebddcu, tmp_1,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1u);
        u32 val_4 = 1u;
        if (!(res_3 != 0u)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    if ((val_5 & 0xffu) == 0u) {
        botw::abi::call<void>(0x0289849cu, self, params);
        return;
    } else {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x100cd5bcu>("\345\276\214\350\241\214\345\213\225"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
        return;
    }
}

void applyParamsCapturedActorRoot_02534cb4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)) == nullptr) {
        const u32 tmp_4 =
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u));
        fieldAt<u8>(self, 0x9cu) = static_cast<u8>(tmp_4);
        const u32 res_5 =
            botw::abi::call<u32>(0x0339a288u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        if (!(res_5 == 0u)) {
            fieldAt<u8>(self, 0x9du) = static_cast<u8>(1u);
        }
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
                0xacu))) != 4) {
            const u32 tmp_8 =
                static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x54u)), 0x0u));
            fieldAt<u8>(self, 0x9cu) = static_cast<u8>(tmp_8);
            const u32 res_10 =
                botw::abi::call<u32>(0x0339a288u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (!(res_10 == 0u)) {
                fieldAt<u8>(self, 0x9du) = static_cast<u8>(1u);
            }
        } else {
            fieldAt<u8>(self, 0x9cu) = static_cast<u8>(1u);
            const u32 res_13 =
                botw::abi::call<u32>(0x0339a288u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            if (!(res_13 == 0u)) {
                fieldAt<u8>(self, 0x9du) = static_cast<u8>(1u);
            }
        }
    }
    auto* tmp_14 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x100d82e0u;
    const u32 res_15 =
        botw::abi::call<u32>(0x0315bc74u, static_cast<u32>(fieldAt<be<u32>>(tmp_14, 0x390u)),
                             local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
    if (!(res_15 == 0u)) {
        const u32 tmp_17 =
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(local_buf.ptr(), 0x0u)), 0x0u));
        fieldAt<u8>(self, 0x9eu) = static_cast<u8>(tmp_17);
    }
    return;
}

bool init_DgnObj_DLC_Faucet_025620f8(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 tmp_3 =
        ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf8u)) == 0u)
             ? 1u
             : 0u);
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(tmp_3);
    if (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf8u)) == 0u)
             ? 1u
             : 0u) != 0u) {
        return true;
    } else {
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
            botw::global_at<be<u32>, 0x10485ce4u>() = 0x100e0488u;
            ptr_val_5 = tmp_4;
        }
        if (ptr_val_5 == nullptr) {
            return false;
        } else {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u, 0x10485ce4u);
            if (res_6 == 0u) {
                return false;
            } else {
                if (ptr_val_5 != nullptr) {
                    fieldAt<gptr<void>>(ptr_val_5, 0x70cu) = (reinterpret_cast<u8*>(self) + 0x44u);
                    return true;
                } else {
                    return false;
                }
            }
        }
    }
}

bool isChangeableGiantEscapeFromDamageWater_026541f8(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10100e3cu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        const u32 res_2 = botw::abi::call<u32>(0x037b7e30u, self);
        return (res_2 != 0u);
    } else {
        auto* ptr_res_3 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 44u);
        if (ptr_res_3 == nullptr) {
            const u32 res_4 = botw::abi::call<u32>(0x037b7e30u, self);
            return (res_4 != 0u);
        } else {
            const u32 res_5 = botw::abi::call<u32>(0x037b7e30u, self);
            u32 val_7 = 0u;
            if (!(res_5 == 0u)) {
                u32 val_6 = 0u;
                if (!(((~(((static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x258u)) & 0xffffu) ^
                           0x17u) +
                          0xffffffffu)) +
                       ((static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x258u)) & 0xffffu) ^ 0x17u) +
                       ((static_cast<u64>(
                             ((static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x258u)) & 0xffffu) ^
                              0x17u)) +
                         0xffffffffull) >>
                        32)) == 0u)) {
                    val_6 = 1u;
                }
                val_7 = val_6;
            }
            return ((val_7 & 0xffu) != 0u);
        }
    }
}

void calc_GuardianBeamAttack_0267814c(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0267ac6cu);
    auto* ptr_res_1 = botw::abi::call<void*>(0x0267ad3cu, self);
    if (ptr_res_1 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(ptr_res_1, 0x7dcu));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c18u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(ptr_res_1, 0x7dcu));
            botw::global_at<be<u32>, 0x10486c18u>() = 1u;
            botw::global_at<be<u32>, 0x10486c14u>() = 0x10106900u;
            ptr_val_5 = tmp_3;
        }
        if (ptr_val_5 == nullptr) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        } else {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x4u, 0u, 0x10486c14u);
            if (res_6 == 0u) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                if (ptr_val_5 != nullptr) {
                    botw::abi::call<void>(0x02677764u, self,
                                          (reinterpret_cast<u8*>(ptr_val_5) + 0x28u));
                    return;
                } else {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                }
            }
        }
    }
}

bool init_LastBossBeamAttackRoot_0271796c(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1011c368u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011c430u;
                botw::abi::call<void>(0x03126af4u, (reinterpret_cast<u8*>(ptr_val_4) + 0xbf0u),
                                      local_buf.ptr(), heap);
            }
        }
    }
    botw::abi::call<void>(0x02717630u, self);
    return true;
}

void calc_WeakStateSelecter_0296f6a0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) == 0u)) {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) == 0u) {
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10170cb0u>(
                "\351\200\232\345\270\270\343\203\242\343\203\274\343\203\211");
            const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (!((res_5 ^ 0x1u) == 0u)) {
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x10170cb0u>(
                        "\351\200\232\345\270\270\343\203\242\343\203\274\343\203\211"),
                    nullptr);
            }
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10170ca0u>(
                "\345\274\261\347\202\271\343\203\242\343\203\274\343\203\211");
            const u32 res_10 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if (!((res_10 ^ 0x1u) == 0u)) {
                aiChangeChildRaw(
                    reinterpret_cast<ksys::act::ai::Ai*>(self),
                    rodataStr<0x10170ca0u>(
                        "\345\274\261\347\202\271\343\203\242\343\203\274\343\203\211"),
                    nullptr);
            }
        }
    }
    return;
}

void leave_BowEquiped_025254a8(ksys::act::ai::Ai* self) {
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) != 0u) {
        botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x20u));
    } else {
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x24u)) == 0u)) {
            botw::abi::call<void>(0x0378c734u, (reinterpret_cast<u8*>(self) + 0x20u));
        }
    }
    const u32 res_1 =
        botw::abi::call<u32>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        botw::abi::call<void>(0x0378a374u, res_1, 0u);
    }
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104864a4u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_7 = (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xa14u)) & 0xff3fu);
                fieldAt<be<u16>>(ptr_val_4, 0xa14u) = static_cast<u16>(tmp_7);
            }
        }
    }
    return;
}

void enter_GanonStateChangeRoot_026465b0(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549de8u>());
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549decu>());
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549df0u>());
        const f32 ftmp_5 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) *
            static_cast<f64>(-29.0f));
        const f32 ftmp_6 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
            static_cast<f64>(-29.0f));
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_4;
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_9;
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) =
            static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_7) * static_cast<f64>(-29.0f)));
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_10;
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_11;
        botw::abi::call<void>(0x0344a2fcu, res_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
        botw::abi::call<void>(0x0344a2d0u, res_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    }
    botw::abi::call<void>(0x026464b0u, self);
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(600.0f);
    return;
}

void enter_GolemRootBase_02663550(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101036a8u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 = (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x708u)) & 0xfffffffeu);
                fieldAt<u8>(ptr_val_3, 0x708u) = static_cast<u8>(tmp_5);
            }
        }
    }
    botw::abi::call<void>(0x025e754cu, self, params);
    const u32 res_6 =
        botw::abi::call<u32>(0x02b17090u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_6;
    botw::abi::call<void>(0x02b17830u, local_buf.ptr(),
                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return;
}

bool init_NPCWander_027d1898(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x027c4c2cu);
    if (res_1 != 0u) {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104868f4u>() = 1u;
            botw::global_at<be<u32>, 0x104868f8u>() = 0x10133348u;
            ptr_val_3 = tmp_2;
        }
        void* ptr_val_6 = nullptr;
        if (ptr_val_3 == nullptr) {
            ptr_val_6 = nullptr;
        } else {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104868f8u);
            void* ptr_val_5 = ptr_val_3;
            if (!(res_4 != 0u)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        fieldAt<gptr<void>>(self, 0x7cu) = ptr_val_6;
        if (!(ptr_val_6 == nullptr)) {
            fieldAt<gptr<void>>(self, 0x84u) = (reinterpret_cast<u8*>(ptr_val_6) + 0x540u);
        }
        return true;
    } else {
        return false;
    }
}

void calc_RupeeRabbitNormal_02879780(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    botw::abi::call<void>(0x027f517cu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014bf68u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1014bf70u>(
            "\343\203\200\343\203\241\343\203\274\343\202\270\351\200\203\350\265\260");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    if (!(val_4 == 0u)) {
        if (!(((static_cast<u32>(fieldAt<be<u32>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                    0x10u)) >>
                6u) &
               0x1u) != 0u)) {
            const u32 tmp_7 =
                (static_cast<u32>(fieldAt<be<u32>>(
                     rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u)),
                     0x10u)) |
                 0x40u);
            auto* tmp_8 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3b0u));
            fieldAt<be<u32>>(tmp_8, 0x10u) = tmp_7;
        }
    }
    return;
}

void loadParams_EnemyFortressWait_025aec20(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x025ff1a4u, self);
    botw::abi::call<void>(0x025b1db8u, (reinterpret_cast<u8*>(self) + 0x3cu));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eb3c0u;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x30u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eb3b8u;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x34u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100eb3d8u>("FortressEatPer");
    botw::abi::call<void>(0x030e9ff4u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100eb3c8u;
    botw::abi::call<void>(0x030e9facu, self, (reinterpret_cast<u8*>(self) + 0x28u),
                          local_buf.ptr());
    return;
}

bool isChangeablePreyNormal_027f5fa8(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10138facu;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_6 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10138fbcu>(
            "\343\203\200\343\203\241\343\203\274\343\202\270\351\200\203\350\265\260");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_5 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x10138fb4u>("\346\210\246\351\227\230");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_4 = 1u;
            if (!(res_3 != 0u)) {
                val_4 = 0u;
            }
            val_5 = val_4;
        }
        val_6 = val_5;
    }
    return (((val_6 == 0u) ? 1u : 0u) != 0u);
}

bool isFinishedSeqTwoAction_02898754(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    u32 val_8 = 1u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u)) {
        const u32 res_1 = virtualCall<u32>(self, 0xcu, 33u);
        u32 val_7 = 1u;
        if (!(res_1 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10151524u;
            const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_6 = 0u;
            if (res_2 == 0u) {
                val_6 = 0u;
            } else {
                auto* child_3 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_4 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_3));
                u32 val_5 = 1u;
                if (!(flag_4)) {
                    val_5 = 0u;
                }
                val_6 = val_5;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    return ((val_8 & 0xffu) != 0u);
}

void calc_ViewWaitEndWhenAimed_02960ad8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x50u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4cu));
    fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
    const u32 res_4 = botw::abi::call<u32>(
        0x0295813cu, local_buf.ptr(), tmp_2, (reinterpret_cast<u8*>(self) + 0x5cu), 1u,
        static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x0u))),
        static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))));
    if (res_4 == 0u) {
        botw::abi::call<void>(0x02935ac0u, self);
        return;
    } else {
        if (static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u))) > 0) {
            const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(
                                   rawPtr(fieldAt<gptr<void>>(self, 0x48u)), 0x0u)) ^
                               0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x44u))) <
                  static_cast<f64>(static_cast<f32>(
                      (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                       static_cast<f64>(4503601774854144.0)))))) {
                const f32 ftmp_7 = static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
                     static_cast<f64>(4503601774854144.0)));
                fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_7);
            }
            botw::abi::call<void>(0x02935ac0u, self);
            return;
        } else {
            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        }
    }
}

void enter_ZoraHeroWarp2Player_029ac854(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10178518u>("Ride");
    botw::abi::call<void>(0x0339bd38u, tmp_1, local_buf.ptr());
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x101784fcu;
    }
    if (!(tmp_1 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(tmp_1, 0xe8u, 0u, 0x104868f8u);
        if (!(res_3 == 0u)) {
            if (!(tmp_1 == nullptr)) {
                const u32 tmp_4 = (static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0xb34u)) | 0x10000000u);
                fieldAt<be<u32>>(tmp_1, 0xb34u) = tmp_4;
            }
        }
    }
    botw::abi::call<void>(0x029ac844u, self);
    return;
}

void enter_PlayerZoraRide_02d30b04(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    botw::abi::call<void>(0x02d85874u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(self, 0x91u) = static_cast<u8>(1u);
    fieldAt<u8>(self, 0x90u) = static_cast<u8>(0u);
    const u32 res_2 = botw::abi::call<u32>(0x0378af6cu, tmp_1);
    if (!(res_2 != 0u)) {
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x1046ce48u>());
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        const u32 res_4 = botw::abi::call<u32>(0x03172cc0u, tmp_3, local_buf.ptr());
        if (!(res_4 == 0u)) {
            botw::abi::call<void>(0x030e58b0u, local_buf.ptr(),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
        }
        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
    }
    botw::abi::call<void>(0x02d754ecu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 res_5 = botw::abi::call<u32>(0x037b84ecu, self);
    if (!(res_5 != 0u)) {
        botw::abi::call<void>(0x02d30b00u, self, 0x101e2680u, 0x0u);
    }
    return;
}

void leave_HorseGoToEatAI_032d79d0(ksys::act::ai::Ai* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048688cu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x1048688cu>() = 1u;
        botw::global_at<be<u32>, 0x104868f0u>() = 0x102a9f38u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104868f0u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    if (!(ptr_val_5 == nullptr)) {
        botw::abi::call<void>(0x032e64b4u, ptr_val_5,
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)));
    }
    const u32 res_6 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 130u);
    if (!(res_6 == 0u)) {
        botw::abi::call<void>(0x032fdfbcu, (res_6 + 0x8u), 0u);
    }
    return;
}

bool handleMessage_DoorRoot_0256c6e8(ksys::act::ai::Ai* self, const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(self, 0x74u)) != 0u) {
        return false;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e21d0u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_4 = 0u;
        if (!(res_2 == 0u)) {
            u32 val_3 = 0u;
            if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)) !=
                  0u)) {
                val_3 = 1u;
            }
            val_4 = val_3;
        }
        if (val_4 == 0u) {
            return false;
        } else {
            const u32 res_5 =
                botw::abi::call<u32>(0x02b3637cu, (reinterpret_cast<u8*>(self) + 0x58u), message);
            return (res_5 != 0u);
        }
    }
}

void calc_PreyDropItemRoot_027eee80(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x027fc3c8u, self);
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x168u))) <
          static_cast<s32>(static_cast<u32>(
              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x14cu)), 0x0u))))) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x158u));
        u32 val_5 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x158u))) >
              static_cast<f64>(1.1920929e-07f))) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x10138824u>("\345\274\267\345\210\266\346\266\210\345\216\273");
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_4 = 0u;
            if (!(res_3 != 0u)) {
                val_4 = 1u;
            }
            val_5 = val_4;
        }
        if (!(val_5 == 0u)) {
            aiChangeChildRaw(
                reinterpret_cast<ksys::act::ai::Ai*>(self),
                rodataStr<0x10138824u>("\345\274\267\345\210\266\346\266\210\345\216\273"),
                nullptr);
        }
    }
    return;
}

void applyParamsPreyNormal_027f6300(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10138d48u;
        ptr_val_3 = tmp_2;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_val_3 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        void* ptr_val_5 = ptr_val_3;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<void>>(self, 0x6cu) = ptr_val_6;
    if (rawPtr(fieldAt<gptr<void>>(tmp_7, 0x390u)) == nullptr) {
        const u32 tmp_10 =
            static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u));
        fieldAt<u8>(self, 0x108u) = static_cast<u8>(tmp_10);
    } else {
        if (static_cast<s32>(static_cast<u32>(
                fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(tmp_7, 0x390u)), 0xacu))) != 4) {
            const u32 tmp_14 =
                static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u));
            fieldAt<u8>(self, 0x108u) = static_cast<u8>(tmp_14);
        } else {
            fieldAt<u8>(self, 0x108u) = static_cast<u8>(1u);
        }
    }
    return;
}

bool init_WolfLinkGoToTarget_02993708(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x026b37ccu, self);
    if (res_1 == 0u) {
        return false;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10488100u>() = 1u;
            botw::global_at<be<u32>, 0x10488104u>() = 0x10175b78u;
            ptr_val_4 = tmp_3;
        }
        void* ptr_val_7 = nullptr;
        if (ptr_val_4 == nullptr) {
            ptr_val_7 = nullptr;
        } else {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10488104u);
            void* ptr_val_6 = ptr_val_4;
            if (!(res_5 != 0u)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        fieldAt<gptr<void>>(self, 0x7cu) = ptr_val_7;
        if (ptr_val_7 != nullptr) {
            return true;
        } else {
            return false;
        }
    }
}

bool init_WolfLinkLeadToTarget_02993ee4(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x02729ae8u, self);
    if (res_1 == 0u) {
        return false;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10488100u>() = 1u;
            botw::global_at<be<u32>, 0x10488104u>() = 0x10175dd8u;
            ptr_val_4 = tmp_3;
        }
        void* ptr_val_7 = nullptr;
        if (ptr_val_4 == nullptr) {
            ptr_val_7 = nullptr;
        } else {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10488104u);
            void* ptr_val_6 = ptr_val_4;
            if (!(res_5 != 0u)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        fieldAt<gptr<void>>(self, 0x60u) = ptr_val_7;
        if (ptr_val_7 != nullptr) {
            return true;
        } else {
            return false;
        }
    }
}

void leave_GuardianMiniBattle_02681214(ksys::act::ai::Ai* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486330u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486330u>() = 1u;
        botw::global_at<be<u32>, 0x10486334u>() = 0x101082c8u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10486334u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 150u, 3u);
                if (!(res_6 != 0u)) {
                    botw::abi::call<void>(0x0267e3d4u, self);
                }
            }
        }
    }
    botw::abi::call<void>(0x02596e60u, self);
    return;
}

void leave_NPCAvoid_02792c24(ksys::act::ai::Ai* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x1012d784u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104868f8u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                u32 val_9 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xb34u));
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) == 5)) {
                    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xb34u));
                    fieldAt<be<u32>>(ptr_val_4, 0xb7cu) = 3u;
                    val_9 = tmp_8;
                }
                fieldAt<be<u32>>(ptr_val_4, 0xb34u) = (val_9 & 0xefffffffu);
            }
        }
    }
    botw::abi::call<void>(0x0294c5ccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u);
    return;
}

void loadParams_PriestBossWarpToSafePos_028437fc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x027fea3cu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10143c30u>("OffsetY");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10143c38u;
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10143c40u;
    botw::abi::call<void>(0x030ea23cu, self, (reinterpret_cast<u8*>(self) + 0x2cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10143c4cu;
    botw::abi::call<void>(0x030ea1f4u, self, (reinterpret_cast<u8*>(self) + 0x30u),
                          local_buf.ptr());
    return;
}

void enter_RemainsWaterBattleRoot_02863ac8(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(-1.0f);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x30u));
    fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(0.0f);
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u));
    fieldAt<u8>(self, 0x72u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x71u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x68u) = static_cast<f32>(0.0f);
    fieldAt<u8>(self, 0x6fu) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x5cu) = static_cast<f32>(ftmp_2);
    fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x70u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x6eu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x6du) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x60u) = static_cast<f32>(ftmp_2);
    botw::abi::call<void>(0x028639a4u, self);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10148f7cu>("Demo344_1");
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10148f7cu>("Demo344_1");
    botw::abi::call<void>(0x02b271d4u, (reinterpret_cast<u8*>(self) + 0x74u), tmp_4,
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x02b27414u, (reinterpret_cast<u8*>(self) + 0x74u));
    return;
}

void enter_SelfXRotSelector_0288d2b4(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    const f32 front_y = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x210u);
    const f32 angle = botw::abi::call<f32>(0x04211088u, clampAbs(front_y, 1.0f));
    const f32 threshold = fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u);
    const char* child = std::fabs(angle) < threshold
                            ? rodataStr<0x1014ec9cu>("\346\234\252\346\272\200")
                            : rodataStr<0x1014ec94u>("\344\273\245\344\270\212");
    aiChangeChildRaw(self, child, params);
}

void enter_WizzrobeWeatherMagic_02989658(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048e314u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        botw::global_at<be<u32>, 0x1048e314u>() = 1u;
        botw::global_at<be<u32>, 0x1048e310u>() = 0x10174a60u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0x0u, 0u, 0x1048e310u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    auto* tmp_8 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<void>>(self, 0x48u) = ptr_val_7;
    auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(-1.0f);
    const f32 ftmp_10 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_8, 0x214u))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_9, 0x0u))));
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_10);
    botw::abi::call<void>(0x02989548u, self);
    return;
}

bool isFinishedEnemyRandomRepeatSideStep_025d7a38(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    u32 val_10 = 1u;
    if (!((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) != 0u)) {
        u32 val_9 = 0u;
        if (static_cast<s32>((static_cast<u32>(static_cast<s32>(
                                  static_cast<s8>(static_cast<u32>(fieldAt<u8>(self, 0x40u))))) +
                              0xffffffffu)) > 0) {
            val_9 = 0u;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100efa78u;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_8 = 0u;
            if (res_4 == 0u) {
                val_8 = 0u;
            } else {
                auto* child_5 =
                    reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
                const bool flag_6 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_5));
                u32 val_7 = 1u;
                if (!(flag_6)) {
                    val_7 = 0u;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    return ((val_10 & 0xffu) != 0u);
}

void calc_DungeonCannonBallAutoDelete_02582b30(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e4db0u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 == 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 tmp_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x25cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_3;
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x260u));
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x264u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_5;
        const f32 fres_6 =
            botw::abi::call<f32>(0x03c6fcf0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        if (!(static_cast<f64>(fres_6) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))) {
            botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x28u));
        }
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) >
              static_cast<f64>(1.1920929e-07f))) {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x100e4db8u>("\346\266\210\346\273\205"), nullptr);
        }
    }
    return;
}

void leave_GanonBattleOnWallRoot_02633b74(ksys::act::ai::Ai* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fbd3cu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10488f38u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                if (!(((static_cast<u32>(fieldAt<be<u16>>(ptr_val_2, 0xec8u)) >> 2u) & 0x1u) ==
                      0u)) {
                    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(900.0f);
                    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(-1.0f);
                    fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(900.0f);
                }
            }
        }
    }
    return;
}

bool isFailedLynelThreeBreathAttack_02755364(const ksys::act::ai::Ai* self) {
    u32 val_10 = 1u;
    if (!(((static_cast<u32>(fieldAt<u8>(self, 0xbu)) >> 1u) & 0x1u) != 0u)) {
        auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_2 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_9 = 0u;
        if (flag_2) {
            const f32 result = botw::abi::call<f32>(0x027549e4u, self);
            const u32 res_3 = botw::abi::call<u32>(0x02754b08u, self, result);
            u32 val_4 = 1u;
            if (!(res_3 != 0u)) {
                val_4 = 0u;
            }
            val_9 = val_4;
        } else {
            const bool flag_5 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            u32 val_8 = 0u;
            if (!flag_5) {
                val_8 = 0u;
            } else {
                const f32 result = botw::abi::call<f32>(0x027549e4u, self);
                const u32 res_6 = botw::abi::call<u32>(0x02754b08u, self, result);
                u32 val_7 = 1u;
                if (!(res_6 != 0u)) {
                    val_7 = 0u;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    return ((val_10 & 0xffu) != 0u);
}

void enter_NPCAttentionAI_0278ff44(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_3 = static_cast<u32>(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                                           rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) *
                                       30);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_3 ^ 0x80000000u);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x34u));
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const f32 ftmp_8 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(-1.0f);
    const u32 res_10 = botw::abi::call<u32>(0x02b66890u, tmp_6, (tmp_7 + 0x1f8u),
                                            static_cast<f32>(fieldAt<be<f32>>(self, 0x44u)));
    if (res_10 == 0u) {
        botw::abi::call<void>(0x0278fe6cu, self);
        return;
    } else {
        virtualCall<void>(self, 0xcu, 33u);
        return;
    }
}

void leave_SiteBossSpearAttackRoot_028d1f90(ksys::act::ai::Ai* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101592b8u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xf00u)) >> 13u) & 0x1u) !=
                      0u)) {
                    botw::abi::call<void>(0x037b8798u, self, rodataStr<0x1015949cu>("ForceRepair"),
                                          0u, 0u, 0u);
                }
            }
        }
    }
    return;
}

bool handleMessage_SwitchWindHit_02917738(ksys::act::ai::Ai* self, const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x101641e8u>("\343\202\252\343\203\225\345\276\205\346\251\237");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!((res_1 ^ 0x1u) == 0u)) {
        auto* ptr_res_2 = virtualCall<void*>(message, 0x0u, 3u);
        u32 val_4 = 0u;
        if (!(static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u)) != 0x8000080u)) {
            fieldAt<u8>(self, 0x2au) = static_cast<u8>(1u);
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    u32 val_6 = 1u;
    if (!(val_5 != 0u)) {
        val_6 = 0u;
    }
    return ((val_6 & 0xffu) != 0u);
}

void leave_LynelArrowBattle_02739a5c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x44u>> local_buf;
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 tmp_3 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(0.0f);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x34u) = 0xffffffffu;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 5u;
    fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(1.0f);
    fieldAt<u8>(local_buf.ptr(), 0x38u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(local_buf.ptr(), 0x30u) = static_cast<f32>(1.0f);
    botw::abi::call<void>(0x0294caa0u, tmp_2, tmp_3, local_buf.ptr());
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
    botw::abi::call<void>(0x02596e60u, self);
    return;
}

void enter_MiniGolemLifted_02768094(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x025b7b3cu, self);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
        botw::global_at<be<u32>, 0x10488914u>() = 1u;
        botw::global_at<be<u32>, 0x10488918u>() = 0x10128678u;
        ptr_val_4 = tmp_3;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0x0u, 0u, 0x10488918u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xcu)) | 0x1u);
                fieldAt<be<u16>>(ptr_val_4, 0xcu) = static_cast<u16>(tmp_6);
            }
        }
    }
    botw::abi::call<void>(0x0294f720u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 4u,
                          (reinterpret_cast<u8*>(self) + 0x44u));
    return;
}

void leave_MiniGolemLifted_02768310(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x44u));
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x40u)), 0x0u));
        botw::global_at<be<u32>, 0x10488914u>() = 1u;
        botw::global_at<be<u32>, 0x10488918u>() = 0x10128678u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u, 0x10488918u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                const u32 tmp_7 =
                    (static_cast<u32>(fieldAt<be<u16>>(ptr_val_5, 0xcu)) & 0xfffffffeu);
                fieldAt<be<u16>>(ptr_val_5, 0xcu) = static_cast<u16>(tmp_7);
            }
        }
    }
    botw::abi::call<void>(0x025b8398u, self);
    return;
}

void enter_RopeRoot_02878cb8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b18u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b18u>() = 1u;
        botw::global_at<be<u32>, 0x10486b14u>() = 0x1014bc1cu;
        ptr_val_3 = tmp_2;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_val_3 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10486b14u);
        void* ptr_val_5 = ptr_val_3;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    fieldAt<gptr<void>>(self, 0x34u) = ptr_val_6;
    botw::abi::call<void>(0x0378dce8u, (reinterpret_cast<u8*>(self) + 0x28u), ptr_val_6, 0x0u);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1014bc2cu>("\351\200\232\345\270\270"), nullptr);
    return;
}

void enter_StalEnemyReaction_028efc88(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1015d3b8u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) | 0x2u);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    botw::abi::call<void>(0x025a1ce8u, self, params);
    return;
}

void enter_TrolleyOnRail_029408a8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
        botw::abi::call<void>(
            0x0348cfa4u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)),
            static_cast<f32>(1.0f));
        const u32 res_2 = botw::abi::call<u32>(0x03487148u, tmp_1);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_2;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_2;
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xcu;
        const u32 res_4 = botw::abi::call<u32>(0x02b6768cu, tmp_3, 0x0u);
        botw::abi::call<void>(0x03487678u, tmp_1, local_buf.ptr(),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u), res_4);
    }
    const u32 tmp_5 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
    fieldAt<be<u32>>(self, 0x3cu) = 0u;
    fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_5);
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(0.0f);
    return;
}

void enter_DragonReturn_0257754c(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0257731cu, self);
    const f32 ftmp_1 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u));
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(ftmp_1);
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e3c58u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u, 0x104867c0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                const u32 tmp_7 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0x1804u)) | 0x20000000u);
                fieldAt<be<u32>>(ptr_val_5, 0x1804u) = tmp_7;
            }
        }
    }
    return;
}

void enter_DragonTurn_0257f210(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e45b0u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867c0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                botw::abi::call<void>(0x0257efd0u, self);
                const u32 tmp_7 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
                const f32 ftmp_8 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
                fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_7);
                fieldAt<be<f32>>(self, 0x4cu) = static_cast<f32>(ftmp_8);
            }
        }
    }
    return;
}

bool init_EarthReleaseAttack_0258ceec(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100e7168u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x03126af4u, (reinterpret_cast<u8*>(ptr_val_2) + 0xbf0u),
                                      (reinterpret_cast<u8*>(self) + 0x3cu), heap);
            }
        }
    }
    return true;
}

void leave_GanonReaction_02644ed4(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x025a1dd8u, self);
    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fe7c4u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10488f38u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                const u32 tmp_6 =
                    (static_cast<u32>(fieldAt<be<u16>>(ptr_val_4, 0xec8u)) & 0xffffff7fu);
                fieldAt<be<u16>>(ptr_val_4, 0xec8u) = static_cast<u16>(tmp_6);
            }
        }
    }
    botw::abi::call<void>(0x02b7580cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    return;
}

void calc_MetalObjectFixed_02763d40(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1012791cu>("\345\233\272\345\256\232\344\270\255");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_1 == 0u)) {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        u32 val_4 = 0u;
        if (!(!flag_3)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    if (!(val_5 == 0u)) {
        const u32 res_6 = botw::abi::call<u32>(0x02763c90u, self);
        if (!(res_6 == 0u)) {
            botw::abi::call<void>(0x02763bf4u, self);
        }
    }
    return;
}

void calc_DgnObj_DLC_SliderBlock_025630e8(ksys::act::ai::Ai* self) {
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
              0u)) {
            const u32 tmp_1 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
            const u32 res_2 = botw::abi::call<u32>(
                0x03792e2cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c258u>()));
            if (res_2 == 0u) {
                botw::abi::call<void>(0x0348c418u, tmp_1, static_cast<f32>(200.0f));
                botw::abi::call<void>(0x0348c4a0u, tmp_1, static_cast<f32>(200.0f));
            } else {
                botw::abi::call<void>(0x0348c418u, tmp_1, static_cast<f32>(1.0f));
                botw::abi::call<void>(0x0348c4a0u, tmp_1, static_cast<f32>(1.0f));
            }
        }
    }
    return;
}

void enter_GanonBattleRoot_02634d00(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fbfd0u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10488f38u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                botw::abi::call<void>(0x026346a0u, self, local_buf.ptr());
            }
        }
    }
    botw::abi::call<void>(0x02634b1cu, self);
    fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
    return;
}

void leave_GolemRootBase_02663abc(ksys::act::ai::Ai* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101036a8u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 = (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x708u)) | 0x1u);
                fieldAt<u8>(ptr_val_3, 0x708u) = static_cast<u8>(tmp_5);
            }
        }
    }
    botw::abi::call<void>(0x02663a10u, self);
    botw::abi::call<void>(0x025e83d8u, self);
    return;
}

void loadParams_Arrow_026fca44(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x39cu)) ==
          0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011a390u;
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x80u),
                              local_buf.ptr());
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1011a39cu>("GroundHitTime");
        botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x84u),
                              local_buf.ptr());
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011a3acu;
        botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x88u),
                              local_buf.ptr());
    }
    return;
}

void leave_LynelNavMoveNoStop_027459a0(ksys::act::ai::Ai* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101227c8u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (res_3 != 0u) {
            if (!(ptr_val_2 == nullptr)) {
                if (!(rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0xd20u)) == nullptr)) {
                    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(ptr_val_2, 0xd20u));
                    fieldAt<be<u32>>(tmp_4, 0x4u) = 0xffffffffu;
                }
            }
            return;
        } else {
            return;
        }
    }
}

void leave_EnemyBattle_02596e60(ksys::act::ai::Ai* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100e82e0u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x104867b8u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xa0cu)) & 0x1u) == 0u)) {
                    botw::abi::call<void>(0x02596b9cu, self);
                }
            }
        }
    }
    return;
}

void enter_GuardianMiniOnNoNavMesh_0268e5f0(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
    fieldAt<be<u16>>(self, 0x3cu) = static_cast<u16>(0u);
    const u32 res_1 = botw::abi::call<u32>(0x0268e0a0u, self);
    if (!(res_1 == 0u)) {
        const u32 tmp_4 =
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ^
             0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_4;
        const f32 ftmp_5 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_5);
        fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_5);
        fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(-1.0f);
    }
    botw::abi::call<void>(0x0268e5e0u, self, params);
    return;
}

void enter_SeqRandomRepeat_02895374(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    if (static_cast<s32>(static_cast<u32>(
            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))) > 0) {
        const u32 tmp_1 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
        const u32 tmp_2 =
            ((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) +
              0x1u) -
             static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
        const u32 res_3 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(self, 0x2cu) =
            (static_cast<u32>((static_cast<u64>(res_3) * static_cast<u64>(tmp_2)) >> 32) + tmp_1);
        botw::abi::call<void>(0x02895364u, self, params);
    } else {
        fieldAt<be<u32>>(self, 0x2cu) = 0u;
        botw::abi::call<void>(0x02895364u, self, params);
    }
    return;
}

void enter_BokoblinRestraint_0251ca8c(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x02b5d7f8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(res_1);
    const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x364u)) | 0x2000000u);
    fieldAt<be<u32>>(tmp_2, 0x364u) = tmp_3;
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_5 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    fieldAt<be<u32>>(tmp_4, 0x364u) = tmp_5;
    botw::abi::call<void>(0x0251c9b4u, self);
    const u32 tmp_7 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u)) ^
         0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_7;
    const f32 ftmp_8 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(self, 0x44u) = static_cast<f32>(ftmp_8);
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(-1.0f);
    return;
}

bool isFinishedDrawnSwordBowSelect_02581798(const ksys::act::ai::Ai* self) {
    if ((static_cast<u32>(fieldAt<u8>(self, 0xbu)) & 0x1u) == 0u) {
        auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_2 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_2)) {
            const u32 res_3 = botw::abi::call<u32>(0x025816a0u, self);
            val_4 = ((res_3 ^ 0x1u) & 0xffu);
        }
        return (val_4 != 0u);
    } else {
        return true;
    }
}

bool isFailedDrawnSwordBowSelect_02581834(const ksys::act::ai::Ai* self) {
    if (((static_cast<u32>(fieldAt<u8>(self, 0xbu)) >> 1u) & 0x1u) == 0u) {
        auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_2 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 0u;
        if (!(!flag_2)) {
            const u32 res_3 = botw::abi::call<u32>(0x025816a0u, self);
            val_4 = ((res_3 ^ 0x1u) & 0xffu);
        }
        return (val_4 != 0u);
    } else {
        return true;
    }
}

void enter_EnemyMoveToGround_025be16c(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<u32>>(self, 0x2cu) = 2u;
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(-1.0f);
    const u32 res_5 = botw::abi::call<u32>(0x025bde90u, self);
    if (res_5 == 0u) {
        botw::abi::call<void>(0x025be0bcu, self);
        return;
    } else {
        botw::abi::call<void>(0x025be014u, self);
        return;
    }
}

void leave_GiantArmorAsWeakPoint_02651d14(ksys::act::ai::Ai* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b3cu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b3cu>() = 1u;
        botw::global_at<be<u32>, 0x10486b40u>() = 0x10100660u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x10486b40u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_3, 0x830u) = 0u;
            }
        }
    }
    botw::abi::call<void>(0x02652834u);
    return;
}

void enter_LastBossNormalWarpRoot_0271b584(ksys::act::ai::Ai* self,
                                           ksys::act::ai::InlineParamPack* params) {
    virtualCall<void>(self, 0xcu, 33u, params);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1011cc78u;
        ptr_val_4 = tmp_1;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                botw::abi::call<void>(0x02489020u, ptr_val_4);
            }
        }
    }
    return;
}

bool isChangeableNPCAttack_0278fc5c(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012d238u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x1012d240u;
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_3 = 1u;
        if (!(res_2 != 0u)) {
            val_3 = 0u;
        }
        val_4 = val_3;
    }
    return (((val_4 == 0u) ? 1u : 0u) != 0u);
}

void loadParams_RailMoveWithClose_0284bf68(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x025117bcu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10145074u;
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x6cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10145068u>("FarDistance");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x70u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10145060u>("Speed");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x74u),
                          local_buf.ptr());
    return;
}

void loadParams_WaterSurface_0296baf4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x0296d2ccu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101703a4u;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x44u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101703bcu>("RiseLength");
    botw::abi::call<void>(0x030ea03cu, self, (reinterpret_cast<u8*>(self) + 0x48u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101703b0u>("RiseSpeed");
    botw::abi::call<void>(0x030ea03cu, self, (reinterpret_cast<u8*>(self) + 0x4cu),
                          local_buf.ptr());
    return;
}

bool isFailedForkActionAndJoin_0262882c(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100fa4f8u>("\350\241\214\345\213\225");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        return ((((static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) ^ 0x1u) == 0u) ? 1u : 0u) != 0u);
    } else {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        return flag_3;
    }
}

void enter_GiantArmorAsWeakPoint_02651c78(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02652514u, self);
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486b3cu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486b3cu>() = 1u;
        botw::global_at<be<u32>, 0x10486b40u>() = 0x10100660u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u, 0x10486b40u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<gptr<void>>(ptr_val_4, 0x830u) = (reinterpret_cast<u8*>(self) + 0x20u);
            }
        }
    }
    return;
}

void enter_GiantStoneShootAngrySelect_0265894c(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u) {
        botw::abi::call<void>(0x02658934u, self);
        return;
    } else {
        const u32 res_1 = botw::abi::call<u32>(
            0x0378c788u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)));
        if (res_1 == 0u) {
            botw::abi::call<void>(0x02658934u, self);
            return;
        } else {
            if (static_cast<u32>(fieldAt<u8>(self, 0x2cu)) != 0u) {
                botw::abi::call<void>(0x02658854u, self);
                return;
            } else {
                const u32 res_2 = botw::abi::call<u32>(
                    0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                if (static_cast<s32>(static_cast<u32>(
                        (static_cast<u64>(res_2) * static_cast<u64>(0x64u)) >> 32)) <
                    static_cast<s32>(static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)))) {
                    botw::abi::call<void>(0x02658934u, self);
                    return;
                } else {
                    botw::abi::call<void>(0x02658854u, self);
                    return;
                }
            }
        }
    }
}

void leave_SiteBossBlowOff_028ac1f8(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0359c098u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1au, 0x0u);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x10154ef8u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x024879ccu, ptr_val_2);
            }
        }
    }
    return;
}

bool isFinishedForkActionAndJoin_02628798(const ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100fa4f0u>("\350\241\214\345\213\225");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        return (((static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)) == 0u) ? 1u : 0u) != 0u);
    } else {
        auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
        return flag_3;
    }
}

void leave_GanonBeamOnFloor_02635f1c(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02724a1cu, self);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x100fc1fcu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10488f38u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                const u32 tmp_4 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0xea4u)) & 0xfffffdffu);
                fieldAt<be<u32>>(ptr_val_2, 0xea4u) = tmp_4;
            }
        }
    }
    return;
}

void leave_HiddenOctarockNormal_026ada74(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x026ada28u, self);
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2acu)), 0x0u)) != 0u)) {
        botw::abi::call<void>(0x026acf60u, self);
    }
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1010e760u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        virtualCall<void>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
    }
    botw::abi::call<void>(0x025c6c00u, self);
    return;
}

void enter_ASWeaponRoot_025041c8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0327b808u, self);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d1b90u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104864a4u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<u8>(ptr_val_2, 0xad9u) = static_cast<u8>(0u);
            }
        }
    }
    return;
}

void leave_ASWeaponRoot_025043d4(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0327d844u);
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d1b90u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104864a4u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<u8>(ptr_val_2, 0xad9u) = static_cast<u8>(1u);
            }
        }
    }
    return;
}

bool init_DungeonResetPosTag_02585c48(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x0339a0e0u, tmp_1);
    if (!(res_2 != 0u)) {
        const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
        f32 fval_9 = 0.0f;
        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) == 0u)) {
            botw::abi::call<void>(0x031380f0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                  static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)));
            fval_9 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) *
                static_cast<f64>(57.2957764f));
        }
        botw::abi::call<void>(0x02c1ef34u,
                              static_cast<u32>(botw::global_at<be<u32>, 0x10463dc0u>()),
                              local_buf.ptr(), static_cast<f32>(fval_9));
    }
    return true;
}

void onPreDeleteLastBossRoot_0272082c(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488f34u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488f34u>() = 1u;
        botw::global_at<be<u32>, 0x10488f38u>() = 0x1011d4d0u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10488f38u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x02475d30u, ptr_val_2);
                botw::abi::call<void>(0x02477344u, ptr_val_2);
            }
        }
    }
    return;
}

bool init_NPCAttack_0278c8d8(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x1012d2a8u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104868f8u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    fieldAt<gptr<void>>(self, 0x54u) = ptr_val_5;
    return true;
}

bool init_NPCConfrontEnemy_0279a68c(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x1012e654u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104868f8u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    fieldAt<gptr<void>>(self, 0x48u) = ptr_val_5;
    return true;
}

bool init_NPCRoot_027b83f0(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x10130d7cu;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104868f8u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    fieldAt<gptr<void>>(self, 0x38u) = ptr_val_5;
    return true;
}

void enter_PointWindTagRoot_027e9a48(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486e40u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486e40u>() = 1u;
        botw::global_at<be<u32>, 0x1048766cu>() = 0x10137374u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x1048766cu);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                virtualCall<void>(ptr_val_3, 0xe8u, 106u);
            }
        }
    }
    return;
}

void calc_SeqPursuit_02894ba8(ksys::act::ai::Ai* self) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02c19940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x02c19904u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u);
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u)) == 0u) {
            u32 val_5 = 0u;
            if (!(ptr_res_2 == nullptr)) {
                u32 val_4 = 0u;
                if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x18u)) & 0x1u) != 0u)) {
                    u32 val_3 = 0u;
                    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x18u)) >> 1u) & 0x1u) !=
                          0u)) {
                        val_3 = 1u;
                    }
                    val_4 = val_3;
                }
                val_5 = val_4;
            }
            fieldAt<u8>(self, 0x40u) = static_cast<u8>(val_5);
        } else {
            fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
        }
    }
    botw::abi::call<void>(0x02898520u, self);
    return;
}

void enter_TargetElevationGapSelect_02920928(ksys::act::ai::Ai* self,
                                             ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const f32 ftmp_1 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u));
    botw::abi::call<void>(0x029208e0u, self, local_buf.ptr());
    const char* child_name_3 = rodataStr<0x10165db8u>("\344\275\216\343\201\204");
    if (!(!(static_cast<f64>(static_cast<f32>(
                static_cast<f64>(ftmp_1) + static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) <
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))) {
        child_name_3 = rodataStr<0x10165db0u>("\351\253\230\343\201\204");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_3,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    return;
}

bool init_WolfLinkReaction_0299a934(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488100u>() = 1u;
        botw::global_at<be<u32>, 0x10488104u>() = 0x101764a0u;
        ptr_val_2 = tmp_1;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_val_2 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10488104u);
        void* ptr_val_4 = ptr_val_2;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    fieldAt<gptr<void>>(self, 0x24u) = ptr_val_5;
    return true;
}

void enter_FirstSelect_0260ab60(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const char* child_name_12 = nullptr;
    if (((static_cast<u32>(fieldAt<be<u16>>(
              rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
              0xd0u)) >>
          7u) &
         0x1u) == 0u) {
        const char* child_name_1 =
            rodataStr<0x100f62d8u>("\344\272\214\345\233\236\347\233\256\344\273\245\351\231\215");
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x24u)) == 0u)) {
            child_name_1 = rodataStr<0x100f62d0u>("\345\210\235\345\233\236");
        }
        child_name_12 = child_name_1;
    } else {
        const char* child_name_8 = nullptr;
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 0u) {
            fieldAt<u8>(self, 0x24u) = static_cast<u8>(1u);
            child_name_8 = rodataStr<0x100f62d0u>("\345\210\235\345\233\236");
        } else {
            const char* child_name_7 = rodataStr<0x100f62d8u>(
                "\344\272\214\345\233\236\347\233\256\344\273\245\351\231\215");
            if (!(static_cast<u32>(fieldAt<u8>(self, 0x24u)) == 0u)) {
                child_name_7 = rodataStr<0x100f62d0u>("\345\210\235\345\233\236");
            }
            child_name_8 = child_name_7;
        }
        child_name_12 = child_name_8;
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_12,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    fieldAt<u8>(self, 0x24u) = static_cast<u8>(0u);
    return;
}

void leave_ForestGiantChanceWait_0261ec88(ksys::act::ai::Ai* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100f8a44u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x104867b8u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                fieldAt<be<f32>>(ptr_val_2, 0x9fcu) = static_cast<f32>(-1.0f);
            }
        }
    }
    return;
}

void leave_NPCRoam_027b7500(ksys::act::ai::Ai* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104868f4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104868f4u>() = 1u;
        botw::global_at<be<u32>, 0x104868f8u>() = 0x10130980u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104868f8u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xb34u)) & 0xfffffdffu);
                fieldAt<be<u32>>(ptr_val_3, 0xb34u) = tmp_5;
            }
        }
    }
    return;
}

void leave_PreyStun_027fe378(ksys::act::ai::Ai* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10139d40u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) & 0xfffffff7u);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    return;
}

void leave_StunWithDamageReaction_029053c0(ksys::act::ai::Ai* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10160608u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u, 0x104867b8u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xa0cu)) & 0xfffffff7u);
                fieldAt<be<u32>>(ptr_val_3, 0xa0cu) = tmp_5;
            }
        }
    }
    return;
}

void leave_LastBossShootNormalArrowRoot_02724a1c(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0xfcu));
    botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x88u));
    botw::abi::call<void>(0x0294c588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02950aa0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                          static_cast<f32>(0.0f));
    botw::abi::call<void>(0x02950ad8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                          static_cast<f32>(0.0f));
    return;
}

u32 handleAck_NPCMove_027b01f4(void* self, void* param_b) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02b38decu, (reinterpret_cast<u8*>(self) + 0x1a4u), param_b);
    if (res_1 == 0u) {
        return 0u;
    } else {
        const u32 res_2 = virtualCall<u32>(param_b, 0x0u, 2u);
        if (res_2 == 0u) {
            return 0u;
        } else {
            fieldAt<u8>(self, 0x39u) = static_cast<u8>(1u);
            return 1u;
        }
    }
}

bool isFinishedPreyReaction_027f9fe0(const ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 1u;
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 1u;
        if (!(flag_3)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    return (((~((val_5 & 0xffu) + 0xffffffffu)) + (val_5 & 0xffu) +
             ((static_cast<u64>((val_5 & 0xffu)) + 0xffffffffull) >> 32)) != 0u);
}

void leave_SandwormBlownOff_0287f0e4(ksys::act::ai::Ai* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488d50u>() = 1u;
        botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014ca54u;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x1048a3b0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x02480f64u, ptr_val_2, 0x0u);
            }
        }
    }
    return;
}

void leave_SiteBossShootNormalArrowRoot_028cbf98(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0xecu));
    botw::abi::call<void>(0x037988acu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x160u));
    botw::abi::call<void>(0x0294c588u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x02950aa0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                          static_cast<f32>(0.0f));
    botw::abi::call<void>(0x02950ad8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0u,
                          static_cast<f32>(0.0f));
    return;
}

bool isFinishedWolfLinkReaction_0299acf0(const ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 1u;
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 1u;
        if (!(flag_3)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    return (((~((val_5 & 0xffu) + 0xffffffffu)) + (val_5 & 0xffu) +
             ((static_cast<u64>((val_5 & 0xffu)) + 0xffffffffull) >> 32)) != 0u);
}

bool isFinishedPlayerItem_02d06314(const ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 1u;
    if (!(flag_2)) {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_4 = 1u;
        if (!(flag_3)) {
            val_4 = 0u;
        }
        val_5 = val_4;
    }
    return (((~((val_5 & 0xffu) + 0xffffffffu)) + (val_5 & 0xffu) +
             ((static_cast<u64>((val_5 & 0xffu)) + 0xffffffffull) >> 32)) != 0u);
}

void enter_AncientNecklaceBall_024cc95c(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0xa4u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        botw::abi::call<void>(0x02e1cb18u, 1u, (reinterpret_cast<u8*>(self) + 0xa4u), 0x0u);
    }
    fieldAt<be<f32>>(self, 0xb0u) = static_cast<f32>(1.0f);
    fieldAt<be<f32>>(self, 0xb4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0xacu) = static_cast<f32>(1.0f);
    botw::abi::call<void>(0x027e8f10u, self, params);
    return;
}

void onPreDeleteSiteBossRoot_028c6804(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015800cu;
        ptr_val_2 = tmp_1;
    }
    if (!(ptr_val_2 == nullptr)) {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u, 0x10487aa0u);
        if (!(res_3 == 0u)) {
            if (!(ptr_val_2 == nullptr)) {
                botw::abi::call<void>(0x02488fd0u, ptr_val_2);
            }
        }
    }
    return;
}

void enter_LinkTagCheck_0273095c(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    const u32 res_1 = botw::abi::call<u32>(0x02730764u, self);
    if (res_1 == 0u) {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u) {
            botw::abi::call<void>(0x0273091cu, self);
            const u32 tmp_2 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
            fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_2);
        } else {
            botw::abi::call<void>(0x027308dcu, self);
            const u32 tmp_3 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
            fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_3);
        }
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x02730798u, self);
        if (res_4 != 0u) {
            botw::abi::call<void>(0x027308dcu, self);
            const u32 tmp_5 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
            fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_5);
        } else {
            botw::abi::call<void>(0x0273091cu, self);
            const u32 tmp_6 = (static_cast<u32>(fieldAt<u8>(self, 0xbu)) | 0x4u);
            fieldAt<u8>(self, 0xbu) = static_cast<u8>(tmp_6);
        }
    }
    return;
}

void enter_TurnForLookingAround_0294482c(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(self, 0x24u) = 0u;
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    const f32 ftmp_6 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u))));
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_4);
    const f32 ftmp_8 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u)))) +
         static_cast<f64>(static_cast<f32>(
             ((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) + static_cast<f64>(ftmp_6))))));
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_10);
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u)))) +
                 static_cast<f64>(
                     static_cast<f32>(((static_cast<f64>(ftmp_2) * static_cast<f64>(ftmp_2)) +
                                       static_cast<f64>(ftmp_6))))))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_12 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x28u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))))) *
                        static_cast<f64>(ftmp_8)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))) *
                                     static_cast<f64>(0.5f))))));
        const f32 ftmp_13 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x2cu))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))))) *
                        static_cast<f64>(ftmp_8)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))) *
                                     static_cast<f64>(0.5f))))));
        const f32 ftmp_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))))) *
                        static_cast<f64>(ftmp_8)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_8)))) *
                                     static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_14);
        fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_12);
        fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_13);
    }
    botw::abi::call<void>(0x029447e0u, self);
    return;
}

void enter_AssassinBattleRange_024e92dc(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02596638u, self, params);
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x50u));
    const f32 ftmp_4 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x60u) = static_cast<f32>(ftmp_4);
    const u32 tmp_6 = (static_cast<u32>(fieldAt<be<u32>>(tmp_3, 0x0u)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_6;
    const f32 ftmp_8 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(ftmp_8);
    return;
}

void loadParams_EnemyHorseRide_025b6ef8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x032ddc04u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ec11cu;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x94u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100ec12cu;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x98u),
                          local_buf.ptr());
    return;
}

void loadParams_GuardianRoot_026a27e4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x02674a8cu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010caf0u;
    botw::abi::call<void>(0x030ea0ccu, self, (reinterpret_cast<u8*>(self) + 0x20u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1010cae0u;
    botw::abi::call<void>(0x030ea1f4u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_MoveAndFreeFallGondola_02773040(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x025117bcu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012a080u;
    botw::abi::call<void>(0x030ea03cu, self, (reinterpret_cast<u8*>(self) + 0x6cu),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012a090u;
    botw::abi::call<void>(0x030ea03cu, self, (reinterpret_cast<u8*>(self) + 0x70u),
                          local_buf.ptr());
    return;
}

void loadParams_PriestBossSynchroMode_0284172c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x027fea3cu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101437a4u;
    botw::abi::call<void>(0x030ea164u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101437b8u;
    botw::abi::call<void>(0x030ea23cu, self, (reinterpret_cast<u8*>(self) + 0x28u),
                          local_buf.ptr());
    return;
}

void loadParams_SwitchLinkTagCheck_02914808(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x02912b28u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101634d4u;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101634bcu;
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_TargetPosAnchorOffsetSelf_02929fe4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x02919b40u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101680c4u;
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101680ccu;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                          local_buf.ptr());
    return;
}

void loadParams_TargetPosAnchorOffsetTarget_0292a6bc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x02919b40u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1016824cu;
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10168254u;
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x28u),
                          local_buf.ptr());
    return;
}

void loadParams_CapturedActDeadSelector_02532ce4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d7bb4u;
    botw::abi::call<void>(0x030ea0ccu, self, (reinterpret_cast<u8*>(self) + 0x20u),
                          local_buf.ptr());
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d7bacu;
    botw::abi::call<void>(0x0315be34u, static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x390u)),
                          (reinterpret_cast<u8*>(self) + 0x24u), local_buf.ptr());
    return;
}

u32 handleAck_GolemSleepNormal_02665010(void* self, u32 param_b) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02b38decu, (reinterpret_cast<u8*>(self) + 0x64u), param_b);
    if (res_1 != 0u) {
        return 1u;
    } else {
        const u32 res_2 =
            botw::abi::call<u32>(0x02b38decu, (reinterpret_cast<u8*>(self) + 0x54u), param_b);
        if (res_2 == 0u) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

bool init_PriestBossGiantStageRotRoot_028233cc(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x027fea28u, self, heap);
    if (res_1 != 0u) {
        if (!((reinterpret_cast<u8*>(self) + 0x58u) == (reinterpret_cast<u8*>(self) + 0x338u))) {
            void* loop_ptr_2 = (reinterpret_cast<u8*>(self) + 0x58u);
            while (true) {
                fieldAt<be<u32>>(loop_ptr_2, 0x0u) =
                    (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
                if ((reinterpret_cast<u8*>(loop_ptr_2) + 0x5cu) !=
                    (reinterpret_cast<u8*>(self) + 0x338u)) {
                    loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x5cu);
                    continue;
                } else {
                    loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x5cu);
                    break;
                }
            }
        }
        return true;
    } else {
        return false;
    }
}

bool isFinishedReflectableThrown_02855cb0(const ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 0u;
    if (!(!flag_2)) {
        const u32 res_3 = botw::abi::call<u32>(0x02857a78u, self, 0u);
        u32 val_4 = 0u;
        if (!(res_3 != 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return ((val_5 & 0xffu) != 0u);
}

bool isFinishedReflectableIgnitedThrown_02857560(const ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 0u;
    if (!(!flag_2)) {
        const u32 res_3 = botw::abi::call<u32>(0x02857a78u, self, 0u);
        u32 val_4 = 0u;
        if (!(res_3 != 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return ((val_5 & 0xffu) != 0u);
}

bool isFinishedReflectableThrown_028582b8(const ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    u32 val_5 = 0u;
    if (!(!flag_2)) {
        const u32 res_3 = botw::abi::call<u32>(0x02857a78u, self, 0u);
        u32 val_4 = 0u;
        if (!(res_3 != 0u)) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    return ((val_5 & 0xffu) != 0u);
}

void enter_MasterSwordRoot_0275fe38(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0275f9c8u, self);
    if (static_cast<u32>(fieldAt<u8>(self, 0xa8u)) == 0u) {
        botw::abi::call<void>(0x0327b808u, self);
        return;
    } else {
        botw::abi::call<void>(0x0327ac28u, self);
        fieldAt<u8>(self, 0xa8u) = static_cast<u8>(0u);
        return;
    }
}

void enter_ReferenceNPCViewWithDynAS_028542dc(ksys::act::ai::Ai* self,
                                              ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x02853b50u, self, local_buf.ptr());
    if (res_1 == 0u) {
        botw::abi::call<void>(0x0285421cu, self);
        return;
    } else {
        const u32 res_2 = botw::abi::call<u32>(0x02853df8u, self, local_buf.ptr());
        if (res_2 != 0u) {
            botw::abi::call<void>(0x0285421cu, self);
            return;
        } else {
            botw::abi::call<void>(0x02854124u, self, local_buf.ptr());
            return;
        }
    }
}

void dtor_EnemyHide_025b3a18(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x100ebbe8u>("");
        botw::abi::call<void>(0x02a1c9f0u,
                              static_cast<u32>(botw::global_at<be<u32>, 0x1046376cu>()), tmp_1);
        botw::abi::call<void>(0x037b7d90u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void calc_PriestBossActorCloneRoot_027ff048(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x0280b3c4u, self);
    const u32 res_1 = botw::abi::call<u32>(0x027fe888u, self);
    if (!(res_1 == 0u)) {
        auto* ptr_res_2 = botw::abi::call<void*>(0x027fe888u, self);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 1u;
        if (!(((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) & 0x2u) + 0xffffffffu)) +
               (static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) & 0x2u) +
               ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x64u)) & 0x2u)) +
                 0xffffffffull) >>
                32)) == 0u)) {
            botw::abi::call<void>(0x02b518f8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        }
    }
    return;
}

void enter_PriestBossStageRotationSelector_028408ec(ksys::act::ai::Ai* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x027fea30u);
    auto* ptr_res_1 = botw::abi::call<void*>(0x027fe888u, self);
    if (!(ptr_res_1 == nullptr)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 6u;
        const u32 tmp_2 =
            ((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u) + 0xffffffffu)) +
             (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u) +
             ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u)) +
               0xffffffffull) >>
              32));
        fieldAt<u8>(self, 0x25u) = static_cast<u8>(tmp_2);
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(tmp_2);
        botw::abi::call<void>(0x028408c8u, self, (tmp_2 & 0xffu));
    }
    return;
}

void calc_PriestBossStageRotationSelector_02840958(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x027fe888u, self);
    if (!(ptr_res_1 == nullptr)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<u8>(self, 0x24u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 6u;
        fieldAt<u8>(self, 0x25u) = static_cast<u8>(tmp_2);
        const u32 tmp_6 =
            ((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u) + 0xffffffffu)) +
             (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u) +
             ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u)) +
               0xffffffffull) >>
              32));
        fieldAt<u8>(self, 0x24u) = static_cast<u8>(tmp_6);
        if (!(((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u) + 0xffffffffu)) +
               (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u) +
               ((static_cast<u64>((static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x64u)) & 0x40u)) +
                 0xffffffffull) >>
                32)) == tmp_2)) {
            botw::abi::call<void>(0x028408c8u, self, tmp_6);
        }
    }
    return;
}

void enter_InForceEnemyLostAreaSelect_026d17cc(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    const u32 res_1 = botw::abi::call<u32>(0x026d172cu, self);
    const char* child_name_2 =
        rodataStr<0x10113540u>("\343\202\250\343\203\252\343\202\242\345\244\226");
    if (!(res_1 == 0u)) {
        child_name_2 = rodataStr<0x10113530u>("\343\202\250\343\203\252\343\202\242\345\206\205");
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self), child_name_2,
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    return;
}

u32 updateForPreDeleteLumberjackFallenTree_02733ce0(void* self) {
    u32 val_3 = 1u;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x80u)) == nullptr)) {
        const u32 res_1 = virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x80u)), 0x10u, 4u);
        const u32 res_2 = botw::abi::call<u32>(0x02733c98u, self);
        val_3 = ((res_1 & 0x1u) & res_2);
    }
    return val_3;
}

void enter_StopTimerObserver_02903870(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)) ==
          nullptr)) {
        void* ptr_val_1 = nullptr;
        if (!(static_cast<u32>(fieldAt<be<u32>>(
                  rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                  0x3cu)) == 0u)) {
            ptr_val_1 = rawPtr(fieldAt<gptr<void>>(
                rawPtr(fieldAt<gptr<void>>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x3a0u)),
                    0x44u)),
                0x0u));
        }
        if (!(ptr_val_1 == nullptr)) {
            if (!((reinterpret_cast<u8*>(ptr_val_1) + 0x14u) ==
                  (reinterpret_cast<u8*>(ptr_val_1) + 0x1cu))) {
                void* loop_ptr_2 = (reinterpret_cast<u8*>(ptr_val_1) + 0x14u);
                while (true) {
                    fieldAt<be<u32>>(loop_ptr_2, 0x0u) = 0xffffffffu;
                    if ((reinterpret_cast<u8*>(loop_ptr_2) + 0x4u) !=
                        (reinterpret_cast<u8*>(ptr_val_1) + 0x1cu)) {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x4u);
                        continue;
                    } else {
                        loop_ptr_2 = (reinterpret_cast<u8*>(loop_ptr_2) + 0x4u);
                        break;
                    }
                }
            }
        }
    }
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10160058u>(
            "\343\203\223\343\202\277\343\203\255\343\203\203\343\202\257\343\202\252\343\203\226"
            "\343\202\270\343\202\247\343\202\257\343\203\210\343\201\252\343\201\227"),
        nullptr);
    return;
}

void calc_CircleMoveInWater_025490c4(ksys::act::ai::Ai* self) {
    if (((~(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
            0xffffffffu)) +
         static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u)) +
         ((static_cast<u64>(
               static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x437u))) +
           0xffffffffull) >>
          32)) != 0u) {
        if (!(!(static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x474u))) -
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x214u))))) <
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0x0u)))))) {
            const u32 tmp_4 = (static_cast<u32>(fieldAt<u8>(self, 0x7cu)) ^ 0x1u);
            fieldAt<u8>(self, 0x7cu) = static_cast<u8>(tmp_4);
        }
    } else {
        if (!(!(static_cast<f64>(0.0f) < static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0x0u)))))) {
            const u32 tmp_13 = (static_cast<u32>(fieldAt<u8>(self, 0x7cu)) ^ 0x1u);
            fieldAt<u8>(self, 0x7cu) = static_cast<u8>(tmp_13);
        }
    }
    botw::abi::call<void>(0x0254807cu, self);
    return;
}

void enter_EnemyNoticeSoundSensitiveTimer_025d0628(ksys::act::ai::Ai* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x025d0034u, self);
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(ftmp_3);
    return;
}

void enter_LynelBackStepFromTarget_0273c178(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x0273be6cu, self, local_buf.ptr());
    if (res_1 == 0u) {
        botw::abi::call<void>(0x0273c0d0u, self);
        return;
    } else {
        botw::abi::call<void>(0x0273c01cu, self, local_buf.ptr());
        return;
    }
}

void enter_RodEnemyFindPlayer_02875f28(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x026f7c30u, self, params);
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x120u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f32 ftmp_3 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x130u) = static_cast<f32>(ftmp_3);
    return;
}

bool init_PriestBossIronBall_02825cc0(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!((reinterpret_cast<u8*>(self) + 0x54u) == (reinterpret_cast<u8*>(self) + 0x334u))) {
        void* loop_ptr_1 = (reinterpret_cast<u8*>(self) + 0x54u);
        while (true) {
            fieldAt<be<u32>>(loop_ptr_1, 0x0u) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
            if ((reinterpret_cast<u8*>(loop_ptr_1) + 0x5cu) !=
                (reinterpret_cast<u8*>(self) + 0x334u)) {
                loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x5cu);
                continue;
            } else {
                loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x5cu);
                break;
            }
        }
    }
    if (!((reinterpret_cast<u8*>(self) + 0x334u) == (reinterpret_cast<u8*>(self) + 0x4d4u))) {
        void* loop_ptr_3 = (reinterpret_cast<u8*>(self) + 0x334u);
        while (true) {
            fieldAt<be<u32>>(loop_ptr_3, 0x0u) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)) + 0x3d4u);
            if ((reinterpret_cast<u8*>(loop_ptr_3) + 0x34u) !=
                (reinterpret_cast<u8*>(self) + 0x4d4u)) {
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x34u);
                continue;
            } else {
                loop_ptr_3 = (reinterpret_cast<u8*>(loop_ptr_3) + 0x34u);
                break;
            }
        }
    }
    return true;
}

void loadParams_EnemyNoticeSoundSensitiveTimer_025d06f0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x025d02a0u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100eec54u>("Timer");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x44u),
                          local_buf.ptr());
    return;
}

void loadParams_GolemSleepNormal_02664fbc(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x028e85b4u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10103d18u>("GolemChemicalController");
    botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x3cu),
                          local_buf.ptr());
    return;
}

void leave_KeeseNormal_026e1bf0(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x308u)) == 0u)) {
        botw::abi::call<void>(0x034cc350u, static_cast<u32>(fieldAt<be<u32>>(self, 0x308u)));
        fieldAt<be<u32>>(self, 0x308u) = 0u;
    }
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x30cu));
    botw::abi::call<void>(0x025c6c00u, self);
    return;
}

void loadParams_MagneGrabbedPartsRangeSelector_02758224(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02787fa4u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10125198u>("PartsName");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x2cu),
                          local_buf.ptr());
    return;
}

void loadParams_MiniGolemSleep_027697b4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x028e85b4u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10128d04u>("GolemChemicalController");
    botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x3cu),
                          local_buf.ptr());
    return;
}

void loadParams_NoticePartsRangeSelector_02788b34(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02787fa4u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1012cc18u>("PartsName");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x2cu),
                          local_buf.ptr());
    return;
}

void loadParams_OctarockHideEscape_027d89c4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x027d9da0u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10133f7cu>("EscapeDist");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x3cu),
                          local_buf.ptr());
    return;
}

void loadParams_PriestBossActorNormalRoot_0280b620(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0280c430u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1013b400u>("EquipWeaponBufIndex");
    botw::abi::call<void>(0x030ea164u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_PriestBossCircleFormationRush_02810b9c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0281bfc0u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013c6acu>("HomingAttackTime");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x50u),
                          local_buf.ptr());
    return;
}

void loadParams_PriestBossCircleFormationShoot_02811ba0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x0281bfc0u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013c934u>("HomingAttackTime");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x50u),
                          local_buf.ptr());
    return;
}

void loadParams_PriestBossCloneBulletRoot_028145a8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x027fea3cu, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1013ce18u>("PriestBossMetaAIUnit");
    botw::abi::call<void>(0x030ea284u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_RegistedActorNumTwoSelect_0285888c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02858520u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101475a8u>("Num");
    botw::abi::call<void>(0x030e9b44u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_SwitchRightAndWrong_02914ee0(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02912b28u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101636ccu>("WaitTime");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                          local_buf.ptr());
    return;
}

void loadParams_SwitchWindHit_029176e4(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02912b28u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101641dcu>("WaitTime");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x20u),
                          local_buf.ptr());
    return;
}

void loadParams_TargetAbsolutePos_02917e50(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02919b40u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10164508u>("TargetPos");
    botw::abi::call<void>(0x030e9c7cu, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_TargetPartsPos_02928a50(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02919b40u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10167c28u>("PartsName");
    botw::abi::call<void>(0x030e9aa8u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_TargetPredictRotSpdTargetPos_029300c8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02919b40u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101690f4u>("AddSpeed");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void loadParams_TargetTargetPos_02932394(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02919b40u, self);
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101697e8u>("AddSpeed");
    botw::abi::call<void>(0x030e9be0u, self, (reinterpret_cast<u8*>(self) + 0x24u),
                          local_buf.ptr());
    return;
}

void enter_MetalObjectBuried_02762918(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(0.0f);
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x4fcu)) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
        fieldAt<u8>(self, 0x3eu) = static_cast<u8>(0u);
        ptr_val_3 = tmp_2;
    }
    if (static_cast<u32>(fieldAt<u8>(ptr_val_3, 0x0u)) == 0u) {
        botw::abi::call<void>(0x02762898u, self);
        return;
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x3eu)) != 0u) {
            botw::abi::call<void>(0x02762898u, self);
            return;
        } else {
            botw::abi::call<void>(0x027627acu, self);
            return;
        }
    }
}

bool init_NPCAlert_027893a0(ksys::act::ai::Ai* self, sead::Heap* heap) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(
        rawPtr(fieldAt<gptr<void>>(
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x39cu)), 0x9cu)),
        0x400u));
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_3);
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(
        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x39cu)), 0x78u)), 0x244u));
    if (!(static_cast<u32>(fieldAt<be<u32>>(
              rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x39cu)), 0x78u)),
              0x240u)) <= 0x26u)) {
        ptr_val_5 =
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                 rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(tmp_1, 0x39cu)), 0x78u)),
                 0x244u))) +
             0x98u);
    }
    const u32 tmp_6 =
        static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(ptr_val_5, 0x0u)), 0x9cu));
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(tmp_6);
    return true;
}

void leave_BeeSwarmNormal_0250e884(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0u)) {
        botw::abi::call<void>(0x0317f638u, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    botw::abi::call<void>(0x025c6c00u, self);
    return;
}

void enter_ArmorSearchKorokRoot_024e33d0(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x29u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(0.0f);
    fieldAt<u8>(self, 0x28u) = static_cast<u8>(0u);
    const f32 ftmp_1 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dd0u>());
    fieldAt<be<f32>>(self, 0x30u) = static_cast<f32>(ftmp_1);
    const f32 ftmp_3 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dd4u>());
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dd8u>());
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_5);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100cc4fcu>("\346\234\252\347\231\272\350\246\213"), nullptr);
    return;
}

void leave_HorseLoopTargetAndWaitAI_032d891c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_2 = (static_cast<u32>(fieldAt<u8>(self, 0xfcu)) & 0x1u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0u;
    if (!(((~(tmp_2 + 0xffffffffu)) + tmp_2 + ((static_cast<u64>(tmp_2) + 0xffffffffull) >> 32)) ==
          0u)) {
        if (!(rawPtr(botw::global_at<gptr<void>, 0x1046d788u>()) == nullptr)) {
            auto* tmp_5 = rawPtr(botw::global_at<gptr<void>, 0x1046d788u>());
            fieldAt<be<u32>>(tmp_5, 0x10u) = 0u;
        }
    }
    return;
}

void loadParams_EnemyFortressWatchKeepingWait_025b35b0(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02603e74u, self);
    botw::abi::call<void>(0x025b1db8u, (reinterpret_cast<u8*>(self) + 0x50u));
    return;
}

u32 getRuntimeTypeInfoAnimalFollowTarget_024d4c8c(void* self) {
    if (static_cast<u32>(botw::global_at<be<u32>, 0x1048b2bcu>()) != 0u) {
        return 0x1048b2c0u;
    }
    botw::global_at<be<u32>, 0x1048b2bcu>() = 1u;
    botw::global_at<be<u32>, 0x1048b2c0u>() = 0x100c9fe0u;
    return 0x1048b2c0u;
}

u32 getRuntimeTypeInfoHorseFollow_026b64a4(void* self) {
    if (static_cast<u32>(botw::global_at<be<u32>, 0x1048b2b4u>()) != 0u) {
        return 0x1048b2b8u;
    }
    botw::global_at<be<u32>, 0x1048b2b4u>() = 1u;
    botw::global_at<be<u32>, 0x1048b2b8u>() = 0x1010f688u;
    return 0x1048b2b8u;
}

u32 getRuntimeTypeInfoHorseMoveToPlayer_026b77f4(void* self) {
    if (static_cast<u32>(botw::global_at<be<u32>, 0x1048c5c4u>()) != 0u) {
        return 0x1048c5c0u;
    }
    botw::global_at<be<u32>, 0x1048c5c4u>() = 1u;
    botw::global_at<be<u32>, 0x1048c5c0u>() = 0x1010fa84u;
    return 0x1048c5c0u;
}

void enter_PracticeGuardianMiniNormal_027ea158(ksys::act::ai::Ai* self,
                                               ksys::act::ai::InlineParamPack* params) {
    if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) < 2u) {
        botw::abi::call<void>(0x027ea148u, self, params);
        return;
    } else {
        if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ==
            2u) {
            botw::abi::call<void>(0x027ea138u, self, params);
            return;
        } else {
            if (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) <
                4u) {
                botw::abi::call<void>(0x027ea128u, self, params);
                return;
            } else {
                if (static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) != 4u) {
                    botw::abi::call<void>(0x027ea148u, self, params);
                    return;
                } else {
                    botw::abi::call<void>(0x027ea118u, self, params);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x028da464, &isFailedSiteBossSwordApproachRoot_028da464);
BOTW_EXPORT(0x028fbb18, &calc_StalHeadPartRoot_028fbb18);
BOTW_EXPORT(0x02904fc0, &enter_StunWithDamageReaction_02904fc0);
BOTW_EXPORT(0x025017ec, &init_AssassinRoot_025017ec);
BOTW_EXPORT(0x02507d78, &leave_AwnSeal_02507d78);
BOTW_EXPORT(0x0254f030, &calc_ClusterRenderCheckTag_0254f030);
BOTW_EXPORT(0x0259d2b0, &enter_EnemyChemicalSelect_0259d2b0);
BOTW_EXPORT(0x0259dfa8, &enter_EnemyConfuse_0259dfa8);
BOTW_EXPORT(0x0262ad20, &enter_FromPopPoolDamageSelect_0262ad20);
BOTW_EXPORT(0x0278bb70, &init_NPCArtistRoot_0278bb70);
BOTW_EXPORT(0x02630584, &enter_GanonApproachOnWallRoot_02630584);
BOTW_EXPORT(0x02659974, &enter_GolemChemicalVanishedSelect_02659974);
BOTW_EXPORT(0x026f49c4, &leave_LandHumEnemyFindBait_026f49c4);
BOTW_EXPORT(0x02871204, &handleMessage_RememberMesOneActorEnemyRoot_02871204);
BOTW_EXPORT(0x02878070, &enter_RodRoot_02878070);
BOTW_EXPORT(0x02540ed8, &enter_ChildSelector_02540ed8);
BOTW_EXPORT(0x026e5cb4, &leave_KokkoAngry_026e5cb4);
BOTW_EXPORT(0x028294b0, &loadParams_PriestBossIronBallRoot_028294b0);
BOTW_EXPORT(0x0290d744, &enter_SwarmReaction_0290d744);
BOTW_EXPORT(0x029876b0, &enter_WizzrobeRoam_029876b0);
BOTW_EXPORT(0x0261cf1c, &enter_ForbidDoubleNoticeSelect_0261cf1c);
BOTW_EXPORT(0x026b7ac8, &dtor_HorseNotRidden_026b7ac8);
BOTW_EXPORT(0x0271754c, &isFinishedLastBossBeamAttackRoot_0271754c);
BOTW_EXPORT(0x02758140, &init_MagneGrabbedPartsRangeSelector_02758140);
BOTW_EXPORT(0x027e367c, &init_OneMemoryMagicBattle_027e367c);
BOTW_EXPORT(0x028710cc, &init_RememberMesOneActorEnemyRoot_028710cc);
BOTW_EXPORT(0x02900000, &init_StoneBall_BRoot_02900000);
BOTW_EXPORT(0x02924248, &enter_TargetKnockBackBasePos_02924248);
BOTW_EXPORT(0x0292896c, &init_TargetPartsPos_0292896c);
BOTW_EXPORT(0x029acaa0, &leave_ZoraHeroWarp2Player_029acaa0);
BOTW_EXPORT(0x02574fbc, &enter_DragonIceWaitRunel_02574fbc);
BOTW_EXPORT(0x026e4824, &calc_KeeseSwarmRoam_026e4824);
BOTW_EXPORT(0x02825d18, &enter_PriestBossIronBall_02825d18);
BOTW_EXPORT(0x0250f838, &enter_BeeSwarmReaction_0250f838);
BOTW_EXPORT(0x025ad550, &leave_EnemyFortressChat_025ad550);
BOTW_EXPORT(0x02711ee8, &init_LandHumGourmandEnemyNormal_02711ee8);
BOTW_EXPORT(0x02758070, &dtor_MagneGrabbedPartsRangeSelector_02758070);
BOTW_EXPORT(0x027e35ac, &dtor_OneMemoryMagicBattle_027e35ac);
BOTW_EXPORT(0x0292889c, &dtor_TargetPartsPos_0292889c);
BOTW_EXPORT(0x02937db8, &calc_TornadoRoot_02937db8);
BOTW_EXPORT(0x024ea5e8, &enter_AssassinBossAttackSeq_024ea5e8);
BOTW_EXPORT(0x02534cb4, &applyParamsCapturedActorRoot_02534cb4);
BOTW_EXPORT(0x025620f8, &init_DgnObj_DLC_Faucet_025620f8);
BOTW_EXPORT(0x026541f8, &isChangeableGiantEscapeFromDamageWater_026541f8);
BOTW_EXPORT(0x0267814c, &calc_GuardianBeamAttack_0267814c);
BOTW_EXPORT(0x0271796c, &init_LastBossBeamAttackRoot_0271796c);
BOTW_EXPORT(0x0296f6a0, &calc_WeakStateSelecter_0296f6a0);
BOTW_EXPORT(0x025254a8, &leave_BowEquiped_025254a8);
BOTW_EXPORT(0x026465b0, &enter_GanonStateChangeRoot_026465b0);
BOTW_EXPORT(0x02663550, &enter_GolemRootBase_02663550);
BOTW_EXPORT(0x027d1898, &init_NPCWander_027d1898);
BOTW_EXPORT(0x02879780, &calc_RupeeRabbitNormal_02879780);
BOTW_EXPORT(0x025aec20, &loadParams_EnemyFortressWait_025aec20);
BOTW_EXPORT(0x027f5fa8, &isChangeablePreyNormal_027f5fa8);
BOTW_EXPORT(0x02898754, &isFinishedSeqTwoAction_02898754);
BOTW_EXPORT(0x02960ad8, &calc_ViewWaitEndWhenAimed_02960ad8);
BOTW_EXPORT(0x029ac854, &enter_ZoraHeroWarp2Player_029ac854);
BOTW_EXPORT(0x02d30b04, &enter_PlayerZoraRide_02d30b04);
BOTW_EXPORT(0x032d79d0, &leave_HorseGoToEatAI_032d79d0);
BOTW_EXPORT(0x0256c6e8, &handleMessage_DoorRoot_0256c6e8);
BOTW_EXPORT(0x027eee80, &calc_PreyDropItemRoot_027eee80);
BOTW_EXPORT(0x027f6300, &applyParamsPreyNormal_027f6300);
BOTW_EXPORT(0x02993708, &init_WolfLinkGoToTarget_02993708);
BOTW_EXPORT(0x02993ee4, &init_WolfLinkLeadToTarget_02993ee4);
BOTW_EXPORT(0x02681214, &leave_GuardianMiniBattle_02681214);
BOTW_EXPORT(0x02792c24, &leave_NPCAvoid_02792c24);
BOTW_EXPORT(0x028437fc, &loadParams_PriestBossWarpToSafePos_028437fc);
BOTW_EXPORT(0x02863ac8, &enter_RemainsWaterBattleRoot_02863ac8);
BOTW_EXPORT(0x0288d2b4, &enter_SelfXRotSelector_0288d2b4);
BOTW_EXPORT(0x02989658, &enter_WizzrobeWeatherMagic_02989658);
BOTW_EXPORT(0x025d7a38, &isFinishedEnemyRandomRepeatSideStep_025d7a38);
BOTW_EXPORT(0x02582b30, &calc_DungeonCannonBallAutoDelete_02582b30);
BOTW_EXPORT(0x02633b74, &leave_GanonBattleOnWallRoot_02633b74);
BOTW_EXPORT(0x02755364, &isFailedLynelThreeBreathAttack_02755364);
BOTW_EXPORT(0x0278ff44, &enter_NPCAttentionAI_0278ff44);
BOTW_EXPORT(0x028d1f90, &leave_SiteBossSpearAttackRoot_028d1f90);
BOTW_EXPORT(0x02917738, &handleMessage_SwitchWindHit_02917738);
BOTW_EXPORT(0x02739a5c, &leave_LynelArrowBattle_02739a5c);
BOTW_EXPORT(0x02768094, &enter_MiniGolemLifted_02768094);
BOTW_EXPORT(0x02768310, &leave_MiniGolemLifted_02768310);
BOTW_EXPORT(0x02878cb8, &enter_RopeRoot_02878cb8);
BOTW_EXPORT(0x028efc88, &enter_StalEnemyReaction_028efc88);
BOTW_EXPORT(0x029408a8, &enter_TrolleyOnRail_029408a8);
BOTW_EXPORT(0x0257754c, &enter_DragonReturn_0257754c);
BOTW_EXPORT(0x0257f210, &enter_DragonTurn_0257f210);
BOTW_EXPORT(0x0258ceec, &init_EarthReleaseAttack_0258ceec);
BOTW_EXPORT(0x02644ed4, &leave_GanonReaction_02644ed4);
BOTW_EXPORT(0x02763d40, &calc_MetalObjectFixed_02763d40);
BOTW_EXPORT(0x025630e8, &calc_DgnObj_DLC_SliderBlock_025630e8);
BOTW_EXPORT(0x02634d00, &enter_GanonBattleRoot_02634d00);
BOTW_EXPORT(0x02663abc, &leave_GolemRootBase_02663abc);
BOTW_EXPORT(0x026fca44, &loadParams_Arrow_026fca44);
BOTW_EXPORT(0x027459a0, &leave_LynelNavMoveNoStop_027459a0);
BOTW_EXPORT(0x02596e60, &leave_EnemyBattle_02596e60);
BOTW_EXPORT(0x0268e5f0, &enter_GuardianMiniOnNoNavMesh_0268e5f0);
BOTW_EXPORT(0x02895374, &enter_SeqRandomRepeat_02895374);
BOTW_EXPORT(0x0251ca8c, &enter_BokoblinRestraint_0251ca8c);
BOTW_EXPORT(0x02581798, &isFinishedDrawnSwordBowSelect_02581798);
BOTW_EXPORT(0x02581834, &isFailedDrawnSwordBowSelect_02581834);
BOTW_EXPORT(0x025be16c, &enter_EnemyMoveToGround_025be16c);
BOTW_EXPORT(0x02651d14, &leave_GiantArmorAsWeakPoint_02651d14);
BOTW_EXPORT(0x0271b584, &enter_LastBossNormalWarpRoot_0271b584);
BOTW_EXPORT(0x0278fc5c, &isChangeableNPCAttack_0278fc5c);
BOTW_EXPORT(0x0284bf68, &loadParams_RailMoveWithClose_0284bf68);
BOTW_EXPORT(0x0296baf4, &loadParams_WaterSurface_0296baf4);
BOTW_EXPORT(0x0262882c, &isFailedForkActionAndJoin_0262882c);
BOTW_EXPORT(0x02651c78, &enter_GiantArmorAsWeakPoint_02651c78);
BOTW_EXPORT(0x0265894c, &enter_GiantStoneShootAngrySelect_0265894c);
BOTW_EXPORT(0x028ac1f8, &leave_SiteBossBlowOff_028ac1f8);
BOTW_EXPORT(0x02628798, &isFinishedForkActionAndJoin_02628798);
BOTW_EXPORT(0x02635f1c, &leave_GanonBeamOnFloor_02635f1c);
BOTW_EXPORT(0x026ada74, &leave_HiddenOctarockNormal_026ada74);
BOTW_EXPORT(0x025041c8, &enter_ASWeaponRoot_025041c8);
BOTW_EXPORT(0x025043d4, &leave_ASWeaponRoot_025043d4);
BOTW_EXPORT(0x02585c48, &init_DungeonResetPosTag_02585c48);
BOTW_EXPORT(0x0272082c, &onPreDeleteLastBossRoot_0272082c);
BOTW_EXPORT(0x0278c8d8, &init_NPCAttack_0278c8d8);
BOTW_EXPORT(0x0279a68c, &init_NPCConfrontEnemy_0279a68c);
BOTW_EXPORT(0x027b83f0, &init_NPCRoot_027b83f0);
BOTW_EXPORT(0x027e9a48, &enter_PointWindTagRoot_027e9a48);
BOTW_EXPORT(0x02894ba8, &calc_SeqPursuit_02894ba8);
BOTW_EXPORT(0x02920928, &enter_TargetElevationGapSelect_02920928);
BOTW_EXPORT(0x0299a934, &init_WolfLinkReaction_0299a934);
BOTW_EXPORT(0x0260ab60, &enter_FirstSelect_0260ab60);
BOTW_EXPORT(0x0261ec88, &leave_ForestGiantChanceWait_0261ec88);
BOTW_EXPORT(0x027b7500, &leave_NPCRoam_027b7500);
BOTW_EXPORT(0x027fe378, &leave_PreyStun_027fe378);
BOTW_EXPORT(0x029053c0, &leave_StunWithDamageReaction_029053c0);
BOTW_EXPORT(0x02724a1c, &leave_LastBossShootNormalArrowRoot_02724a1c);
BOTW_EXPORT(0x027b01f4, &handleAck_NPCMove_027b01f4);
BOTW_EXPORT(0x027f9fe0, &isFinishedPreyReaction_027f9fe0);
BOTW_EXPORT(0x0287f0e4, &leave_SandwormBlownOff_0287f0e4);
BOTW_EXPORT(0x028cbf98, &leave_SiteBossShootNormalArrowRoot_028cbf98);
BOTW_EXPORT(0x0299acf0, &isFinishedWolfLinkReaction_0299acf0);
BOTW_EXPORT(0x02d06314, &isFinishedPlayerItem_02d06314);
BOTW_EXPORT(0x024cc95c, &enter_AncientNecklaceBall_024cc95c);
BOTW_EXPORT(0x028c6804, &onPreDeleteSiteBossRoot_028c6804);
BOTW_EXPORT(0x0273095c, &enter_LinkTagCheck_0273095c);
BOTW_EXPORT(0x0294482c, &enter_TurnForLookingAround_0294482c);
BOTW_EXPORT(0x024e92dc, &enter_AssassinBattleRange_024e92dc);
BOTW_EXPORT(0x025b6ef8, &loadParams_EnemyHorseRide_025b6ef8);
BOTW_EXPORT(0x026a27e4, &loadParams_GuardianRoot_026a27e4);
BOTW_EXPORT(0x02773040, &loadParams_MoveAndFreeFallGondola_02773040);
BOTW_EXPORT(0x0284172c, &loadParams_PriestBossSynchroMode_0284172c);
BOTW_EXPORT(0x02914808, &loadParams_SwitchLinkTagCheck_02914808);
BOTW_EXPORT(0x02929fe4, &loadParams_TargetPosAnchorOffsetSelf_02929fe4);
BOTW_EXPORT(0x0292a6bc, &loadParams_TargetPosAnchorOffsetTarget_0292a6bc);
BOTW_EXPORT(0x02532ce4, &loadParams_CapturedActDeadSelector_02532ce4);
BOTW_EXPORT(0x02665010, &handleAck_GolemSleepNormal_02665010);
BOTW_EXPORT(0x028233cc, &init_PriestBossGiantStageRotRoot_028233cc);
BOTW_EXPORT(0x02855cb0, &isFinishedReflectableThrown_02855cb0);
BOTW_EXPORT(0x02857560, &isFinishedReflectableIgnitedThrown_02857560);
BOTW_EXPORT(0x028582b8, &isFinishedReflectableThrown_028582b8);
BOTW_EXPORT(0x0275fe38, &enter_MasterSwordRoot_0275fe38);
BOTW_EXPORT(0x028542dc, &enter_ReferenceNPCViewWithDynAS_028542dc);
BOTW_EXPORT(0x025b3a18, &dtor_EnemyHide_025b3a18);
BOTW_EXPORT(0x027ff048, &calc_PriestBossActorCloneRoot_027ff048);
BOTW_EXPORT(0x028408ec, &enter_PriestBossStageRotationSelector_028408ec);
BOTW_EXPORT(0x02840958, &calc_PriestBossStageRotationSelector_02840958);
BOTW_EXPORT(0x026d17cc, &enter_InForceEnemyLostAreaSelect_026d17cc);
BOTW_EXPORT(0x02733ce0, &updateForPreDeleteLumberjackFallenTree_02733ce0);
BOTW_EXPORT(0x02903870, &enter_StopTimerObserver_02903870);
BOTW_EXPORT(0x025490c4, &calc_CircleMoveInWater_025490c4);
BOTW_EXPORT(0x025d0628, &enter_EnemyNoticeSoundSensitiveTimer_025d0628);
BOTW_EXPORT(0x0273c178, &enter_LynelBackStepFromTarget_0273c178);
BOTW_EXPORT(0x02875f28, &enter_RodEnemyFindPlayer_02875f28);
BOTW_EXPORT(0x02825cc0, &init_PriestBossIronBall_02825cc0);
BOTW_EXPORT(0x025d06f0, &loadParams_EnemyNoticeSoundSensitiveTimer_025d06f0);
BOTW_EXPORT(0x02664fbc, &loadParams_GolemSleepNormal_02664fbc);
BOTW_EXPORT(0x026e1bf0, &leave_KeeseNormal_026e1bf0);
BOTW_EXPORT(0x02758224, &loadParams_MagneGrabbedPartsRangeSelector_02758224);
BOTW_EXPORT(0x027697b4, &loadParams_MiniGolemSleep_027697b4);
BOTW_EXPORT(0x02788b34, &loadParams_NoticePartsRangeSelector_02788b34);
BOTW_EXPORT(0x027d89c4, &loadParams_OctarockHideEscape_027d89c4);
BOTW_EXPORT(0x0280b620, &loadParams_PriestBossActorNormalRoot_0280b620);
BOTW_EXPORT(0x02810b9c, &loadParams_PriestBossCircleFormationRush_02810b9c);
BOTW_EXPORT(0x02811ba0, &loadParams_PriestBossCircleFormationShoot_02811ba0);
BOTW_EXPORT(0x028145a8, &loadParams_PriestBossCloneBulletRoot_028145a8);
BOTW_EXPORT(0x0285888c, &loadParams_RegistedActorNumTwoSelect_0285888c);
BOTW_EXPORT(0x02914ee0, &loadParams_SwitchRightAndWrong_02914ee0);
BOTW_EXPORT(0x029176e4, &loadParams_SwitchWindHit_029176e4);
BOTW_EXPORT(0x02917e50, &loadParams_TargetAbsolutePos_02917e50);
BOTW_EXPORT(0x02928a50, &loadParams_TargetPartsPos_02928a50);
BOTW_EXPORT(0x029300c8, &loadParams_TargetPredictRotSpdTargetPos_029300c8);
BOTW_EXPORT(0x02932394, &loadParams_TargetTargetPos_02932394);
BOTW_EXPORT(0x02762918, &enter_MetalObjectBuried_02762918);
BOTW_EXPORT(0x027893a0, &init_NPCAlert_027893a0);
BOTW_EXPORT(0x0250e884, &leave_BeeSwarmNormal_0250e884);
BOTW_EXPORT(0x024e33d0, &enter_ArmorSearchKorokRoot_024e33d0);
BOTW_EXPORT(0x032d891c, &leave_HorseLoopTargetAndWaitAI_032d891c);
BOTW_EXPORT(0x025b35b0, &loadParams_EnemyFortressWatchKeepingWait_025b35b0);
BOTW_EXPORT(0x024d4c8c, &getRuntimeTypeInfoAnimalFollowTarget_024d4c8c);
BOTW_EXPORT(0x026b64a4, &getRuntimeTypeInfoHorseFollow_026b64a4);
BOTW_EXPORT(0x026b77f4, &getRuntimeTypeInfoHorseMoveToPlayer_026b77f4);
BOTW_EXPORT(0x027ea158, &enter_PracticeGuardianMiniNormal_027ea158);

} // namespace uking::ai
