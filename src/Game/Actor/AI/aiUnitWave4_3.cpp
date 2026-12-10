// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

u32 helper_ai_0284f6d4(void* self) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        const f32 fres_3 = botw::abi::call<f32>(
            0x02b6bce4u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
        const f32 ftmp_6 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) +
                             static_cast<f64>(fres_3));
        const f32 ftmp_10 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0xcu));
        const f32 ftmp_14 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_12);
        const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x1cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x2cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_18);
        const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_20);
        const u32 tmp_22 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x18u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_23);
        const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(
            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u))) + 0x1f8u), 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_22;
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_25);
        const u32 tmp_27 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_27;
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_28;
        const u32 res_29 = botw::abi::call<u32>(
            0x02b66938u, tmp_1, local_buf.ptr(), static_cast<f32>(ftmp_6),
            static_cast<f32>(ftmp_14), static_cast<f32>(ftmp_10), static_cast<f32>(3.14159274f),
            static_cast<f32>(3.40282347e+38f), static_cast<f32>(0.800000012f));
        return ((res_29 ^ 0x1u) & 0xffu);
    } else {
        return 0u;
    }
}

void helper_ai_028c1da0(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    botw::abi::call<void>(0x0271d688u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101579b4u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              local_buf.ptr());
        botw::abi::call<void>(0x02486054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                              local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)),
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)), 0u);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 == 0u) {
            botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  local_buf.ptr());
            botw::abi::call<void>(0x02486054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                  local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)),
                                  static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)), 0u);
        } else {
            if (ptr_val_4 == nullptr) {
                botw::abi::call<void>(0x0379864cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      local_buf.ptr());
                botw::abi::call<void>(0x02486054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      local_buf.ptr(),
                                      (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)),
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)), 0u);
            } else {
                const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_4, 0x18d0u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_6);
                const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_4, 0x18d4u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
                const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_4, 0x18d8u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_10);
                u32 val_12 = 0u;
                if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_val_4, 0xedcu)) + 0xfffffffcu) >=
                      4u)) {
                    val_12 = 1u;
                }
                botw::abi::call<void>(
                    0x02486054u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), local_buf.ptr(),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x48u)),
                    static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)), (val_12 & 0xffu));
            }
        }
    }
    return;
}

u32 helper_ai_02d3aef0(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 1u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1u;
            } else {
                void* ptr_val_10 = rawPtr(
                    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                        0x244u));
                if (!(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)),
                                                     0x78u)),
                          0x240u)) <= 0x15u)) {
                    ptr_val_10 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                      0x244u))) +
                                  0x54u);
                }
                return static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_val_10, 0x0u)), 0x7cu));
            }
        }
    }
}

u32 helper_ai_02d3b008(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 1u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1u;
            } else {
                void* ptr_val_10 = rawPtr(
                    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                        0x244u));
                if (!(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)),
                                                     0x78u)),
                          0x240u)) <= 0x15u)) {
                    ptr_val_10 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                      0x244u))) +
                                  0x54u);
                }
                return static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_val_10, 0x0u)), 0x8cu));
            }
        }
    }
}

u32 helper_ai_02d3b120(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 1u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1u;
            } else {
                void* ptr_val_10 = rawPtr(
                    fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(
                                            rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                        0x244u));
                if (!(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)),
                                                     0x78u)),
                          0x240u)) <= 0x15u)) {
                    ptr_val_10 = (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(ptr_val_7, 0x39cu)), 0x78u)),
                                      0x244u))) +
                                  0x54u);
                }
                return static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_val_10, 0x0u)), 0x9cu));
            }
        }
    }
}

u32 helper_ai_02d3d7b4(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                u32 val_11 = 0u;
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x840u)) >> 8u) & 0x1u) ==
                      0u)) {
                    u32 val_10 = 0u;
                    if (!(static_cast<u32>(fieldAt<u8>(ptr_val_7, 0x901u)) != 0u)) {
                        val_10 = 1u;
                    }
                    val_11 = val_10;
                }
                return (val_11 & 0xffu);
            }
        }
    }
}

u32 helper_ai_02d3f84c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                u32 val_11 = 0u;
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 14u) & 0x1u) ==
                      0u)) {
                    u32 val_10 = 0u;
                    if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x844u)) >> 24u) & 0x1u) ==
                          0u)) {
                        val_10 = 1u;
                    }
                    val_11 = val_10;
                }
                return (val_11 & 0xffu);
            }
        }
    }
}

void helper_ai_0253bd40(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(self, 0x11cu)) == 0u) {
        botw::abi::call<void>(0x026f9d44u, self);
        return;
    } else {
        fieldAt<u8>(self, 0x11cu) = static_cast<u8>(0u);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x253c024u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d9330u;
        const u32 res_3 = botw::abi::call<u32>(0x0294e940u, tmp_2);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                              local_buf.ptr(), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d933cu>("TargetVel");
        const u32 res_5 = botw::abi::call<u32>(0x0294eb44u, tmp_4);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_5,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x100d9348u>(
                "\343\202\261\343\203\237\343\202\253\343\203\253\346\224\273\346\222\203"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x253c0c0u, 0u);
        return;
    }
}

void helper_ai_0253be54(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(self, 0x11cu)) == 0u) {
        botw::abi::call<void>(0x02595614u, self);
        return;
    } else {
        fieldAt<u8>(self, 0x11cu) = static_cast<u8>(0u);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x253c024u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100d935cu;
        const u32 res_3 = botw::abi::call<u32>(0x0294e940u, tmp_2);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_3,
                              local_buf.ptr(), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100d9368u>("TargetVel");
        const u32 res_5 = botw::abi::call<u32>(0x0294eb44u, tmp_4);
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), res_5,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x100d9374u>(
                "\343\202\261\343\203\237\343\202\253\343\203\253\346\224\273\346\222\203"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x253c0c0u, 0u);
        return;
    }
}

void helper_ai_025741d8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0xd8u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e2c70u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x16dcu))) ==
                      3)) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0xd0u) = 0x100e2c30u;
                    botw::abi::call<void>(0x031f9818u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e346bu>("@P");
                    botw::abi::call<void>(0x031f9870u,
                                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), param_b,
                                          local_buf.ptr(), 0xcu, 4u);
                    botw::abi::call<void>(
                        0x037b5e8cu, static_cast<u32>(botw::global_at<be<u32>, 0x1047c2b8u>()),
                        rodataStr<0x100e3470u>("DragonIceBall"),
                        static_cast<u32>(fieldAt<be<u32>>(
                            rawPtr(botw::global_at<gptr<void>, 0x10463f6cu>()), 0x10u)),
                        0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u, 2u);
                }
            }
        }
    }
    return;
}

void helper_ai_0258b344(void* self, f32 fparam_1, f32 fparam_2) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258b9f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e6b5cu;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_1));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e6b50u>("DynAngAccel");
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_2));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e6b48u>("\346\270\233\351\200\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x258ba8cu, 0u);
    return;
}

void helper_ai_025bf480(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c14acu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0378de50u, (self + 0x7cu), 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100ed1dcu;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_5 = ptr_res_1;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100ed258u>("TargetWeapon");
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), ptr_val_6,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100ed24cu>("\347\233\276\346\213\276\343\201\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25c1548u, 0u);
    return;
}

u32 helper_ai_025c74cc(void* self, void* param_b, u32 param_c) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (ptr_val_2 == nullptr) {
                return 0u;
            } else {
                if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x364u)) >> 25u) & 0x1u) == 0u) {
                    return 0u;
                } else {
                    const u32 res_4 = botw::abi::call<u32>(0x025c4a9cu, self, param_b, 2u, param_c);
                    if (res_4 == 0u) {
                        return 0u;
                    } else {
                        const u32 res_5 = botw::abi::call<u32>(
                            0x0378daccu, static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u)),
                            (reinterpret_cast<u8*>(ptr_val_2) + 0x998u));
                        if (res_5 == 0u) {
                            return 0u;
                        } else {
                            const u32 tmp_6 =
                                (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x1u);
                            fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_6);
                            return 1u;
                        }
                    }
                }
            }
        }
    }
}

void helper_ai_025f0db8(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f1ab4u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0378de50u, (self + 0x138u), 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100f1e8cu;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_5 = ptr_res_1;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f1efcu>("TargetWeapon");
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), ptr_val_6,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f1ef0u>("\347\233\276\346\213\276\343\201\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f1b50u, 0u);
    return;
}

void helper_ai_025f2398(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f3278u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0378de50u, (self + 0x3cu), 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100f21c4u;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_5 = ptr_res_1;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f2214u>("TargetWeapon");
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), ptr_val_6,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100f2208u>("\347\233\276\346\213\276\343\201\204"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25f3314u, 0u);
    return;
}

u32 helper_ai_0265f254(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (ptr_res_1 == nullptr) {
        void* ptr_val_5 =
            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
            auto* tmp_2 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u));
            botw::global_at<be<u32>, 0x10488914u>() = 1u;
            botw::global_at<be<u32>, 0x10488918u>() = 0x10102f54u;
            ptr_val_5 = tmp_2;
        }
        void* ptr_val_8 = nullptr;
        if (ptr_val_5 == nullptr) {
            ptr_val_8 = nullptr;
        } else {
            const u32 res_6 = virtualCall<u32>(ptr_val_5, 0x0u, 0u);
            void* ptr_val_7 = ptr_val_5;
            if (!(res_6 != 0u)) {
                ptr_val_7 = nullptr;
            }
            ptr_val_8 = ptr_val_7;
        }
        const u32 res_9 = botw::abi::call<u32>(0x02b328b8u, ptr_val_8);
        if (res_9 == 0u) {
            return 0u;
        } else {
            return 1u;
        }
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_res_1, 0x1cu, 7u);
        if (static_cast<s32>(res_10) == 21) {
            return 1u;
        } else {
            const u32 res_11 = virtualCall<u32>(ptr_res_1, 0x1cu, 8u, 0u);
            if (res_11 != 0u) {
                return 1u;
            } else {
                void* ptr_val_15 =
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u));
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
                    auto* tmp_12 =
                        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x90u)), 0x0u));
                    botw::global_at<be<u32>, 0x10488914u>() = 1u;
                    botw::global_at<be<u32>, 0x10488918u>() = 0x10102f54u;
                    ptr_val_15 = tmp_12;
                }
                void* ptr_val_18 = nullptr;
                if (ptr_val_15 == nullptr) {
                    ptr_val_18 = nullptr;
                } else {
                    const u32 res_16 = virtualCall<u32>(ptr_val_15, 0x0u, 0u);
                    void* ptr_val_17 = ptr_val_15;
                    if (!(res_16 != 0u)) {
                        ptr_val_17 = nullptr;
                    }
                    ptr_val_18 = ptr_val_17;
                }
                const u32 res_19 = botw::abi::call<u32>(0x02b328b8u, ptr_val_18);
                if (res_19 == 0u) {
                    return 0u;
                } else {
                    return 1u;
                }
            }
        }
    }
}

u32 helper_ai_0266b630(u32 self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10104ec4u>(
        "\343\202\270\343\203\243\343\203\263\343\203\227\346\272\226\345\202\231");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_10 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x10104ed8u>("\343\202\270\343\203\243\343\203\263\343\203\227");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_9 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x10104eb8u>("\347\240\262\345\217\260\345\206\205");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_8 = 1u;
            if (!(res_3 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x10104ea8u>("\347\235\200\345\234\260");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                u32 val_7 = 1u;
                if (!(res_4 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x10104eb0u>("\345\270\260\351\202\204");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    u32 val_6 = 1u;
                    if (!(res_5 != 0u)) {
                        val_6 = 0u;
                    }
                    val_7 = val_6;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    return ((~(val_10 + 0xffffffffu)) + val_10 +
            ((static_cast<u64>(val_10) + 0xffffffffull) >> 32));
}

u32 helper_ai_0266bb40(u32 self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10104f50u>(
        "\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\350\277\275\345\276\223");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_10 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x10104f34u>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274"
                                   "\346\216\245\350\277\221\345\276\205\346\251\237");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_9 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x10104f68u>("\345\201\234\346\255\242\345\221\275\344\273\244");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_8 = 1u;
            if (!(res_3 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x10104f24u>("\346\270\233\351\200\237");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                u32 val_7 = 1u;
                if (!(res_4 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x10104f2cu>("\345\276\205\346\251\237");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    u32 val_6 = 1u;
                    if (!(res_5 != 0u)) {
                        val_6 = 0u;
                    }
                    val_7 = val_6;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    return ((~(val_10 + 0xffffffffu)) + val_10 +
            ((static_cast<u64>(val_10) + 0xffffffffull) >> 32));
}

u32 helper_ai_026ff700(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011a2a8u;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_4 = ptr_res_1;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x1011a2f0u;
    }
    if (ptr_val_5 == nullptr) {
        return 0u;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        if (res_6 == 0u) {
            return 0u;
        } else {
            if (ptr_val_5 != nullptr) {
                u32 val_8 = 1u;
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0x768u))) ==
                      6)) {
                    u32 val_7 = 1u;
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0x768u))) ==
                          7)) {
                        val_7 = 0u;
                    }
                    val_8 = val_7;
                }
                return (val_8 & 0xffu);
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_027667ec(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2acu));
    fieldAt<u8>(tmp_1, 0x0u) = static_cast<u8>(1u);
    botw::abi::call<void>(0x02953114u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 1u);
    botw::abi::call<void>(0x029530a0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10127f94u;
        ptr_val_5 = tmp_3;
    }
    if (!(ptr_val_5 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_5 == nullptr)) {
                const u32 tmp_7 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xa0cu)) & 0xfffeffffu);
                fieldAt<be<u32>>(ptr_val_5, 0xa0cu) = tmp_7;
            }
        }
    }
    botw::abi::call<void>(0x027667bcu, self);
    const u32 tmp_9 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10128000u;
    auto* ptr_res_10 =
        botw::abi::call<void*>(0x030ec10cu, (tmp_9 + 0xd4u), local_buf.ptr(), 4u, 1u);
    if (!(ptr_res_10 == nullptr)) {
        fieldAt<u8>(ptr_res_10, 0x0u) = static_cast<u8>(0u);
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012800cu>("\346\223\254\346\205\213\350\247\243\351\231\244"),
                     nullptr);
    return;
}

void helper_ai_028d2eb0(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015978cu;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xf00u)) & 0xfffeffffu);
                fieldAt<be<u32>>(ptr_val_3, 0xf00u) = tmp_5;
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d37f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101597d4u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101597c4u>("\343\203\221\343\202\277\343\203\274\343\203\2633"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d388cu, 0u);
    return;
}

void helper_ai_028d2fc4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015978cu;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xf00u)) & 0xfffeffffu);
                fieldAt<be<u32>>(ptr_val_3, 0xf00u) = tmp_5;
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d37f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101597fcu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101597ecu>("\343\203\221\343\202\277\343\203\274\343\203\2632"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d388cu, 0u);
    return;
}

void helper_ai_028d30d8(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x1015978cu;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 tmp_5 =
                    (static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0xf00u)) & 0xfffeffffu);
                fieldAt<be<u32>>(ptr_val_3, 0xf00u) = tmp_5;
            }
        }
    }
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d37f0u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10159824u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10159814u>("\343\203\221\343\202\277\343\203\274\343\203\2631"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28d388cu, 0u);
    return;
}

void helper_ai_02949188(u32 self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x294a438u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* ptr_res_1 = botw::abi::call<void*>(0x0378de50u, (self + 0x74u), 0u, 0u);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1016cac8u;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_5 = ptr_res_1;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1016cc70u>("TargetWeapon");
    botw::abi::call<void>(0x030ecec8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), ptr_val_6,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1016cc80u>("\346\255\246\345\231\250\347\231\272\350\246\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x294a4d4u, 0u);
    return;
}

u32 helper_ai_02d3f434(void* self) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                u32 val_12 = 0u;
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8dcu)) >> 2u) & 0x1u) ==
                      0u)) {
                    u32 val_11 = 0u;
                    if (!((static_cast<u32>(fieldAt<be<u32>>(ptr_val_8, 0x8dcu)) & 0x1u) == 0u)) {
                        val_11 = 1u;
                    }
                    val_12 = val_11;
                }
                return (val_12 & 0xffu);
            }
        }
    }
}

u32 helper_ai_02d41460(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    void* ptr_val_12 = nullptr;
    if (ptr_val_7 == nullptr) {
        ptr_val_12 = nullptr;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        void* ptr_val_11 = ptr_val_7;
        if (!(res_10 != 0u)) {
            ptr_val_11 = nullptr;
        }
        ptr_val_12 = ptr_val_11;
    }
    if (ptr_val_12 == nullptr) {
        return 0u;
    } else {
        const u32 res_13 = botw::abi::call<u32>(0x02d33698u);
        if (res_13 == 0u) {
            return 0u;
        } else {
            botw::abi::call<void>(0x02d37c54u);
            return 1u;
        }
    }
}

u32 helper_ai_02d41574(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    void* ptr_val_12 = nullptr;
    if (ptr_val_7 == nullptr) {
        ptr_val_12 = nullptr;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        void* ptr_val_11 = ptr_val_7;
        if (!(res_10 != 0u)) {
            ptr_val_11 = nullptr;
        }
        ptr_val_12 = ptr_val_11;
    }
    if (ptr_val_12 == nullptr) {
        return 0u;
    } else {
        const u32 res_13 = botw::abi::call<u32>(0x02d33698u);
        if (res_13 == 0u) {
            return 0u;
        } else {
            botw::abi::call<void>(0x02d379a4u);
            return 1u;
        }
    }
}

void helper_ai_032789e8(void* self) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486348u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486348u>() = 1u;
        botw::global_at<be<u32>, 0x104864bcu>() = 0x1029da30u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return;
        } else {
            if (ptr_val_2 == nullptr) {
                return;
            } else {
                const u32 res_4 = virtualCall<u32>(ptr_val_2, 0xe8u, 147u);
                if (res_4 == 0u) {
                    if (!(static_cast<u32>(fieldAt<u8>(self, 0x20u)) == 0u)) {
                        botw::abi::call<void>(0x03278960u, self);
                        fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
                    }
                    return;
                } else {
                    const u32 res_5 = botw::abi::call<u32>(0x0339a288u);
                    if (res_5 == 0u) {
                        if (!(static_cast<u32>(fieldAt<u8>(self, 0x20u)) == 0u)) {
                            botw::abi::call<void>(0x03278960u, self);
                            fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
                        }
                        return;
                    } else {
                        const u32 res_6 = botw::abi::call<u32>(0x0339a280u);
                        if (res_6 == 0u) {
                            if (!(static_cast<u32>(fieldAt<u8>(self, 0x20u)) == 0u)) {
                                botw::abi::call<void>(0x03278960u, self);
                                fieldAt<u8>(self, 0x20u) = static_cast<u8>(0u);
                            }
                            return;
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0x20u)) != 0u) {
                                return;
                            } else {
                                botw::abi::call<void>(0x032788d8u, self);
                                fieldAt<u8>(self, 0x20u) = static_cast<u8>(1u);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}

u32 helper_ai_024eab10(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* ptr_res_2 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
    u32 val_3 = 1u;
    if (!(ptr_res_2 == nullptr)) {
        val_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_2, 0x0u));
    }
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_3 ^ 0x80000000u);
    const f32 ftmp_5 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
         static_cast<f64>(4503601774854144.0)));
    const u32 res_7 = virtualCall<u32>(tmp_1, 0xe8u, 29u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (res_7 ^ 0x80000000u);
    u32 val_10 = 1u;
    if (!(static_cast<f64>(ftmp_5) <
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(static_cast<f32>(
                  (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                   static_cast<f64>(4503601774854144.0)))) *
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))))))) {
        u32 val_9 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                  rawPtr(fieldAt<gptr<void>>(self, 0x30u)), 0x0u))) < static_cast<f64>(0.0f))) {
            val_9 = 0u;
        } else {
            u32 val_8 = 1u;
            if (!(!(static_cast<f64>(ftmp_5) > static_cast<f64>(0.0f)))) {
                val_8 = 0u;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    return (val_10 & 0xffu);
}

void helper_ai_0254ad1c(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x0u)) != nullptr) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
        const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
        const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_8;
        fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_5;
        const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
        const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_11;
        const f32 ftmp_14 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))) -
                             static_cast<f64>(ftmp_12));
        const f32 ftmp_15 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x4u))) -
                             static_cast<f64>(ftmp_13));
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_14);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_15);
        const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        const f32 ftmp_23 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))) -
                             static_cast<f64>(ftmp_18));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_23);
        const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_25;
        const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_20;
        const u32 tmp_28 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_29 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        const f32 ftmp_31 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
             static_cast<f64>(
                 static_cast<f32>(static_cast<f64>(ftmp_26) * static_cast<f64>(ftmp_26)))));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_28;
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_29);
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(0.0f);
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_26);
        if (!(!(static_cast<f64>(ftmp_31) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_33 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))))) *
                            static_cast<f64>(ftmp_31)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_34 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))))) *
                            static_cast<f64>(ftmp_31)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_37 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))))) *
                            static_cast<f64>(ftmp_31)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_31)))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_37);
            fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_33);
            fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_34);
        }
        return;
    } else {
        const f32 ftmp_40 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df4u>());
        fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_40);
        const f32 ftmp_42 = static_cast<f32>(botw::global_at<be<f32>, 0x10549df8u>());
        fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_42);
        const f32 ftmp_44 = static_cast<f32>(botw::global_at<be<f32>, 0x10549dfcu>());
        fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_44);
        return;
    }
}

u32 helper_ai_025c94b8(u32 self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x100edbc0u>("\350\253\246\343\202\201");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_10 = 1u;
    if (!(res_1 != 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x100edbe0u>("\351\237\263\346\260\227\343\201\245\343\201\215");
        const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_9 = 1u;
        if (!(res_2 != 0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x100edbc8u>("\350\241\214\345\213\225\344\270\255\344\273\262\351\226"
                                       "\223\347\231\272\350\246\213");
            const u32 res_3 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_8 = 1u;
            if (!(res_3 != 0u)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x100edbf0u>(
                    "\344\270\215\350\252\277\344\273\262\351\226\223\347\231\272\350\246\213");
                const u32 res_4 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                u32 val_7 = 1u;
                if (!(res_4 != 0u)) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x100edc04u>("\350\204\205\345\250\201\346\204\237\347\237\245");
                    const u32 res_5 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    u32 val_6 = 1u;
                    if (!(res_5 != 0u)) {
                        val_6 = 0u;
                    }
                    val_7 = val_6;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        val_10 = val_9;
    }
    return (val_10 & 0xffu);
}

u32 helper_ai_026952e0(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x118u))) >
            static_cast<f64>(1.1920929e-07f)))) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x118u));
    }
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(self, 0x160u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_6;
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(self, 0x158u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_11;
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_23 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(
              static_cast<f64>(ftmp_12) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
          static_cast<f64>(static_cast<f32>(
              static_cast<f64>(ftmp_12) -
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_4) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
             static_cast<f64>(static_cast<f32>(
                 static_cast<f64>(ftmp_4) -
                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u)))))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_14;
    f32 fval_25 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>((
                (static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_12) -
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))))) *
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(ftmp_12) - static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0xcu)))))) +
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(ftmp_4) -
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(ftmp_4) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            local_buf.ptr(), 0x14u)))))))))) > static_cast<f64>(0.0f)))) {
        fval_25 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))))) *
                    static_cast<f64>(ftmp_23)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_23)))) *
                                 static_cast<f64>(0.5f))));
    }
    u32 val_27 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x118u))) >
          static_cast<f64>(1.1920929e-07f))) {
        u32 val_26 = 0u;
        if (!(static_cast<f64>(
                  static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(ftmp_23))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xf4u)), 0x0u))))) {
            val_26 = 1u;
        }
        val_27 = val_26;
    }
    return (val_27 & 0xffu);
}

u32 helper_ai_026ca6f0(void* self) {
    botw::GuestLocal<LocalStorage<0x30u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x0u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_15 =
        static_cast<f32>(static_cast<f64>(ftmp_7) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x8u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_15);
    const f32 ftmp_19 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_19);
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_21);
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_23);
    botw::abi::call<void>(0x037cfcc4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
    botw::abi::call<void>(0x037cfc78u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                          local_buf.ptr(), (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    const f32 fres_25 = botw::abi::call<f32>(
        0x02b6bce4u, tmp_1,
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)));
    u32 val_27 = 0u;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u)))) +
                 static_cast<f64>(static_cast<f32>(
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))) *
                     static_cast<f64>(
                         static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u)))))))) <
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) +
                    static_cast<f64>(fres_25))) *
                static_cast<f64>(
                    static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                         rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))) +
                                     static_cast<f64>(fres_25)))))))) {
        u32 val_26 = 0u;
        if (!(!(static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u))) *
                     static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u)))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) *
                        static_cast<f64>(
                            static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu)))))))) <
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) +
                        static_cast<f64>(fres_25))) *
                    static_cast<f64>(
                        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) +
                                         static_cast<f64>(fres_25)))))))) {
            val_26 = 1u;
        }
        val_27 = val_26;
    }
    return (val_27 & 0xffu);
}

void helper_ai_027ff828(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (((static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) >>
          5u) &
         0x1u) == 0u) {
        const u32 res_1 = botw::abi::call<u32>(0x027ff7a4u, self);
        if (res_1 == 0u) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x1013a35cu>("LockOn");
            botw::abi::call<void>(0x0339bd18u, tmp_2);
            return;
        } else {
            auto* ptr_res_3 = botw::abi::call<void*>(0x027ff7a4u, self);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xcu;
            if (((~((static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x64u)) & 0x1000u) +
                    0xffffffffu)) +
                 (static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x64u)) & 0x1000u) +
                 ((static_cast<u64>(
                       (static_cast<u32>(fieldAt<be<u32>>(ptr_res_3, 0x64u)) & 0x1000u)) +
                   0xffffffffull) >>
                  32)) == 0u) {
                const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                    rodataStr<0x1013a35cu>("LockOn");
                botw::abi::call<void>(0x0339bd18u, tmp_4);
                return;
            } else {
                const u32 res_8 = botw::abi::call<u32>(
                    0x0339bd88u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (res_8 != 0u) {
                    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
                        rodataStr<0x1013a35cu>("LockOn");
                    botw::abi::call<void>(0x0339bd18u, tmp_9);
                    return;
                } else {
                    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
                        rodataStr<0x1013a35cu>("LockOn");
                    botw::abi::call<void>(0x0339bd38u, tmp_10);
                    return;
                }
            }
        }
    } else {
        auto* tmp_11 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x1013a35cu>("LockOn");
        botw::abi::call<void>(0x0339bd38u, tmp_11);
        return;
    }
}

void helper_ai_028ee558(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfeffffffu);
    fieldAt<be<u32>>(tmp_1, 0x364u) = tmp_2;
    const u32 tmp_3 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x364u)) &
         0xfdffffffu);
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(tmp_4, 0x364u) = tmp_3;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ef3b4u);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015d144u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_5,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015d150u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    const f32 ftmp_7 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(ftmp_7);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_7);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1015d15cu>("\347\224\237\345\255\230\350\200\205\346\234\211"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x28ef450u, 0u);
    return;
}

void helper_ai_02d38b6c(void* self, u32 param_b, u32 param_c, u32 param_d) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_2;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (!(ptr_val_8 == nullptr)) {
        const u32 res_10 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (!(res_10 == 0u)) {
            if (!(ptr_val_8 == nullptr)) {
                botw::abi::call<void>(0x02d37560u, ptr_val_8, param_b, param_c, param_d);
            }
        }
    }
    return;
}

u32 helper_ai_02d39294(void* self, u32 param_b) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_8 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 =
                    botw::abi::call<u32>(0x0378da58u, (reinterpret_cast<u8*>(ptr_val_8) + 0xa50u));
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d41350(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    void* ptr_val_12 = nullptr;
    if (ptr_val_7 == nullptr) {
        ptr_val_12 = nullptr;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        void* ptr_val_11 = ptr_val_7;
        if (!(res_10 != 0u)) {
            ptr_val_11 = nullptr;
        }
        ptr_val_12 = ptr_val_11;
    }
    if (ptr_val_12 == nullptr) {
        return 0u;
    } else {
        virtualCall<void>(ptr_val_12, 0xe8u, 322u);
        return 1u;
    }
}

u32 helper_ai_02524444(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d66a0u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 != nullptr) {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 187u);
                u32 val_12 = 0u;
                if (!(res_5 != 0u)) {
                    u32 val_11 = 0u;
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x768u))) ==
                        2) {
                        val_11 = 1u;
                    } else {
                        const u32 res_6 = virtualCall<u32>(ptr_val_3, 0xe8u, 156u);
                        u32 val_10 = 0u;
                        if (res_6 != 0u) {
                            u32 val_7 = 0u;
                            if (!(static_cast<s32>(static_cast<u32>(
                                      fieldAt<be<u32>>(ptr_val_3, 0x768u))) != 3)) {
                                val_7 = 1u;
                            }
                            val_10 = val_7;
                        } else {
                            u32 val_9 = 0u;
                            if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x364u)) >> 9u) &
                                   0x1u) == 0u)) {
                                u32 val_8 = 0u;
                                if (!(static_cast<s32>(static_cast<u32>(
                                          fieldAt<be<u32>>(ptr_val_3, 0x768u))) != 3)) {
                                    val_8 = 1u;
                                }
                                val_9 = val_8;
                            }
                            val_10 = val_9;
                        }
                        val_11 = val_10;
                    }
                    val_12 = val_11;
                }
                return (val_12 & 0xffu);
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_02551eac(void* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                          0x34u, 0x25528fcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100dd540u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100dd534u;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), tmp_2,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    }
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x24u)) == nullptr)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x100dd54cu;
        botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0xffffffffu,
                              static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x0u))));
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100dd55cu>("\346\235\241\344\273\266\346\210\220\345\212\237"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                          0x34u, 0x2552998u, 0u);
    return;
}

void helper_ai_02551fb8(void* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                          0x34u, 0x25528fcu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x698u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100dd578u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu)) == 0u)) {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2cu));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x100dd56cu;
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), tmp_2,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    }
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x24u)) == nullptr)) {
        auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x100dd584u;
        botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0xffffffffu,
                              static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_3, 0x0u))));
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100dd594u>("\346\235\241\344\273\266\345\244\261\346\225\227"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0x20u,
                          0x34u, 0x2552998u, 0u);
    return;
}

void helper_ai_0260eecc(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f6904u>(
        "\345\210\235\346\234\237\351\205\215\347\275\256\345\270\260\351\202\204");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        botw::abi::call<void>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x2612c50u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100f68f8u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                              (reinterpret_cast<u8*>(self) + 0x108u), local_buf.ptr(), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100f6918u>("IsEscape");
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(
            reinterpret_cast<ksys::act::ai::Ai*>(self),
            rodataStr<0x100f6904u>(
                "\345\210\235\346\234\237\351\205\215\347\275\256\345\270\260\351\202\204"),
            reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x2612cecu, 0u);
    }
    return;
}

void helper_ai_02660b28(void* self, void* param_b, void* param_c) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(param_c, 0x0u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10103368u;
        }
        if (!(param_b == nullptr)) {
            const u32 res_6 = virtualCall<u32>(param_b, 0xe8u, 0u);
            if (!(res_6 == 0u)) {
                if (!(param_b == nullptr)) {
                    if (!(rawPtr(fieldAt<gptr<void>>(param_b, 0xa8cu)) == nullptr)) {
                        auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(param_b, 0xa8cu));
                        botw::abi::call<void>(0x0378dce8u,
                                              rawPtr(fieldAt<gptr<void>>(param_b, 0xa8cu)),
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        virtualCall<void>(tmp_7, 0x14u, 9u, tmp_7,
                                          rawPtr(fieldAt<gptr<void>>(tmp_7, 0x14u)),
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(tmp_7, 0x14u)), 0x54u)));
                        virtualCall<void>(param_c, 0x4u, 2u);
                        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
                        fieldAt<be<u16>>(tmp_7, 0x1eu) = static_cast<u16>(0xffffffffu);
                        fieldAt<be<u32>>(tmp_7, 0x18u) = tmp_8;
                        fieldAt<be<u16>>(tmp_7, 0x1cu) = static_cast<u16>(0xffffffffu);
                    }
                }
            }
        }
    }
    return;
}

u32 helper_ai_02738320(void* self, void* param_b, u32 param_c, u32 param_d, u32 param_e,
                       u32 param_f, u32 param_g, void* param_h) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (((static_cast<u32>(fieldAt<be<u32>>(param_h, 0x10u)) >> 3u) & 0x1u) == 0u) {
        const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
        fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        botw::abi::call<void>(0x0312a6e4u, tmp_1, local_buf.ptr());
        const u32 res_3 = botw::abi::call<u32>(0x02afe89cu, local_buf.ptr(),
                                               static_cast<u32>(fieldAt<be<u32>>(param_h, 0x10u)),
                                               static_cast<u32>(fieldAt<be<u32>>(param_h, 0x14u)));
        if (res_3 != 0u) {
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            return 0u;
        } else {
            if (((static_cast<u32>(fieldAt<be<u32>>(param_h, 0x14u)) >> 15u) & 0x1u) != 0u) {
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                return 0u;
            } else {
                if (static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) -
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x1cu))))) <
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x14u)))) {
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    return 1u;
                } else {
                    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x18u))) <
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(self, 0x1cu))))))) {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        return 0u;
                    } else {
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        return 1u;
                    }
                }
            }
        }
    } else {
        return 0u;
    }
}

void helper_ai_028f75a8(void* self, void* param_b, void* param_c) {
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(param_c, 0x0u)), 0x0u)) ==
          static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x1015e144u;
        }
        if (!(param_b == nullptr)) {
            const u32 res_6 = virtualCall<u32>(param_b, 0xe8u, 0u);
            if (!(res_6 == 0u)) {
                if (!(param_b == nullptr)) {
                    if (!(rawPtr(fieldAt<gptr<void>>(param_b, 0xa8cu)) == nullptr)) {
                        auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(param_b, 0xa8cu));
                        botw::abi::call<void>(0x0378dce8u,
                                              rawPtr(fieldAt<gptr<void>>(param_b, 0xa8cu)),
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                        virtualCall<void>(tmp_7, 0x14u, 9u, tmp_7,
                                          rawPtr(fieldAt<gptr<void>>(tmp_7, 0x14u)),
                                          static_cast<u32>(fieldAt<be<u32>>(
                                              rawPtr(fieldAt<gptr<void>>(tmp_7, 0x14u)), 0x54u)));
                        virtualCall<void>(param_c, 0x4u, 2u);
                        const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
                        fieldAt<be<u16>>(tmp_7, 0x1eu) = static_cast<u16>(0xffffffffu);
                        fieldAt<be<u32>>(tmp_7, 0x18u) = tmp_8;
                        fieldAt<be<u16>>(tmp_7, 0x1cu) = static_cast<u16>(0xffffffffu);
                    }
                }
            }
        }
    }
    return;
}

u32 helper_ai_0290e274(void* self) {
    auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
    if (ptr_res_1 == nullptr) {
        void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104879bcu>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104879bcu>() = 1u;
            botw::global_at<be<u32>, 0x104879c8u>() = 0x10161eecu;
            ptr_val_5 = tmp_3;
        }
        if (ptr_val_5 == nullptr) {
            const u32 res_6 = botw::abi::call<u32>(0x025e8af0u, self);
            return res_6;
        } else {
            const u32 res_7 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
            if (res_7 == 0u) {
                const u32 res_8 = botw::abi::call<u32>(0x025e8af0u, self);
                return res_8;
            } else {
                if (ptr_val_5 == nullptr) {
                    const u32 res_9 = botw::abi::call<u32>(0x025e8af0u, self);
                    return res_9;
                } else {
                    if (static_cast<u32>(fieldAt<u8>(ptr_val_5, 0xf7cu)) == 0u) {
                        const u32 res_10 = botw::abi::call<u32>(0x025e8af0u, self);
                        return res_10;
                    } else {
                        return 1u;
                    }
                }
            }
        }
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_res_1, 0x1cu, 7u);
        if (static_cast<s32>(res_11) != 6) {
            void* ptr_val_15 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104879bcu>()) != 0u)) {
                auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x104879bcu>() = 1u;
                botw::global_at<be<u32>, 0x104879c8u>() = 0x10161eecu;
                ptr_val_15 = tmp_13;
            }
            if (ptr_val_15 == nullptr) {
                const u32 res_16 = botw::abi::call<u32>(0x025e8af0u, self);
                return res_16;
            } else {
                const u32 res_17 = virtualCall<u32>(ptr_val_15, 0xe8u, 0u);
                if (res_17 == 0u) {
                    const u32 res_18 = botw::abi::call<u32>(0x025e8af0u, self);
                    return res_18;
                } else {
                    if (ptr_val_15 == nullptr) {
                        const u32 res_19 = botw::abi::call<u32>(0x025e8af0u, self);
                        return res_19;
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(ptr_val_15, 0xf7cu)) == 0u) {
                            const u32 res_20 = botw::abi::call<u32>(0x025e8af0u, self);
                            return res_20;
                        } else {
                            return 1u;
                        }
                    }
                }
            }
        } else {
            return 0u;
        }
    }
}

void helper_ai_029617e0(void* self, u32 param_b, void* param_c) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
    const f32 ftmp_7 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(ftmp_5));
    const f32 ftmp_13 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
    const f32 ftmp_14 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_13);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_14);
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                  static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) *
                                                                    static_cast<f64>(ftmp_7)))))) >
            static_cast<f64>(0.0f)))) {
        const f32 ftmp_17 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))) *
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) *
                                                            static_cast<f64>(ftmp_7))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_21 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))) *
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) *
                                                            static_cast<f64>(ftmp_7))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_22 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 /
                              std::sqrt(static_cast<f64>(static_cast<f32>(
                                  ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))) *
                         static_cast<f64>((
                             1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>((
                                 (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                 static_cast<f64>(static_cast<f32>(
                                     static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                          static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) *
                                                            static_cast<f64>(ftmp_7))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>((
                                   (static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_15)) +
                                   static_cast<f64>(static_cast<f32>(
                                       static_cast<f64>(ftmp_7) * static_cast<f64>(ftmp_7))))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_17);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_21);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_22);
    }
    botw::abi::call<void>(0x03c6fc8cu, local_buf.ptr(), param_b,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) <
            static_cast<f64>(0.0f)))) {
    }
    return;
}

void helper_ai_02bfebc8(void* self) {
    auto* ptr_res_1 = botw::abi::call<void*>(0x02c0378cu);
    if (!(ptr_res_1 == nullptr)) {
        void* ptr_val_40 = nullptr;
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) != 0u) {
            botw::abi::call<void>(
                0x03c6fe5cu,
                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) + 0x3cu),
                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) + 0x368u));
            void* ptr_val_20 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) != 0u) {
                const f32 ftmp_3 = static_cast<f32>(
                    fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u), 0x6cu));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x398u) =
                    static_cast<f32>(ftmp_3);
                const f32 ftmp_5 = static_cast<f32>(
                    fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u), 0x70u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x39cu) =
                    static_cast<f32>(ftmp_5);
                const f32 ftmp_7 = static_cast<f32>(
                    fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u), 0x74u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x3a0u) =
                    static_cast<f32>(ftmp_7);
                void* ptr_val_9 = nullptr;
                if (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) != 0u) {
                    ptr_val_9 = (reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u);
                } else {
                    ptr_val_9 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                         static_cast<u32>(
                             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) *
                             132));
                }
                ptr_val_20 = ptr_val_9;
            } else {
                auto* tmp_12 =
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                     static_cast<u32>(
                         static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) * 132));
                const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                     static_cast<u32>(
                         static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) * 132)),
                    0x6cu));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x398u) =
                    static_cast<f32>(ftmp_13);
                const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(tmp_12, 0x70u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x39cu) =
                    static_cast<f32>(ftmp_15);
                const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_12, 0x74u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x3a0u) =
                    static_cast<f32>(ftmp_17);
                void* ptr_val_19 = nullptr;
                if (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) == 0u) {
                    ptr_val_19 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                         static_cast<u32>(
                             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) *
                             132));
                } else {
                    ptr_val_19 = (reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u);
                }
                ptr_val_20 = ptr_val_19;
            }
            ptr_val_40 = ptr_val_20;
        } else {
            botw::abi::call<void>(
                0x03c6fe5cu,
                (reinterpret_cast<u8*>(
                     (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                      static_cast<u32>(
                          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) *
                          132))) +
                 0x3cu),
                (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u)) + 0x368u));
            void* ptr_val_39 = nullptr;
            if (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) == 0u) {
                auto* tmp_23 =
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                     static_cast<u32>(
                         static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) * 132));
                const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                     static_cast<u32>(
                         static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) * 132)),
                    0x6cu));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x398u) =
                    static_cast<f32>(ftmp_24);
                const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(tmp_23, 0x70u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x39cu) =
                    static_cast<f32>(ftmp_26);
                const f32 ftmp_28 = static_cast<f32>(fieldAt<be<f32>>(tmp_23, 0x74u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x3a0u) =
                    static_cast<f32>(ftmp_28);
                void* ptr_val_30 = nullptr;
                if (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) == 0u) {
                    ptr_val_30 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                         static_cast<u32>(
                             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) *
                             132));
                } else {
                    ptr_val_30 = (reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u);
                }
                ptr_val_39 = ptr_val_30;
            } else {
                const f32 ftmp_32 = static_cast<f32>(
                    fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u), 0x6cu));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x398u) =
                    static_cast<f32>(ftmp_32);
                const f32 ftmp_34 = static_cast<f32>(
                    fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u), 0x70u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x39cu) =
                    static_cast<f32>(ftmp_34);
                const f32 ftmp_36 = static_cast<f32>(
                    fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u), 0x74u));
                fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x3a0u) =
                    static_cast<f32>(ftmp_36);
                void* ptr_val_38 = nullptr;
                if (static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu)) != 0u) {
                    ptr_val_38 = (reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u);
                } else {
                    ptr_val_38 =
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_res_1) + 0xbf0u)) +
                         static_cast<u32>(
                             static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4cu))) *
                             132));
                }
                ptr_val_39 = ptr_val_38;
            }
            ptr_val_40 = ptr_val_39;
        }
        const f32 ftmp_42 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_40, 0x78u));
        fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x3a4u) =
            static_cast<f32>(ftmp_42);
        const f32 ftmp_44 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_40, 0x7cu));
        fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x3a8u) =
            static_cast<f32>(ftmp_44);
        const f32 ftmp_46 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_40, 0x80u));
        fieldAt<be<f32>>((reinterpret_cast<u8*>(ptr_res_1) + 0x550u), 0x3acu) =
            static_cast<f32>(ftmp_46);
    }
    return;
}

void helper_ai_02d38a60(void* self, u32 param_b) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (!(ptr_val_7 == nullptr)) {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (!(res_9 == 0u)) {
            if (!(ptr_val_7 == nullptr)) {
                botw::abi::call<void>(0x030bb668u, (reinterpret_cast<u8*>(ptr_val_7) + 0x1028u));
                botw::abi::call<void>(
                    0x0378dce8u,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_val_7) + 0x1028u)) + 0x3cu),
                    param_b);
                botw::abi::call<void>(0x030bb69cu, (reinterpret_cast<u8*>(ptr_val_7) + 0x1028u));
            }
        }
    }
    return;
}

f32 helper_ai_02528f18(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_4 = tmp_2;
    }
    f32 fval_13 = 0.0f;
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        f32 fval_12 = 0.0f;
        if (!(res_5 == 0u)) {
            f32 fval_11 = 0.0f;
            if (!(ptr_val_4 == nullptr)) {
                const f32 fres_6 = botw::abi::call<f32>(0x0249fd34u, ptr_val_4);
                const u32 res_7 = virtualCall<u32>(ptr_val_4, 0xe8u, 141u);
                f32 fval_10 = fres_6;
                if (!(res_7 == 0u)) {
                    auto* ptr_res_8 = virtualCall<void*>(ptr_val_4, 0xe8u, 147u);
                    void* ptr_val_9 = rawPtr(fieldAt<gptr<void>>(
                        rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(ptr_res_8, 0x39cu)),
                                                   0x78u)),
                        0x244u));
                    if (!(static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(fieldAt<gptr<void>>(
                                  rawPtr(fieldAt<gptr<void>>(ptr_res_8, 0x39cu)), 0x78u)),
                              0x240u)) <= 4u)) {
                        ptr_val_9 =
                            (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(
                                 rawPtr(fieldAt<gptr<void>>(
                                     rawPtr(fieldAt<gptr<void>>(ptr_res_8, 0x39cu)), 0x78u)),
                                 0x244u))) +
                             0x10u);
                    }
                    fval_10 = static_cast<f32>(
                        static_cast<f64>(fres_6) *
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                            rawPtr(fieldAt<gptr<void>>(ptr_val_9, 0x0u)), 0x60u))));
                }
                fval_11 = fval_10;
            }
            fval_12 = fval_11;
        }
        fval_13 = fval_12;
    }
    return fval_13;
}

void helper_ai_02583d3c(u32 self, f32 fparam_1, f32 fparam_2) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2584240u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e5280u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_1));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100e528cu>("DynMoveSpeed");
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(fparam_2));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e5278u>("\346\210\273\343\202\213"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x25842dcu, 0u);
    return;
}

void helper_ai_025bc820(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    const u32 tmp_3 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u)) ^
         0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
    const f32 ftmp_4 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x5cu) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x60u) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(10.0f);
    fieldAt<be<f32>>(self, 0x68u) = static_cast<f32>(10.0f);
    fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x25bd770u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100ecd84u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100ecd7cu>("\347\247\273\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x25bd80cu, 0u);
    return;
}

void helper_ai_0271545c(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
        rodataStr<0x1011bc6cu>("\346\224\273\346\222\203");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    if (!((res_1 ^ 0x1u) == 0u)) {
        fieldAt<u8>(self, 0x2cu) = static_cast<u8>(0u);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2715778u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011bc80u;
        botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0u,
                              local_buf.ptr(), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011bc74u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                              (reinterpret_cast<u8*>(self) + 0x30u), local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1011bc6cu>("\346\224\273\346\222\203"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x2715814u, 0u);
    }
    return;
}

u32 helper_ai_0276b294(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x101292c8u;
        ptr_val_3 = tmp_1;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_val_3 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_5 = ptr_val_3;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    u32 val_15 = 0u;
    if (!(ptr_val_6 == nullptr)) {
        u32 val_14 = 0u;
        if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_6, 0x9f4u))) >
              static_cast<f64>(1.1920929e-07f))) {
            const u32 res_7 = botw::abi::call<u32>(0x0276b18cu, self);
            u32 val_13 = 0u;
            if (!(res_7 == 0u)) {
                const u32 res_8 = botw::abi::call<u32>(0x0276ad94u, self);
                u32 val_12 = 0u;
                if (!(res_8 == 0u)) {
                    botw::abi::call<void>(
                        0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
                    const u32 res_10 = botw::abi::call<u32>(
                        0x02a26484u,
                        (static_cast<u32>(botw::global_at<be<u32>, 0x1046378cu>()) + 0x3d0u));
                    u32 val_11 = 0u;
                    if (!(res_10 == 0u)) {
                        val_11 = 1u;
                    }
                    val_12 = val_11;
                }
                val_13 = val_12;
            }
            val_14 = val_13;
        }
        val_15 = val_14;
    }
    return (val_15 & 0xffu);
}

void helper_ai_0277090c(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(param_b, 0x9dcu)), 0x129u)) != 0u) {
        const u32 tmp_4 = (static_cast<u32>(fieldAt<u8>(self, 0x45u)) & 0x8u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
        if (((~(tmp_4 + 0xffffffffu)) + tmp_4 +
             ((static_cast<u64>(tmp_4) + 0xffffffffull) >> 32)) == 0u) {
            return;
        } else {
            botw::abi::call<void>(0x0277021cu, self);
            botw::abi::call<void>(0x0331e264u, param_c);
            const u32 tmp_5 = static_cast<u32>(fieldAt<u8>(self, 0x45u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 3u;
            fieldAt<u8>(self, 0x45u) = static_cast<u8>((tmp_5 & ~8u));
            return;
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(param_b, 0x9e0u)), 0x129u)) !=
            0u) {
            const u32 tmp_10 = (static_cast<u32>(fieldAt<u8>(self, 0x45u)) & 0x8u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
            if (((~(tmp_10 + 0xffffffffu)) + tmp_10 +
                 ((static_cast<u64>(tmp_10) + 0xffffffffull) >> 32)) == 0u) {
                return;
            } else {
                botw::abi::call<void>(0x0277021cu, self);
                botw::abi::call<void>(0x0331e264u, param_c);
                const u32 tmp_11 = static_cast<u32>(fieldAt<u8>(self, 0x45u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 3u;
                fieldAt<u8>(self, 0x45u) = static_cast<u8>((tmp_11 & ~8u));
                return;
            }
        } else {
            if ((static_cast<u32>(fieldAt<be<u32>>(param_b, 0xb78u)) & 0x1u) == 0u) {
                const u32 tmp_15 = static_cast<u32>(fieldAt<u8>(self, 0x45u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 3u;
                if (!((((tmp_15 & 0x8u) == 0u) ? 1u : 0u) == 0u)) {
                    botw::abi::call<void>(0x0339bd70u, param_b);
                    const u32 tmp_16 = static_cast<u32>(fieldAt<u8>(self, 0x45u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 3u;
                    fieldAt<u8>(self, 0x45u) = static_cast<u8>((tmp_16 | 0x8u));
                }
                return;
            } else {
                const u32 tmp_23 = (static_cast<u32>(fieldAt<u8>(self, 0x45u)) & 0x8u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
                if (((~(tmp_23 + 0xffffffffu)) + tmp_23 +
                     ((static_cast<u64>(tmp_23) + 0xffffffffull) >> 32)) == 0u) {
                    return;
                } else {
                    botw::abi::call<void>(0x0277021cu, self);
                    botw::abi::call<void>(0x0331e264u, param_c);
                    const u32 tmp_24 = static_cast<u32>(fieldAt<u8>(self, 0x45u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 3u;
                    fieldAt<u8>(self, 0x45u) = static_cast<u8>((tmp_24 & ~8u));
                    return;
                }
            }
        }
    }
}

void helper_ai_027c17b4(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x101315b4u>("");
    botw::abi::call<void>(0x0370ee34u, tmp_1, 0x3bu, local_buf.ptr());
    botw::abi::call<void>(0x02b41780u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c41c8u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101315c0u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_3,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x40u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101315ccu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_4,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101315b8u>("\351\200\203\350\265\260"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x27c4264u, 0u);
    return;
}

void helper_ai_0286b598(u32 self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    if (param_b == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10149b20u;
        const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        if (res_1 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                rodataStr<0x10149b30u>("\346\260\264\344\270\212\345\276\205\346\251\237");
            const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self,
                                                   (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            if (res_2 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10149b40u;
                const u32 res_3 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (res_3 == 0u) {
                } else {
                }
            } else {
                const u32 res_4 = botw::abi::call<u32>(0x02e1ae9cu, 0u);
                if (res_4 != 0u) {
                } else {
                }
            }
        } else {
            const u32 res_5 = botw::abi::call<u32>(0x02e19534u, 0u);
            if (res_5 != 0u) {
            } else {
            }
        }
    } else {
        const u32 res_6 = botw::abi::call<u32>(0x02e19534u, 0u);
        if (res_6 == 0u) {
        } else {
            const u32 res_7 = botw::abi::call<u32>(0x02e1af4cu, 0u);
            if (res_7 == 0u) {
                const u32 res_8 = botw::abi::call<u32>(0x02e1ae9cu, 0u);
                if (res_8 != 0u) {
                } else {
                }
            } else {
            }
        }
    }
    return;
}

void helper_ai_02d38c7c(void* self, f32 fparam_1) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (!(ptr_val_7 == nullptr)) {
        const u32 res_8 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (!(res_8 == 0u)) {
            if (!(ptr_val_7 == nullptr)) {
                botw::abi::call<void>(0x02d38240u, ptr_val_7, static_cast<f32>(fparam_1),
                                      static_cast<f32>(0.0f));
            }
        }
    }
    return;
}

u32 helper_ai_02d39084(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0x10549dd0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0x10549dd0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0x10549dd0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 245u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3918c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0x10549dd0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0x10549dd0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0x10549dd0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 243u);
                return res_10;
            }
        }
    }
}

f32 helper_ai_02d3b238(void* self) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_8 == nullptr) {
        return 1.0f;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 1.0f;
        } else {
            if (ptr_val_8 == nullptr) {
                return 1.0f;
            } else {
                const f32 fres_12 = virtualCall<f32>(ptr_val_8, 0xe8u, 231u);
                return fres_12;
            }
        }
    }
}

f32 helper_ai_02d3d268(void* self) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_8 == nullptr) {
        return 1.0f;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 1.0f;
        } else {
            if (ptr_val_8 == nullptr) {
                return 1.0f;
            } else {
                const f32 fres_12 = virtualCall<f32>(ptr_val_8, 0xe8u, 300u);
                return fres_12;
            }
        }
    }
}

f32 helper_ai_02d3e730(void* self) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_8 == nullptr) {
        return 0.0f;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0.0f;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0.0f;
            } else {
                const f32 fres_12 = virtualCall<f32>(ptr_val_8, 0xe8u, 247u);
                return fres_12;
            }
        }
    }
}

f32 helper_ai_02d4078c(void* self) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_8 == nullptr) {
        return 0.0f;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 0.0f;
        } else {
            if (ptr_val_8 == nullptr) {
                return 0.0f;
            } else {
                const f32 fres_12 = virtualCall<f32>(ptr_val_8, 0xe8u, 304u);
                return fres_12;
            }
        }
    }
}

f32 helper_ai_02d417dc(void* self) {
    void* ptr_val_8 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_8 = nullptr;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_7 = nullptr;
        if (res_5 == 0u) {
            ptr_val_7 = nullptr;
        } else {
            void* ptr_val_6 = ptr_val_4;
            if (!(ptr_val_4 != nullptr)) {
                ptr_val_6 = nullptr;
            }
            ptr_val_7 = ptr_val_6;
        }
        ptr_val_8 = ptr_val_7;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_8 == nullptr) {
        return 1.0f;
    } else {
        const u32 res_11 = virtualCall<u32>(ptr_val_8, 0xe8u, 0u);
        if (res_11 == 0u) {
            return 1.0f;
        } else {
            if (ptr_val_8 == nullptr) {
                return 1.0f;
            } else {
                const f32 fres_12 = virtualCall<f32>(ptr_val_8, 0xe8u, 230u);
                return fres_12;
            }
        }
    }
}

u32 helper_ai_02527240(void* self) {
    botw::GuestLocal<LocalStorage<0x4cu>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_3 = tmp_1;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 == nullptr) {
                return 0u;
            } else {
                const u32 res_5 = botw::abi::call<u32>(0x0249eb30u, ptr_val_3);
                if (res_5 != 0u) {
                    return 0u;
                } else {
                    fieldAt<gptr<void>>(local_buf.ptr(), 0x0u) =
                        (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x40u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263950u;
                    botw::abi::call<void>(0x030b0fbcu, local_buf.ptr());
                    auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(local_buf.ptr(), 0x0u));
                    const u32 tmp_7 = static_cast<u32>(botw::global_at<u8, 0x10263a00u>());
                    fieldAt<u8>(tmp_6, 0x0u) = static_cast<u8>(tmp_7);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x100d6a60u;
                    const u32 res_8 = botw::abi::call<u32>(0x024a1274u, ptr_val_3, local_buf.ptr());
                    if (res_8 == 0u) {
                        return 0u;
                    } else {
                        const u32 res_9 = botw::abi::call<u32>(0x03072d38u, local_buf.ptr());
                        return res_9;
                    }
                }
            }
        }
    }
}

void helper_ai_0256793c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x027f0e6cu, self, 0u);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0x20u,
                          0x34u, 0x2568d8cu);
    fieldAt<be<u32>>(local_buf.ptr(), 0x68cu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e16f0u;
    const u32 res_1 = botw::abi::call<u32>(0x02b62ba8u);
    botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), res_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100e1708u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(0.0f));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100e16fcu>("\343\201\252\343\201\244\343\201\215"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu)));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 4u;
    const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u16>>(self, 0x31cu)) | 0x10u);
    fieldAt<be<u16>>(self, 0x31cu) = static_cast<u16>(tmp_3);
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0x20u,
                          0x34u, 0x2568e28u, 0u);
    return;
}

u32 helper_ai_025c75e0(void* self, void* param_b, u32 param_c) {
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x8cu)), 0x0u)) == 0u) {
        return 0u;
    } else {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x100ed600u;
            ptr_val_4 = tmp_3;
        }
        if (ptr_val_4 == nullptr) {
            return 0u;
        } else {
            const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
            if (res_5 == 0u) {
                return 0u;
            } else {
                if (ptr_val_4 == nullptr) {
                    return 0u;
                } else {
                    const u32 res_6 = botw::abi::call<u32>(0x025c4a9cu, self, param_b, 3u, param_c);
                    if (res_6 == 0u) {
                        return 0u;
                    } else {
                        const u32 tmp_7 = (static_cast<u32>(fieldAt<u8>(param_b, 0x40u)) | 0x1u);
                        fieldAt<u8>(param_b, 0x40u) = static_cast<u8>(tmp_7);
                        return 1u;
                    }
                }
            }
        }
    }
}

void helper_ai_0266ab80(void* self) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x266f268u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10104d9cu;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_5);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_7;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10104dacu>("TargetPos");
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_10;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10104db8u>("\345\201\234\346\255\242\345\221\275\344\273\244"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x266f304u, 0u);
    return;
}

void helper_ai_0266ac84(void* self) {
    botw::GuestLocal<LocalStorage<0x6a8u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x266f268u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a0u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10104dc8u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_5);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_7;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10104df4u>("TargetPos");
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_10;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x10104dd8u>("\343\203\227\343\203\254\343\202\244\343\203\244\343\203\274\346"
                               "\216\245\350\277\221\345\276\205\346\251\237"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u), 0x20u,
                          0x34u, 0x266f304u, 0u);
    return;
}

u32 helper_ai_026fff38(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011a2a8u;
    }
    void* ptr_val_5 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_5 = nullptr;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_4 = ptr_res_1;
        if (!(res_3 != 0u)) {
            ptr_val_4 = nullptr;
        }
        ptr_val_5 = ptr_val_4;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x1011a2f0u;
    }
    if (ptr_val_5 == nullptr) {
        return 0u;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        if (res_6 == 0u) {
            return 0u;
        } else {
            if (ptr_val_5 != nullptr) {
                return (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0x988u)) ^ 0x1u) == 0u)
                            ? 1u
                            : 0u);
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_02775a0c(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1012a4b0u>("\350\241\235\347\252\201");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (!(res_1 != 0u)) {
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x2776164u);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x28u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012a4c0u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                              local_buf.ptr(), 0xffffffffu);
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012a4b8u;
        botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), param_b,
                              local_buf.ptr(), 0xffffffffu);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1012a4b0u>("\350\241\235\347\252\201"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                              0x34u, 0x2776200u, 0u);
    }
    return;
}

u32 helper_ai_02d397ec(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 327u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d39f20(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 211u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3a024(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 189u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3a7ac(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 283u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3a8b0(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 280u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3a9b4(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 278u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3aab8(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 279u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3d5ac(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 179u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3d6b0(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 180u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3da10(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 193u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3dc30(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 321u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3dd34(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 320u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3e838(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 199u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3e93c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 225u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3ed30(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 204u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3ef30(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 185u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3f130(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 187u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3f330(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 198u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3f548(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 177u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3f748(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 190u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3fb60(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 203u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3fc64(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 192u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3fe64(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 223u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d40064(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 301u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d40360(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 296u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d40688(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 303u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d409d8(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 184u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d40e60(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 186u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d40f64(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 176u);
                return res_10;
            }
        }
    }
}

void helper_ai_024cefd8(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    botw::abi::call<void>(0x024cef4cu, self);
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_4 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
             static_cast<f64>(4503601774854144.0)))) *
        static_cast<f64>(0.5f));
    fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(ftmp_4);
    fieldAt<be<f32>>(self, 0x74u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x24cf464u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100c970cu;
    const u32 res_7 = botw::abi::call<u32>(0x0294e940u, tmp_6);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_7,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100c96fcu>("\343\203\200\343\203\241\343\203\274\343\202\270\345\276\214"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x24cf500u, 0u);
    return;
}

void helper_ai_026464b0(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x02646328u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2646e38u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x100fee64u>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fee4cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fee70u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0u,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100fee54u>("\345\243\201\343\201\253\345\220\221\343\201\213\343\201\206"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2646ed4u, 0u);
    return;
}

void helper_ai_0285546c(void* self) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2855678u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x68u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10146d50u>("Power");
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          local_buf.ptr(), 0xffffffffu,
                          static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x70u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x10146d70u>("TargetDir");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_2,
                          local_buf.ptr(), 0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x6cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10146d60u;
    botw::abi::call<void>(0x030ec860u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          static_cast<u32>(fieldAt<u8>(tmp_3, 0x0u)), local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10146d58u>("\346\212\225\346\223\262"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x2855714u, 0u);
    return;
}

void helper_ai_028802ac(void* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x34u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_9);
    fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_8;
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_5;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_11;
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu));
    const f32 ftmp_18 =
        static_cast<f32>(static_cast<f64>(ftmp_12) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u))));
    const f32 ftmp_19 =
        static_cast<f32>(static_cast<f64>(ftmp_13) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_19);
    const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
    const f32 ftmp_21 =
        static_cast<f32>(static_cast<f64>(ftmp_14) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x8u))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_20;
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_21);
    const u32 tmp_25 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_25;
    const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const f32 ftmp_27 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u)))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_26;
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    if (!(!(static_cast<f64>(ftmp_27) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_37 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))))) *
                        static_cast<f64>(ftmp_27)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_38 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    (-((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                            static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))))) *
                        static_cast<f64>(ftmp_27)) -
                       static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_27)))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_37);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_38);
    }
    const f32 fres_42 = botw::abi::call<f32>(0x04210e90u);
    fieldAt<be<f32>>(self, 0x48u) = static_cast<f32>(fres_42);
    return;
}

u32 helper_ai_028d17d0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u)) == 0u) {
        return 0u;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
            botw::global_at<be<u32>, 0x10487aa0u>() = 0x101592b8u;
            ptr_val_3 = tmp_2;
        }
        if (ptr_val_3 == nullptr) {
            return 0u;
        } else {
            const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
            if (res_4 == 0u) {
                return 0u;
            } else {
                if (ptr_val_3 == nullptr) {
                    return 0u;
                } else {
                    const u32 res_5 =
                        botw::abi::call<u32>(0x024884e8u, ptr_val_3, static_cast<f32>(90.0f));
                    if (res_5 == 0u) {
                        return 0u;
                    } else {
                        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                        fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                        const u32 res_7 = botw::abi::call<u32>(0x02488150u, local_buf.ptr(), tmp_6,
                                                               static_cast<f32>(0.261799395f),
                                                               static_cast<f32>(2.4000001f));
                        if (res_7 == 0u) {
                            return 0u;
                        } else {
                            return 1u;
                        }
                    }
                }
            }
        }
    }
}

u32 helper_ai_029130e4(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10162d38u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_3 = res_2;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u)) {
        val_3 = 0u;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10162d40u;
    const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_16 = 0u;
    if (res_5 == 0u) {
        u32 val_8 = 0u;
        if (!(val_3 == 0u)) {
            const f32 fres_6 = botw::abi::call<f32>(0x02912eb4u, self);
            u32 val_7 = 0u;
            if (!(static_cast<f64>(fres_6) <
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) +
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))))) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_16 = val_8;
    } else {
        const bool flag_9 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_15 = 0u;
        if (flag_9) {
            const f32 fres_10 = botw::abi::call<f32>(0x02912eb4u, self);
            u32 val_11 = 0u;
            if (!(static_cast<f64>(fres_10) <
                  static_cast<f64>(static_cast<f32>(
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) +
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))))) {
                val_11 = 1u;
            }
            val_15 = val_11;
        } else {
            u32 val_14 = 0u;
            if (!(val_3 == 0u)) {
                const f32 fres_12 = botw::abi::call<f32>(0x02912eb4u, self);
                u32 val_13 = 0u;
                if (!(static_cast<f64>(fres_12) <
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) +
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                              rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))))) {
                    val_13 = 1u;
                }
                val_14 = val_13;
            }
            val_15 = val_14;
        }
        val_16 = val_15;
    }
    u32 val_17 = 0u;
    if (!(val_16 == 0u)) {
        val_17 = 1u;
    }
    return val_17;
}

void helper_ai_029886d0(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 res_1 =
        botw::abi::call<u32>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x210u));
        const f32 ftmp_7 =
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x210u))) *
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x210u))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
        const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x220u));
        const f32 ftmp_11 = static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x220u))) *
              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x220u)))) +
             static_cast<f64>(
                 static_cast<f32>(((static_cast<f64>(ftmp_3) * static_cast<f64>(ftmp_3)) +
                                   static_cast<f64>(ftmp_7))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_9);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x220u))) *
                      static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x220u)))) +
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(ftmp_3) * static_cast<f64>(ftmp_3)) +
                          static_cast<f64>(ftmp_7))))))) > static_cast<f64>(0.0f)))) {
            const f32 ftmp_13 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))))) *
                            static_cast<f64>(ftmp_11)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_15 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))))) *
                            static_cast<f64>(ftmp_11)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))) *
                        static_cast<f64>(0.5f))))));
            const f32 ftmp_16 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (-((static_cast<f64>(static_cast<f32>(
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))) *
                                static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))))) *
                            static_cast<f64>(ftmp_11)) -
                           static_cast<f64>(3.0f))))) *
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_11)))) *
                        static_cast<f64>(0.5f))))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_13);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_15);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_16);
        }
        botw::abi::call<void>(0x0344a29cu, res_1, local_buf.ptr());
        botw::abi::call<void>(0x03448b44u, res_1, static_cast<f32>(0.0f));
        botw::abi::call<void>(0x0344ae90u, res_1, 0x10549dd0u);
    }
    botw::abi::call<void>(0x025e8af8u, self);
    return;
}

void helper_ai_02c019bc(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486c40u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x10486c40u>() = 1u;
            botw::global_at<be<u32>, 0x1048e520u>() = 0x101be734u;
            ptr_val_4 = tmp_1;
        }
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101beb5cu;
                botw::abi::call<void>(
                    0x030e9be0u, self,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_val_4) + 0x550u)) + 0x194u),
                    local_buf.ptr());
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101beb70u>("guardianDist");
                botw::abi::call<void>(
                    0x030e9be0u, self,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_val_4) + 0x550u)) + 0x1e0u),
                    local_buf.ptr());
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                    rodataStr<0x101beb4cu>("guardianAngle");
                botw::abi::call<void>(
                    0x030e9be0u, self,
                    (reinterpret_cast<u8*>((reinterpret_cast<u8*>(ptr_val_4) + 0x550u)) + 0x1e4u),
                    local_buf.ptr());
            }
        }
    }
    return;
}

u32 helper_ai_02d3f964(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = botw::abi::call<u32>(
                    0x02de42bcu, static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x1298u)));
                return res_10;
            }
        }
    }
}

void helper_ai_024c5a80(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x024c59fcu, self);
    if (!(ptr_res_1 == nullptr)) {
        const u32 tmp_2 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0xe4u)) | 0x8u);
        fieldAt<be<u32>>(ptr_res_1, 0xe4u) = tmp_2;
    }
    auto* ptr_res_3 =
        botw::abi::call<void*>(0x02b62bc8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    u32 val_8 = 0u;
    if (!(ptr_res_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_res_3, 0x1cu, 6u);
        u32 val_7 = 0u;
        if (!(static_cast<s32>(res_4) != 3)) {
            const u32 res_5 = virtualCall<u32>(ptr_res_3, 0x1cu, 8u, 0u);
            u32 val_6 = 0u;
            if (!(res_5 == 0u)) {
                val_6 = 1u;
            }
            val_7 = val_6;
        }
        val_8 = val_7;
    }
    u32 val_9 = 0x100c8244u;
    if (!(val_8 == 0u)) {
        val_9 = 0x100c824cu;
    }
    const u32 tmp_10 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = val_9;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    botw::abi::call<void>(0x0370ee34u, tmp_10, 0x2fu, local_buf.ptr());
    botw::abi::call<void>(0x025a1f40u, self, param_b);
    return;
}

void helper_ai_024cd764(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100c9174u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                virtualCall<void>(ptr_val_4, 0xe8u, 174u, 0x10549dd0u, 0u, 0u, 0u, 0u);
                virtualCall<void>(ptr_val_4, 0xe8u, 198u);
            }
        }
    }
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x328u)) ==
          0u)) {
        const u32 res_6 = botw::abi::call<u32>(
            0x03125ad0u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x328u)),
            rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        botw::abi::call<void>(0x02b38c44u, (reinterpret_cast<u8*>(self) + 0xc8u), res_6);
    }
    botw::abi::call<void>(0x024ccde0u, self, 1u);
    return;
}

u32 helper_ai_024fcd04(void* self, void* param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104865b4u>()) != 0u)) {
        botw::global_at<be<u32>, 0x104865b4u>() = 1u;
        botw::global_at<be<u32>, 0x10486c48u>() = 0x100d01b4u;
    }
    if (param_b == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(param_b, 0x0u, 0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (param_b == nullptr) {
                return 0u;
            } else {
                const u32 res_4 =
                    botw::abi::call<u32>(0x0378db34u, (reinterpret_cast<u8*>(param_b) + 0x4u));
                if (res_4 == 0u) {
                    return 0u;
                } else {
                    const u32 res_5 = botw::abi::call<u32>(0x02b88848u, self, param_b);
                    if (res_5 != 0u) {
                        return 1u;
                    } else {
                        const u32 res_6 = botw::abi::call<u32>(
                            0x0339488cu, (reinterpret_cast<u8*>(param_b) + 0x4u), 0x9d19a4c4u);
                        if (res_6 == 0u) {
                            return 0u;
                        } else {
                            if (((static_cast<u32>(fieldAt<u8>(self, 0x18u)) >> 4u) & 0x1u) != 0u) {
                                return 0u;
                            } else {
                                if (((static_cast<u32>(fieldAt<u8>(self, 0x18u)) >> 1u) & 0x1u) !=
                                    0u) {
                                    return 0u;
                                } else {
                                    return 1u;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

u32 helper_ai_02527344(void* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_4 = tmp_2;
    }
    if (ptr_val_4 == nullptr) {
        return (0u & 0xffu);
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (res_5 != 0u) {
            if (ptr_val_4 == nullptr) {
                u32 val_8 = 0u;
                if (!(ptr_val_4 == nullptr)) {
                    const u32 res_6 = botw::abi::call<u32>(0x02527240u, self);
                    u32 val_7 = 0u;
                    if (!(static_cast<s32>(res_6) > 0)) {
                        val_7 = 1u;
                    }
                    val_8 = val_7;
                }
                return (val_8 & 0xffu);
            } else {
                const u32 res_9 = botw::abi::call<u32>(0x024a1208u, ptr_val_4);
                if (res_9 == 0u) {
                    u32 val_12 = 0u;
                    if (!(ptr_val_4 == nullptr)) {
                        const u32 res_10 = botw::abi::call<u32>(0x02527240u, self);
                        u32 val_11 = 0u;
                        if (!(static_cast<s32>(res_10) > 0)) {
                            val_11 = 1u;
                        }
                        val_12 = val_11;
                    }
                    return (val_12 & 0xffu);
                } else {
                    return 0u;
                }
            }
        } else {
            return (0u & 0xffu);
        }
    }
}

void helper_ai_02592dbc(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
              rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u))) < static_cast<f64>(0.0f))) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_5 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_7;
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_13;
        auto* ptr_res_14 = botw::abi::call<void*>(0x0294e940u, tmp_1);
        f32 fval_15 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                ptr_res_14, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_15 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_14, 0x8u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_14, 0x8u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(ptr_res_14, 0x8u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_14, 0x8u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        if (!(!(static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(fval_15) *
                    static_cast<f64>(static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                             static_cast<f64>(static_cast<f32>(
                                 static_cast<f64>(
                                     static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                 static_cast<f64>(static_cast<f32>(
                                     fieldAt<be<f32>>(ptr_res_14, 0x8u)))))))))))) >
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x64u)), 0x0u)))))) {
            const u32 tmp_17 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) & 0xfffffff7u);
            fieldAt<be<u32>>(self, 0x7cu) = tmp_17;
        }
    }
    return;
}

void helper_ai_02606cf8(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_5;
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_9);
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_8;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_11;
    const f32 ftmp_16 =
        static_cast<f32>(static_cast<f64>(ftmp_12) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))));
    const f32 ftmp_17 =
        static_cast<f32>(static_cast<f64>(ftmp_13) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_16);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_22 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))));
    const f32 ftmp_24 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_24);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(0.0f);
    f32 fval_32 = ftmp_18;
    f32 fval_33 = 0.0f;
    f32 fval_34 = ftmp_24;
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                  static_cast<f64>(ftmp_22)))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_26 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                         static_cast<f64>(ftmp_22))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                         static_cast<f64>(ftmp_22))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                           static_cast<f64>(ftmp_22))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                    static_cast<f64>(ftmp_22))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_27 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                         static_cast<f64>(ftmp_22))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                         static_cast<f64>(ftmp_22))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                           static_cast<f64>(ftmp_22))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                    static_cast<f64>(ftmp_22))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_30 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_26);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_27);
        fval_32 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
        fval_33 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
        fval_34 = static_cast<f32>(
            static_cast<f64>(ftmp_30) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                         static_cast<f64>(ftmp_22))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                         static_cast<f64>(ftmp_22))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                           static_cast<f64>(ftmp_22))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_18) * static_cast<f64>(ftmp_18)) +
                                    static_cast<f64>(ftmp_22))))))) *
                    static_cast<f64>(0.5f))))));
    }
    fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(fval_33);
    fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(fval_34);
    fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(fval_32);
    return;
}

f32 helper_ai_02613198(void* self, void* param_b, void* param_c, void* param_d) {
    const f32 ftmp_1 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u));
    const f32 ftmp_3 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0xcu))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0xcu))));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u));
    const f32 ftmp_7 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    const f32 ftmp_9 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))) +
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u));
    const f32 ftmp_13 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))) +
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(1.0f) -
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))) +
                        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))))) *
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))))))) -
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))) +
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))))) *
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))))))));
    const f32 ftmp_19 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))) +
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
    const f32 ftmp_21 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))) +
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x4u))));
    const f32 ftmp_23 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))) +
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x0u))))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
    const f32 ftmp_25 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0xcu))) +
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0xcu))))) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_c, 0x8u))));
    fieldAt<be<f32>>(self, 0x0u) = static_cast<f32>(ftmp_17);
    const f32 ftmp_27 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) - static_cast<f64>(ftmp_25))));
    fieldAt<be<f32>>(self, 0x4u) = static_cast<f32>(ftmp_27);
    const f32 ftmp_29 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_23) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_3) *
                                                               static_cast<f64>(ftmp_1))))));
    fieldAt<be<f32>>(self, 0x8u) = static_cast<f32>(ftmp_29);
    const f32 ftmp_33 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_21) + static_cast<f64>(ftmp_25))));
    fieldAt<be<f32>>(self, 0x10u) = static_cast<f32>(ftmp_33);
    const f32 ftmp_35 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_5)) - static_cast<f64>(1.0f))))) -
            static_cast<f64>(ftmp_19))));
    fieldAt<be<f32>>(self, 0x14u) = static_cast<f32>(ftmp_35);
    const f32 ftmp_37 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) *
                                                               static_cast<f64>(ftmp_11))) -
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_3) *
                                                               static_cast<f64>(ftmp_5))))));
    fieldAt<be<f32>>(self, 0x18u) = static_cast<f32>(ftmp_37);
    const f32 ftmp_39 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x0u))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(ftmp_23) -
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_3) *
                                                               static_cast<f64>(ftmp_1))))));
    fieldAt<be<f32>>(self, 0x20u) = static_cast<f32>(ftmp_39);
    const f32 ftmp_41 =
        static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x4u))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_7) *
                                                               static_cast<f64>(ftmp_11))) +
                             static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_3) *
                                                               static_cast<f64>(ftmp_5))))));
    fieldAt<be<f32>>(self, 0x24u) = static_cast<f32>(ftmp_41);
    const f32 ftmp_43 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(param_b, 0x8u))) *
        static_cast<f64>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>((-(
                (static_cast<f64>(ftmp_9) * static_cast<f64>(ftmp_5)) - static_cast<f64>(1.0f))))) -
            static_cast<f64>(ftmp_13))));
    fieldAt<be<f32>>(self, 0x28u) = static_cast<f32>(ftmp_43);
    const f32 ftmp_45 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x0u));
    fieldAt<be<f32>>(self, 0xcu) = static_cast<f32>(ftmp_45);
    const f32 ftmp_47 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x4u));
    fieldAt<be<f32>>(self, 0x1cu) = static_cast<f32>(ftmp_47);
    const f32 ftmp_49 = static_cast<f32>(fieldAt<be<f32>>(param_d, 0x8u));
    fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_49);
    return ftmp_19;
}

u32 helper_ai_0270003c(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011a2a8u;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_5 = ptr_res_1;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x1011a2f0u;
    }
    if (ptr_val_6 == nullptr) {
        return 0u;
    } else {
        const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u);
        if (res_7 == 0u) {
            return 0u;
        } else {
            if (ptr_val_6 != nullptr) {
                return ((static_cast<u32>(fieldAt<be<u16>>(ptr_val_6, 0xa14u)) >> 12u) & 0x1u);
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_027654d8(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0294e940u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(ptr_res_1, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_5;
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_6);
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x214u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_9);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(tmp_4, 0x224u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_8;
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_15;
    fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_16;
    const f32 ftmp_17 = static_cast<f32>(
        static_cast<f64>(ftmp_11) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(ftmp_12) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))));
    const f32 ftmp_23 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_17);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_18);
    const f32 ftmp_25 = static_cast<f32>((
        (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
        static_cast<f64>(static_cast<f32>(static_cast<f64>(ftmp_23) * static_cast<f64>(ftmp_23)))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_23);
    f32 fval_30 = 0.0f;
    if (!(!(static_cast<f64>(static_cast<f32>(
                ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                  static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
                 static_cast<f64>(
                     static_cast<f32>(static_cast<f64>(ftmp_23) * static_cast<f64>(ftmp_23)))))) >
            static_cast<f64>(0.0f)))) {
        fval_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (-((static_cast<f64>(static_cast<f32>(
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                        static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))))) *
                    static_cast<f64>(ftmp_25)) -
                   static_cast<f64>(3.0f))))) *
            static_cast<f64>(
                static_cast<f32>(static_cast<f64>((1.0 / std::sqrt(static_cast<f64>(ftmp_25)))) *
                                 static_cast<f64>(0.5f))));
    }
    if (!(!(static_cast<f64>(
                static_cast<f32>(static_cast<f64>(fval_30) * static_cast<f64>(ftmp_25))) >
            static_cast<f64>(static_cast<f32>(
                fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0xbcu)), 0x0u)))))) {
        botw::abi::call<void>(0x02595210u, self);
    }
    return;
}

u32 helper_ai_02779d98(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048a244u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048a244u>() = 1u;
        botw::global_at<be<u32>, 0x1048ccfcu>() = 0x1012a6c8u;
    }
    if (param_b != 0x1048ccfcu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048a240u>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048a240u>() = 1u;
            botw::global_at<be<u32>, 0x1048b98cu>() = 0x1012a6b8u;
        }
        u32 val_5 = 0u;
        if (param_b != 0x1048b98cu) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
                botw::global_at<be<u32>, 0x10486e88u>() = 0x1012a640u;
            }
            u32 val_4 = 0u;
            if (param_b != 0x10486e88u) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                    botw::global_at<be<u32>, 0x10486d38u>() = 0x1012a630u;
                }
                val_4 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                          (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                         0xffu);
            } else {
                val_4 = 1u;
            }
            val_5 = val_4;
        } else {
            val_5 = 1u;
        }
        return (val_5 & 0xffu);
    } else {
        return 1u;
    }
}

void helper_ai_02825bc4(void* self) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486fbcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x4cu)), 0x0u));
        botw::global_at<be<u32>, 0x10486fbcu>() = 1u;
        botw::global_at<be<u32>, 0x1048712cu>() = 0x1013f680u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0x0u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
                fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
                botw::abi::call<void>(0x02b481a0u, ptr_val_3, 1u, local_buf.ptr());
                if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u)) == 0u)) {
                    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
                    botw::abi::call<void>(0x02b39438u, (reinterpret_cast<u8*>(self) + 0x530u));
                    const u32 res_6 = botw::abi::call<u32>(0x030e0414u, local_buf.ptr());
                    botw::abi::call<void>(0x02b38984u, (reinterpret_cast<u8*>(self) + 0x530u),
                                          res_6, 1u);
                }
                botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            }
        }
    }
    return;
}

u32 helper_ai_0284b35c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048d610u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048d610u>() = 1u;
        botw::global_at<be<u32>, 0x1048d614u>() = 0x10144b6cu;
    }
    if (param_b != 0x1048d614u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048a240u>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048a240u>() = 1u;
            botw::global_at<be<u32>, 0x1048b98cu>() = 0x10144b5cu;
        }
        u32 val_5 = 0u;
        if (param_b != 0x1048b98cu) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
                botw::global_at<be<u32>, 0x10486e88u>() = 0x10144b4cu;
            }
            u32 val_4 = 0u;
            if (param_b != 0x10486e88u) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                    botw::global_at<be<u32>, 0x10486d38u>() = 0x10144b3cu;
                }
                val_4 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                          (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                         0xffu);
            } else {
                val_4 = 1u;
            }
            val_5 = val_4;
        } else {
            val_5 = 1u;
        }
        return (val_5 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_029213b8(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b4e8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b4e8u>() = 1u;
        botw::global_at<be<u32>, 0x1048b4ecu>() = 0x1016606cu;
    }
    if (param_b != 0x1048b4ecu) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b4e0u>()) != 0u)) {
            botw::global_at<be<u32>, 0x1048b4e0u>() = 1u;
            botw::global_at<be<u32>, 0x1048b4e4u>() = 0x1016605cu;
        }
        u32 val_5 = 0u;
        if (param_b != 0x1048b4e4u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
                botw::global_at<be<u32>, 0x10486e88u>() = 0x1016604cu;
            }
            u32 val_4 = 0u;
            if (param_b != 0x10486e88u) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                    botw::global_at<be<u32>, 0x10486d38u>() = 0x1016603cu;
                }
                val_4 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                          (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                         0xffu);
            } else {
                val_4 = 1u;
            }
            val_5 = val_4;
        } else {
            val_5 = 1u;
        }
        return (val_5 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0295be14(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048b200u>()) != 0u)) {
        botw::global_at<be<u32>, 0x1048b200u>() = 1u;
        botw::global_at<be<u32>, 0x1048cf40u>() = 0x1016d9f4u;
    }
    if (param_b != 0x1048cf40u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104892c8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x104892c8u>() = 1u;
            botw::global_at<be<u32>, 0x1048b1fcu>() = 0x1016d9e4u;
        }
        u32 val_5 = 0u;
        if (param_b != 0x1048b1fcu) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
                botw::global_at<be<u32>, 0x10486e88u>() = 0x1016d9d4u;
            }
            u32 val_4 = 0u;
            if (param_b != 0x10486e88u) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                    botw::global_at<be<u32>, 0x10486d38u>() = 0x1016d9c4u;
                }
                val_4 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                          (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                         0xffu);
            } else {
                val_4 = 1u;
            }
            val_5 = val_4;
        } else {
            val_5 = 1u;
        }
        return (val_5 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_0295dbe4(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)),
                                                           0x0u))) == static_cast<f64>(-1.0f)) {
        return 0u;
    } else {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_5 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_5);
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_8);
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_11);
        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_10;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_7;
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_13;
        auto* ptr_res_14 = botw::abi::call<void*>(0x02b62a40u);
        f32 fval_15 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                ptr_res_14, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_15 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_14, 0x8u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_14, 0x8u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(ptr_res_14, 0x8u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_14, 0x8u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_15) *
                  static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x0u)))))) +
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x8u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_14, 0x8u)))))))))))) <
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_02bfbe8c(u32 self, u32 param_b) {
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1049016cu>()) != 0u)) {
        botw::global_at<be<u32>, 0x1049016cu>() = 1u;
        botw::global_at<be<u32>, 0x10490644u>() = 0x101bd8a8u;
    }
    if (param_b != 0x10490644u) {
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10490160u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10490160u>() = 1u;
            botw::global_at<be<u32>, 0x10490638u>() = 0x101bd898u;
        }
        u32 val_5 = 0u;
        if (param_b != 0x10490638u) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485ed8u>() = 1u;
                botw::global_at<be<u32>, 0x10486e88u>() = 0x101bd888u;
            }
            u32 val_4 = 0u;
            if (param_b != 0x10486e88u) {
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ed0u>()) != 0u)) {
                    botw::global_at<be<u32>, 0x10485ed0u>() = 1u;
                    botw::global_at<be<u32>, 0x10486d38u>() = 0x101bd878u;
                }
                val_4 = (((static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) << 27u) |
                          (static_cast<u32>(std::countl_zero((param_b ^ 0x10486d38u))) >> 5u)) &
                         0xffu);
            } else {
                val_4 = 1u;
            }
            val_5 = val_4;
        } else {
            val_5 = 1u;
        }
        return (val_5 & 0xffu);
    } else {
        return 1u;
    }
}

u32 helper_ai_02d38f88(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                botw::abi::call<void>(0x02d37e38u, ptr_val_7);
                return 1u;
            }
        }
    }
}

u32 helper_ai_02d398f0(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return (static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 31u);
            }
        }
    }
}

u32 helper_ai_02d399ec(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8dcu)) >> 21u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d39ae8(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8dcu)) >> 22u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d39be4(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8dcu)) >> 23u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d39ce0(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 23u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3a128(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 19u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3a31c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x844u)) >> 19u) & 0x1u);
            }
        }
    }
}

f32 helper_ai_02d3abbc(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0.0f;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0.0f;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0.0f;
            } else {
                const f32 fres_10 = botw::abi::call<f32>(0x02d38844u, ptr_val_7);
                return fres_10;
            }
        }
    }
}

u32 helper_ai_02d3ce78(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 1u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 8u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3cf74(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e4u)) >> 15u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3d070(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x848u)) >> 5u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3d16c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e4u)) >> 16u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3df54(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 25u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3e050(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8dcu)) >> 24u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3e14c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x840u)) >> 5u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3e248(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x840u)) >> 6u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3e634(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8dcu)) >> 25u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3eb38(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 1u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1u;
            } else {
                return (static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8dcu)) >> 31u);
            }
        }
    }
}

u32 helper_ai_02d3ec34(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return (static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3ee34(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 1u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 1u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 1u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 12u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3f034(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e0u)) >> 17u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3f234(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x844u)) >> 3u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3f64c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e4u)) >> 2u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3fa64(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8dcu)) >> 13u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3fd68(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x840u)) >> 21u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d3ff68(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x840u)) >> 17u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d40168(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x844u)) >> 26u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d40264(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x83cu)) >> 14u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d4058c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e4u)) >> 30u) & 0x1u);
            }
        }
    }
}

u32 helper_ai_02d40d64(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_10 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_10 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x8e4u)) >> 1u) & 0x1u);
            }
        }
    }
}

f32 helper_ai_02d418e4(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0.0f;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0.0f;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0.0f;
            } else {
                return static_cast<f32>(fieldAt<be<f32>>(ptr_val_7, 0xa10u));
            }
        }
    }
}

void helper_ai_03272260(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)) == 0u) {
        fieldAt<be<u32>>(self, 0x28u) = (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
        return;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 2) {
            if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 1) {
                fieldAt<be<u32>>(self, 0x28u) =
                    (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                return;
            } else {
                const u32 res_3 = botw::abi::call<u32>(0x032721e8u, self);
                fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_3;
                fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_3;
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) ==
                    4) {
                    fieldAt<be<u32>>(self, 0x28u) =
                        (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                    return;
                } else {
                    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_5;
                    if (tmp_6 == static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u))) {
                        fieldAt<be<u32>>(self, 0x28u) =
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                        return;
                    } else {
                        const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                        fieldAt<be<u32>>(self, 0x28u) = 0u;
                        fieldAt<be<u32>>(self, 0x24u) = tmp_9;
                        fieldAt<be<u32>>(self, 0x20u) = tmp_5;
                        return;
                    }
                }
            }
        } else {
            const u32 res_10 = botw::abi::call<u32>(0x03271e44u, self);
            if (static_cast<s32>(res_10) != 3) {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) == 2) {
                    const u32 res_11 = botw::abi::call<u32>(0x032721e8u, self);
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_11;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_11;
                    if (static_cast<s32>(
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) == 4) {
                        fieldAt<be<u32>>(self, 0x28u) =
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                        return;
                    } else {
                        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                        const u32 tmp_14 =
                            static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_13;
                        if (tmp_14 == static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u))) {
                            fieldAt<be<u32>>(self, 0x28u) =
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                            return;
                        } else {
                            const u32 tmp_17 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                            fieldAt<be<u32>>(self, 0x28u) = 0u;
                            fieldAt<be<u32>>(self, 0x24u) = tmp_17;
                            fieldAt<be<u32>>(self, 0x20u) = tmp_13;
                            return;
                        }
                    }
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x24u))) != 1) {
                        fieldAt<be<u32>>(self, 0x28u) =
                            (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                        return;
                    } else {
                        const u32 res_19 = botw::abi::call<u32>(0x032721e8u, self);
                        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = res_19;
                        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_19;
                        if (static_cast<s32>(
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) == 4) {
                            fieldAt<be<u32>>(self, 0x28u) =
                                (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                            return;
                        } else {
                            const u32 tmp_21 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                            const u32 tmp_22 =
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_21;
                            if (tmp_22 ==
                                static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u))) {
                                fieldAt<be<u32>>(self, 0x28u) =
                                    (static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)) + 0x1u);
                                return;
                            } else {
                                const u32 tmp_25 =
                                    static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
                                fieldAt<be<u32>>(self, 0x28u) = 0u;
                                fieldAt<be<u32>>(self, 0x24u) = tmp_25;
                                fieldAt<be<u32>>(self, 0x20u) = tmp_21;
                                return;
                            }
                        }
                    }
                }
            } else {
                const u32 tmp_26 = static_cast<u32>(fieldAt<be<u32>>(self, 0x24u));
                fieldAt<be<u32>>(self, 0x28u) = 0u;
                fieldAt<be<u32>>(self, 0x20u) = tmp_26;
                fieldAt<be<u32>>(self, 0x24u) = 3u;
                return;
            }
        }
    }
}

u32 helper_ai_0254cb10(void* self, void* param_b) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) != nullptr) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x101b175cu>("");
        if (static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x1c8u)) == 0u) {
            botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
            return 0u;
        } else {
            void* ptr_val_5 = nullptr;
            if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                      rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_2) + 0x1c8u), 0x0u)),
                      0x0u))) <= 0)) {
                auto* ptr_res_4 = botw::abi::call<void*>(
                    0x03178318u,
                    rawPtr(fieldAt<gptr<void>>((reinterpret_cast<u8*>(tmp_2) + 0x1c8u), 0x0u)), 0u);
                ptr_val_5 = ptr_res_4;
            }
            if (ptr_val_5 != nullptr) {
                const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_5, 0x7cu));
                fieldAt<be<f32>>(param_b, 0x0u) = static_cast<f32>(ftmp_6);
                const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_5, 0x80u));
                fieldAt<be<f32>>(param_b, 0x4u) = static_cast<f32>(ftmp_8);
                const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(ptr_val_5, 0x84u));
                fieldAt<be<f32>>(param_b, 0x8u) = static_cast<f32>(ftmp_10);
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 1u;
            } else {
                botw::abi::call<void>(0x03180688u, local_buf.ptr(), 0u);
                return 0u;
            }
        }
    } else {
        return 0u;
    }
}

void helper_ai_02564d04(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_2);
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_5);
    const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_8);
    const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_7;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_4;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_10;
    auto* ptr_res_11 = botw::abi::call<void*>(0x0294e940u, tmp_1);
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    const f32 ftmp_18 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))));
    const f32 ftmp_19 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) -
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x4u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_19);
    const f32 ftmp_22 =
        static_cast<f32>(static_cast<f64>(ftmp_16) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))));
    const f32 ftmp_28 = static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u)))) +
         static_cast<f64>(static_cast<f32>(
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u)))))));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_22);
    if (!(!(static_cast<f64>(
                static_cast<f32>(((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                  static_cast<f64>(ftmp_28)))) > static_cast<f64>(0.0f)))) {
        const f32 ftmp_30 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(ftmp_28))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(ftmp_28))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                           static_cast<f64>(ftmp_28))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                    static_cast<f64>(ftmp_28))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_34 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(ftmp_28))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(ftmp_28))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                           static_cast<f64>(ftmp_28))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                    static_cast<f64>(ftmp_28))))))) *
                    static_cast<f64>(0.5f))))));
        const f32 ftmp_35 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(ftmp_28))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                         static_cast<f64>(ftmp_28))))))))) *
                     static_cast<f64>(
                         static_cast<f32>(((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                           static_cast<f64>(ftmp_28))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(ftmp_22) * static_cast<f64>(ftmp_22)) +
                                    static_cast<f64>(ftmp_28))))))) *
                    static_cast<f64>(0.5f))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_30);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_34);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_35);
    }
    botw::abi::call<void>(0x02b6882cu, tmp_1, local_buf.ptr(), 0u, 0u, 0u, static_cast<f32>(3.0f));
    return;
}

u32 helper_ai_02571724(void* self, u32 param_b, u32 param_c, u32 param_d) {
    void* ptr_val_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e2c70u;
        ptr_val_2 = tmp_1;
    }
    if (ptr_val_2 == nullptr) {
        return 0u;
    } else {
        const u32 res_3 = virtualCall<u32>(ptr_val_2, 0xe8u, 0u);
        if (res_3 == 0u) {
            return 0u;
        } else {
            if (ptr_val_2 == nullptr) {
                return 0u;
            } else {
                if ((static_cast<u32>(fieldAt<be<u32>>(ptr_val_2, 0x1804u)) &
                     ((param_b & 0x20u) ? 0u : (0x8000u << (param_b & 0x1fu)))) != 0u) {
                    return 0u;
                } else {
                    botw::abi::call<void>(0x020138ecu, ptr_val_2, param_b, param_c, param_d);
                    return 1u;
                }
            }
        }
    }
}

u32 helper_ai_025ed9ac(void* self, u32 param_b) {
    u32 val_7 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, param_b, 0u);
        val_7 = 0u;
    } else {
        const u32 res_1 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)));
        u32 val_6 = 0u;
        if (!(ptr_res_2 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x100f1888u;
            }
            const u32 res_3 = virtualCall<u32>(ptr_res_2, 0xe8u, 0u);
            void* ptr_val_4 = ptr_res_2;
            if (!(res_3 != 0u)) {
                ptr_val_4 = nullptr;
            }
            const u32 res_5 = botw::abi::call<u32>(0x031f9dc0u, param_b, ptr_val_4);
            val_6 = res_5;
        }
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x030bb69cu, res_1);
        }
        val_7 = val_6;
    }
    return val_7;
}

void helper_ai_026917b4(void* self, void* param_b, u32 param_c) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(rawPtr(fieldAt<gptr<void>>(self, 0x0u)) == nullptr)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486330u>()) != 0u)) {
                auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
                botw::global_at<be<u32>, 0x10486330u>() = 1u;
                botw::global_at<be<u32>, 0x10486334u>() = 0x1010ab14u;
                ptr_val_3 = tmp_1;
            }
            const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
            if (!(res_5 == 0u)) {
                if (!(ptr_val_3 == nullptr)) {
                    virtualCall<void>(param_b, 0x4u, 2u);
                    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(param_b, 0x0u));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_6;
                    botw::abi::call<void>(0x0370dcf8u);
                }
            }
        }
    }
    return;
}

void helper_ai_026d5ce0(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x026d6690u, self);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 38u);
    if (res_2 == 0u) {
        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) !=
            static_cast<u32>(fieldAt<be<u32>>(self, 0x60u))) {
            const u32 tmp_3 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)) -
                               static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)));
            const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu));
            const u32 res_5 = botw::abi::call<u32>(
                0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
                ((static_cast<u32>((static_cast<u64>(res_5) * static_cast<u64>(tmp_3)) >> 32) +
                  tmp_4) ^
                 0x80000000u);
            const f32 ftmp_8 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(ftmp_8);
        } else {
            const u32 tmp_10 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) ^ 0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_10;
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
            const f32 ftmp_14 = static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)));
            fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(ftmp_14);
        }
        botw::abi::call<void>(0x026d6b58u, self);
    } else {
        botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x58u),
                              static_cast<f32>(-1.0f));
        botw::abi::call<void>(0x026d6b58u, self);
    }
    return;
}

void helper_ai_026e1dcc(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x2a8u)), 0x0u)) == 0u) {
        botw::abi::call<void>(0x025c76e4u, self);
        return;
    } else {
        if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x390u)),
                0xacu))) == 5) {
            botw::abi::call<void>(0x025c76e4u, self);
            return;
        } else {
            auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            const f32 ftmp_3 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
            fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_3);
            const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_5);
            const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(0.0f);
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(5.0f);
            const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu));
            const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u));
            const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_7);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_11) + static_cast<f64>(ftmp_9)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_12) + static_cast<f64>(ftmp_10)));
            const u32 res_13 = botw::abi::call<u32>(
                0x02b67a70u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), local_buf.ptr(), 0u,
                tmp_2, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), 0u, 0u);
            if (res_13 == 0u) {
                botw::abi::call<void>(0x025c76e4u, self);
                return;
            } else {
                const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                fieldAt<u8>(self, 0x2f8u) = static_cast<u8>(1u);
                fieldAt<be<f32>>(self, 0x2e4u) = static_cast<f32>(ftmp_16);
                const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                fieldAt<be<f32>>(self, 0x2e0u) = static_cast<f32>(ftmp_14);
                fieldAt<be<f32>>(self, 0x2e8u) = static_cast<f32>(ftmp_18);
                botw::abi::call<void>(0x026e164cu);
                return;
            }
        }
    }
}

u32 helper_ai_026fd0fc(void* self) {
    auto* ptr_res_1 =
        botw::abi::call<void*>(0x0378af6cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011a2a8u;
    }
    void* ptr_val_6 = nullptr;
    if (ptr_res_1 == nullptr) {
        ptr_val_6 = nullptr;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_res_1, 0xe8u, 0u);
        void* ptr_val_5 = ptr_res_1;
        if (!(res_4 != 0u)) {
            ptr_val_5 = nullptr;
        }
        ptr_val_6 = ptr_val_5;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x1011a2f0u;
    }
    if (ptr_val_6 == nullptr) {
        return 1u;
    } else {
        const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u);
        if (res_7 == 0u) {
            return 1u;
        } else {
            if (ptr_val_6 != nullptr) {
                return static_cast<u32>(fieldAt<be<u32>>(ptr_val_6, 0x954u));
            } else {
                return 1u;
            }
        }
    }
}

u32 helper_ai_0271149c(void* self, u32 param_b) {
    u32 val_7 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, param_b, 0u);
        val_7 = 0u;
    } else {
        const u32 res_1 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)));
        u32 val_6 = 0u;
        if (!(ptr_res_2 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x1011adb8u;
            }
            const u32 res_3 = virtualCall<u32>(ptr_res_2, 0xe8u, 0u);
            void* ptr_val_4 = ptr_res_2;
            if (!(res_3 != 0u)) {
                ptr_val_4 = nullptr;
            }
            const u32 res_5 = botw::abi::call<u32>(0x031f9dc0u, param_b, ptr_val_4);
            val_6 = res_5;
        }
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x030bb69cu, res_1);
        }
        val_7 = val_6;
    }
    return val_7;
}

u32 helper_ai_0274ac6c(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10123640u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_24 = 0u;
    if (res_1 != 0u) {
        const u32 tmp_3 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = (tmp_3 ^ 0x80000000u);
        u32 val_10 = 1u;
        if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8cu))) <
                static_cast<f64>(static_cast<f32>(
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                     static_cast<f64>(4503601774854144.0))))))) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x10123650u>("\345\270\260\351\202\204");
            const u32 res_8 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_9 = 1u;
            if (!(res_8 != 0u)) {
                val_9 = 0u;
            }
            val_10 = val_9;
        }
        val_24 = val_10;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
            rodataStr<0x10123648u>("\350\255\246\346\210\222");
        const u32 res_11 = botw::abi::call<u32>(0x037b82e8u, self,
                                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
        u32 val_23 = 0u;
        if (res_11 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                rodataStr<0x10123650u>("\345\270\260\351\202\204");
            const u32 res_12 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
            u32 val_13 = 1u;
            if (!(res_12 != 0u)) {
                val_13 = 0u;
            }
            val_23 = val_13;
        } else {
            const u32 tmp_15 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x58u)), 0x0u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = 0x43300000u;
            fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = (tmp_15 ^ 0x80000000u);
            u32 val_22 = 1u;
            if (!(!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x8cu))) <
                    static_cast<f64>(
                        static_cast<f32>((static_cast<f64>(static_cast<f64>(
                                              fieldAt<be<f64>>(local_buf.ptr(), 0x18u))) -
                                          static_cast<f64>(4503601774854144.0))))))) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                    rodataStr<0x10123650u>("\345\270\260\351\202\204");
                const u32 res_20 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                u32 val_21 = 1u;
                if (!(res_20 != 0u)) {
                    val_21 = 0u;
                }
                val_22 = val_21;
            }
            val_23 = val_22;
        }
        val_24 = val_23;
    }
    return (val_24 & 0xffu);
}

u32 helper_ai_027bf4c0(void* self, u32 param_b) {
    u32 val_7 = 0u;
    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(self, 0x4u))) == -1) {
        botw::abi::call<void>(0x031f9dc0u, param_b, 0u);
        val_7 = 0u;
    } else {
        const u32 res_1 =
            botw::abi::call<u32>(0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
        auto* ptr_res_2 =
            botw::abi::call<void*>(0x0378d8dcu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                   static_cast<u32>(fieldAt<be<u32>>(self, 0x4u)));
        u32 val_6 = 0u;
        if (!(ptr_res_2 == nullptr)) {
            if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                botw::global_at<be<u32>, 0x10485cdcu>() = 0x10130d3cu;
            }
            const u32 res_3 = virtualCall<u32>(ptr_res_2, 0xe8u, 0u);
            void* ptr_val_4 = ptr_res_2;
            if (!(res_3 != 0u)) {
                ptr_val_4 = nullptr;
            }
            const u32 res_5 = botw::abi::call<u32>(0x031f9dc0u, param_b, ptr_val_4);
            val_6 = res_5;
        }
        if (!(res_1 == 0u)) {
            botw::abi::call<void>(0x030bb69cu, res_1);
        }
        val_7 = val_6;
    }
    return val_7;
}

u32 helper_ai_02888318(void* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x30u))) >
        static_cast<f64>(1.1920929e-07f)) {
        return 0u;
    } else {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const f32 ftmp_2 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
        const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
        const u32 tmp_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
        const u32 tmp_10 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_7;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_4;
        fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_10;
        auto* ptr_res_11 = botw::abi::call<void*>(0x02b62a40u);
        f32 fval_12 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>((
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                ptr_res_11, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_12 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_11, 0x8u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_11, 0x8u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                  static_cast<f64>(static_cast<f32>(
                                      fieldAt<be<f32>>(ptr_res_11, 0x8u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_11, 0x8u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_12) *
                  static_cast<f64>(static_cast<f32>(
                      ((static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u))))) *
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xcu))) -
                            static_cast<f64>(
                                static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x0u)))))) +
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x14u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_11, 0x8u)))))))))))) >
              static_cast<f64>(static_cast<f32>(
                  fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u))))) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_029094a4(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x101611c0u;
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_5 = 0u;
    if (!(res_2 == 0u)) {
        const f32 fres_3 = virtualCall<f32>(tmp_1, 0xe8u, 138u);
        u32 val_4 = 0u;
        if (!(!(static_cast<f64>(fres_3) < static_cast<f64>(1.0f)))) {
            val_4 = 1u;
        }
        val_5 = val_4;
    }
    if (val_5 == 0u) {
        u32 val_9 = 0u;
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x190u)) == 0u)) {
            auto* ptr_res_6 =
                virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 86u);
            u32 val_8 = 0u;
            if (ptr_res_6 == nullptr) {
                val_8 = 1u;
            } else {
                u32 val_7 = 0u;
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0x0u))) <= 0)) {
                    val_7 = 1u;
                }
                val_8 = val_7;
            }
            val_9 = val_8;
        }
        return (val_9 & 0xffu);
    } else {
        return 0u;
    }
}

u32 helper_ai_02d3a224(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = botw::abi::call<u32>(0x02d33190u);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3b340(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                const u32 res_10 = botw::abi::call<u32>(0x02d32f64u, ptr_val_7);
                return res_10;
            }
        }
    }
}

u32 helper_ai_02d3e53c(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return static_cast<u32>(fieldAt<be<u32>>(ptr_val_7, 0x908u));
            }
        }
    }
}

u32 helper_ai_02d3ea40(void* self) {
    void* ptr_val_7 = nullptr;
    if (rawPtr(fieldAt<gptr<void>>(self, 0x4u)) == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x4u));
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x101e28d4u;
            ptr_val_3 = tmp_1;
        }
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        void* ptr_val_6 = nullptr;
        if (res_4 == 0u) {
            ptr_val_6 = nullptr;
        } else {
            void* ptr_val_5 = ptr_val_3;
            if (!(ptr_val_3 != nullptr)) {
                ptr_val_5 = nullptr;
            }
            ptr_val_6 = ptr_val_5;
        }
        ptr_val_7 = ptr_val_6;
    }
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486320u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10486320u>() = 1u;
        botw::global_at<be<u32>, 0x10486324u>() = 0x101e2954u;
    }
    if (ptr_val_7 == nullptr) {
        return 0u;
    } else {
        const u32 res_9 = virtualCall<u32>(ptr_val_7, 0xe8u, 0u);
        if (res_9 == 0u) {
            return 0u;
        } else {
            if (ptr_val_7 == nullptr) {
                return 0u;
            } else {
                return static_cast<u32>(fieldAt<u8>(ptr_val_7, 0x901u));
            }
        }
    }
}

void helper_ai_024cf0d8(void* self) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    botw::abi::call<void>(0x024cef4cu, self);
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x50u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = (tmp_1 ^ 0x80000000u);
    const f32 ftmp_2 = static_cast<f32>(
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0)));
    fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x74u) = static_cast<f32>(-1.0f);
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x24cf464u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100c9718u;
    const u32 res_5 = botw::abi::call<u32>(0x0294e940u, tmp_4);
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_5,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(
        reinterpret_cast<ksys::act::ai::Ai*>(self),
        rodataStr<0x100c9724u>(
            "\343\202\253\343\202\246\343\203\263\343\202\277\343\203\274\346\224\273\346\222\203"),
        reinterpret_cast<ksys::act::ai::InlineParamPack*>(
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x24cf500u, 0u);
    return;
}

u32 helper_ai_024e0080(u32 self, u32 param_b, void* param_c, u32 param_d) {
    botw::GuestLocal<LocalStorage<0x28u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x4u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x0u));
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(param_c, 0x8u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_1;
    const f32 ftmp_4 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x10u))) +
        static_cast<f64>(2.0f));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_2;
    fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_4);
    const u32 res_6 = botw::abi::call<u32>(
        0x02b678a8u, param_d, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), 0u, 0u, 0u);
    u32 val_20 = 0u;
    if (!(res_6 != 0u)) {
        const f32 ftmp_9 = static_cast<f32>(botw::global_at<be<f32>, 0x10549decu>());
        const f32 ftmp_11 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549de8u>())));
        const f32 ftmp_13 = (-(static_cast<f32>(botw::global_at<be<f32>, 0x10549df0u>())));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_11);
        const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>((-(ftmp_9)));
        const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_13);
        const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_16;
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_15;
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_17;
        const u32 res_18 = botw::abi::call<u32>(
            0x02b67150u, param_b, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu),
            (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u), static_cast<f32>(4.0f));
        u32 val_19 = 0u;
        if (!(res_18 == 0u)) {
            val_19 = 1u;
        }
        val_20 = val_19;
    }
    return (val_20 & 0xffu);
}

void helper_ai_02527ea4(void* self, u32 param_b, u32 param_c) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_3 = tmp_2;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 156u);
                if (!(res_5 == 0u)) {
                    const u32 res_6 = botw::abi::call<u32>(0x024a1208u, ptr_val_3);
                    if (!(res_6 != 0u)) {
                        const u32 res_7 = botw::abi::call<u32>(0x02527344u, self);
                        if (!(res_7 != 0u)) {
                            botw::abi::call<void>(
                                0x02eb6624u,
                                static_cast<u32>(botw::global_at<be<u32>, 0x10469978u>()), param_b,
                                param_c);
                        }
                    }
                }
            }
        }
    }
    return;
}

u32 helper_ai_02528e24(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10486440u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10486440u>() = 1u;
        botw::global_at<be<u32>, 0x104864a4u>() = 0x100d6b40u;
        ptr_val_3 = tmp_2;
    }
    if (ptr_val_3 == nullptr) {
        return 0u;
    } else {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (res_4 == 0u) {
            return 0u;
        } else {
            if (ptr_val_3 != nullptr) {
                const u32 res_5 = virtualCall<u32>(ptr_val_3, 0xe8u, 141u);
                if (res_5 == 0u) {
                    return (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x988u)) ^ 0x2u) == 0u)
                                ? 1u
                                : 0u);
                } else {
                    u32 val_7 = 1u;
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x988u))) ==
                          1)) {
                        u32 val_6 = 1u;
                        if (!(static_cast<s32>(
                                  static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x988u))) == 2)) {
                            val_6 = 0u;
                        }
                        val_7 = val_6;
                    }
                    return (val_7 & 0xffu);
                }
            } else {
                return 0u;
            }
        }
    }
}

void helper_ai_0257c0b8(void* self) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867c4u>()) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867c4u>() = 1u;
        botw::global_at<be<u32>, 0x104867c0u>() = 0x100e3fd8u;
        ptr_val_3 = tmp_1;
    }
    if (!(ptr_val_3 == nullptr)) {
        const u32 res_4 = virtualCall<u32>(ptr_val_3, 0xe8u, 0u);
        if (!(res_4 == 0u)) {
            if (!(ptr_val_3 == nullptr)) {
                if (!(((static_cast<u32>(fieldAt<be<u32>>(ptr_val_3, 0x1804u)) >> 28u) & 0x1u) !=
                      0u)) {
                    const u32 tmp_7 =
                        (static_cast<u32>(fieldAt<be<u16>>(self, 0x158u)) & 0xffffffdfu);
                    fieldAt<be<u16>>(self, 0x158u) = static_cast<u16>(tmp_7);
                    if ((((static_cast<u32>(fieldAt<be<u16>>(self, 0x158u)) & 0xffffffdfu) >> 3u) &
                         0x1u) == 0u) {
                        fieldAt<be<u16>>(self, 0x158u) = static_cast<u16>((tmp_7 | 0x20u));
                    } else {
                        if (static_cast<u32>(fieldAt<be<u32>>(self, 0x15cu)) != 0u) {
                            fieldAt<be<u16>>(self, 0x158u) = static_cast<u16>((tmp_7 | 0x20u));
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0x160u)) != 0u) {
                                fieldAt<be<u16>>(self, 0x158u) = static_cast<u16>((tmp_7 | 0x20u));
                            } else {
                                if (((tmp_7 >> 8u) & 0x1u) != 0u) {
                                    fieldAt<be<u16>>(self, 0x158u) =
                                        static_cast<u16>((tmp_7 | 0x20u));
                                } else {
                                    const u32 res_9 = virtualCall<u32>(self, 0xcu, 46u);
                                    if (!(res_9 == 0u)) {
                                        const u32 tmp_11 =
                                            (static_cast<u32>(fieldAt<be<u16>>(self, 0x158u)) |
                                             0x20u);
                                        fieldAt<be<u16>>(self, 0x158u) = static_cast<u16>(tmp_11);
                                    }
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

void helper_ai_0273822c(void* self, void* param_b, u32 param_c, u32 param_d, u32 param_e,
                        void* param_f) {
    botw::GuestLocal<LocalStorage<0x14u>> local_buf;
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u))) == -1)) {
        auto* ptr_res_1 = botw::abi::call<void*>(
            0x02b62bc8u,
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x14u)), 0x0u)));
        const u32 tmp_2 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd0u>());
        const u32 tmp_3 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd8u>());
        const u32 tmp_4 = static_cast<u32>(botw::global_at<be<u32>, 0x10549dd4u>());
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xffffffffu;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_2;
        fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_4;
        fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_3;
        u32 val_6 = 0xffffffffu;
        u32 val_7 = 0u;
        if (!(ptr_res_1 == nullptr)) {
            virtualCall<void>(ptr_res_1, 0x1cu, 39u, local_buf.ptr());
            virtualCall<void>(ptr_res_1, 0x1cu, 26u,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x4u));
            const u32 res_5 = virtualCall<u32>(ptr_res_1, 0x1cu, 8u, 4u);
            val_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
            val_7 = res_5;
        }
        const u32 res_8 = botw::abi::call<u32>(0x02c1b21cu, val_6);
        if (res_8 == 0u) {
            fieldAt<be<u32>>(param_b, 0x0u) = 0u;
        } else {
            if ((static_cast<u32>(fieldAt<be<u32>>(param_f, 0x0u)) + 0xffffffe3u) <= 2u) {
                fieldAt<be<u32>>(param_b, 0x0u) = 0u;
            } else {
                if (!(val_7 == 0u)) {
                    fieldAt<be<u32>>(param_b, 0x0u) = 0u;
                }
            }
        }
    }
    return;
}

u32 helper_ai_02757140(void* self) {
    if (static_cast<u32>(fieldAt<u8>(self, 0x70u)) != 0u) {
        void* ptr_val_6 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
            auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
            botw::global_at<be<u32>, 0x104867bcu>() = 1u;
            botw::global_at<be<u32>, 0x104867b8u>() = 0x10124d28u;
            ptr_val_6 = tmp_3;
        }
        void* ptr_val_9 = nullptr;
        if (ptr_val_6 == nullptr) {
            ptr_val_9 = nullptr;
        } else {
            const u32 res_7 = virtualCall<u32>(ptr_val_6, 0xe8u, 0u);
            void* ptr_val_8 = ptr_val_6;
            if (!(res_7 != 0u)) {
                ptr_val_8 = nullptr;
            }
            ptr_val_9 = ptr_val_8;
        }
        u32 val_13 = 0u;
        if (!(ptr_val_9 == nullptr)) {
            u32 val_12 = 0u;
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_val_9, 0x9f4u))) >
                  static_cast<f64>(1.1920929e-07f))) {
                const u32 res_10 = botw::abi::call<u32>(0x025977d0u, self);
                u32 val_11 = 0u;
                if (!(res_10 == 0u)) {
                    val_11 = 1u;
                }
                val_12 = val_11;
            }
            val_13 = val_12;
        }
        return (val_13 & 0xffu);
    } else {
        return 0u;
    }
}

void helper_ai_027a49b4(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) ==
          0u)) {
        botw::abi::call<void>(
            0x030b0cb8u,
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
             0x60u),
            (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) +
             0x50u));
    }
    fieldAt<be<u32>>(self, 0xb4u) = 0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27a5d20u);
    const u32 tmp_1 = (static_cast<u32>(fieldAt<be<u32>>(self, 0xb4u)) ^ 0x80000000u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_1;
    const f64 ftmp_2 =
        (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
         static_cast<f64>(4503601774854144.0));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1012f2e0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    botw::abi::call<void>(0x030ec75cu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u),
                          local_buf.ptr(), 0xffffffffu, static_cast<f32>(static_cast<f32>(ftmp_2)));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x1012f2d8u>("\345\210\260\347\235\200"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x27a5dbcu, 0u);
    return;
}

u32 helper_ai_027ad664(void* self) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    auto* ptr_res_1 = botw::abi::call<void*>(0x02b62a40u);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_3 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_5);
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_7);
    const u32 res_9 = botw::abi::call<u32>(0x03191d34u, local_buf.ptr(), static_cast<f32>(1.0f));
    if (res_9 != 0u) {
        return 0u;
    } else {
        f32 fval_10 = 0.0f;
        if (!(!(static_cast<f64>(static_cast<f32>(
                    ((static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(
                              static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                          static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                     static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                         static_cast<f64>(static_cast<f32>(
                             static_cast<f64>(
                                 static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                             static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                 ptr_res_1, 0x8u)))))))))) > static_cast<f64>(0.0f)))) {
            fval_10 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>((-(
                    (static_cast<f64>(static_cast<f32>(
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))))) *
                         static_cast<f64>(
                             (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                        ((static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                              static_cast<f64>(static_cast<f32>(
                                                  fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                                         static_cast<f64>(static_cast<f32>(
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                                             static_cast<f64>(static_cast<f32>(
                                                 static_cast<f64>(static_cast<f32>(
                                                     fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                                 static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                                     ptr_res_1, 0x8u))))))))))))))) *
                     static_cast<f64>(static_cast<f32>(
                         ((static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                           static_cast<f64>(static_cast<f32>(
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                               static_cast<f64>(
                                   static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                              static_cast<f64>(static_cast<f32>(
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                  static_cast<f64>(
                                      static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))) -
                    static_cast<f64>(3.0f))))) *
                static_cast<f64>(static_cast<f32>(
                    static_cast<f64>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   ((static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                                     static_cast<f64>(static_cast<f32>(
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                                         static_cast<f64>(static_cast<f32>(
                                             fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                                            static_cast<f64>(static_cast<f32>(
                                                fieldAt<be<f32>>(ptr_res_1, 0x8u))))))))))))) *
                    static_cast<f64>(0.5f))));
        }
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f64>(fval_10) *
                  static_cast<f64>(static_cast<f32>((
                      (static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                           static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u))))) *
                       static_cast<f64>(static_cast<f32>(
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) -
                           static_cast<f64>(
                               static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x0u)))))) +
                      static_cast<f64>(static_cast<f32>(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(ptr_res_1, 0x8u))))) *
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f64>(
                                  static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) -
                              static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                                  ptr_res_1, 0x8u)))))))))))) > static_cast<f64>(10.0f))) {
            return 0u;
        } else {
            return 1u;
        }
    }
}

u32 helper_ai_0281ea00(void* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    const u32 res_1 = botw::abi::call<u32>(0x027ff7a4u, self);
    if (res_1 == 0u) {
        const u32 res_2 = botw::abi::call<u32>(0x027ffc7cu, self);
        return res_2;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1013e91cu>(
            "\343\203\225\343\202\247\343\202\244\343\202\272\351\226\213\345\247\213");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
        u32 val_8 = 0u;
        if (!(res_3 != 0u)) {
            const u32 res_4 = virtualCall<u32>(self, 0xcu, 44u);
            u32 val_7 = 0u;
            if (!(res_4 != 0u)) {
                auto* ptr_res_5 = botw::abi::call<void*>(0x027ff7a4u, self);
                u32 val_6 = 0u;
                if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x138u)) ==
                      static_cast<u32>(fieldAt<be<u32>>(ptr_res_5, 0x28u)))) {
                    val_6 = 1u;
                }
                val_7 = val_6;
            }
            val_8 = val_7;
        }
        if (val_8 == 0u) {
            const u32 res_9 = botw::abi::call<u32>(0x027ffc7cu, self);
            return res_9;
        } else {
            botw::abi::call<void>(0x027ffab4u, self);
            botw::abi::call<void>(
                0x037b8284u, self,
                rodataStr<0x1013e91cu>(
                    "\343\203\225\343\202\247\343\202\244\343\202\272\351\226\213\345\247\213"),
                0u);
            return 1u;
        }
    }
}

u32 helper_ai_028c268c(void* self) {
    const u32 res_1 = botw::abi::call<u32>(0x0271df50u, self);
    void* ptr_val_5 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10487aa4u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10487aa4u>() = 1u;
        botw::global_at<be<u32>, 0x10487aa0u>() = 0x101579b4u;
        ptr_val_5 = tmp_2;
    }
    if (ptr_val_5 == nullptr) {
        return res_1;
    } else {
        const u32 res_6 = virtualCall<u32>(ptr_val_5, 0xe8u, 0u);
        if (res_6 == 0u) {
            return res_1;
        } else {
            if (ptr_val_5 == nullptr) {
                return res_1;
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xedcu))) == 1) {
                    if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xf00u)) >> 3u) & 0x1u) ==
                        0u) {
                        return res_1;
                    } else {
                        return 0u;
                    }
                } else {
                    if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xedcu))) ==
                        5) {
                        if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xf00u)) >> 3u) &
                             0x1u) == 0u) {
                            return res_1;
                        } else {
                            return 0u;
                        }
                    } else {
                        if (static_cast<s32>(
                                static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xedcu))) == 9) {
                            if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xf00u)) >> 3u) &
                                 0x1u) == 0u) {
                                return res_1;
                            } else {
                                return 0u;
                            }
                        } else {
                            if (static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xedcu)) == 0u) {
                                if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xf00u)) >> 3u) &
                                     0x1u) == 0u) {
                                    return res_1;
                                } else {
                                    return 0u;
                                }
                            } else {
                                if (static_cast<s32>(static_cast<u32>(
                                        fieldAt<be<u32>>(ptr_val_5, 0xedcu))) == 4) {
                                    if (((static_cast<u32>(fieldAt<be<u32>>(ptr_val_5, 0xf00u)) >>
                                          3u) &
                                         0x1u) == 0u) {
                                        return res_1;
                                    } else {
                                        return 0u;
                                    }
                                } else {
                                    if (static_cast<s32>(static_cast<u32>(
                                            fieldAt<be<u32>>(ptr_val_5, 0xedcu))) != 8) {
                                        return res_1;
                                    } else {
                                        if (((static_cast<u32>(
                                                  fieldAt<be<u32>>(ptr_val_5, 0xf00u)) >>
                                              3u) &
                                             0x1u) == 0u) {
                                            return res_1;
                                        } else {
                                            return 0u;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void helper_ai_028d11a8(void* self, u32 param_b) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    fieldAt<be<u32>>(self, 0x78u) = 0u;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x28d2770u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10159418u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), param_b,
                          local_buf.ptr(), 0xffffffffu);
    const u32 res_1 =
        botw::abi::call<u32>(0x0294e3b8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_1 == 0u)) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1015940cu>("TargetActor");
        botw::abi::call<void>(0x030ec8d0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), res_1,
                              (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10159424u>("\346\260\267\345\274\276\346\224\273\346\222\203"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x28d280cu, 0u);
    return;
}

u32 helper_ai_02912ff0(void* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x10162d20u>("\343\202\252\343\203\225");
    const u32 res_2 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_3 = res_2;
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x28u)), 0x0u)) == 0u)) {
        val_3 = 0u;
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10162d28u;
    const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_16 = 0u;
    if (res_5 == 0u) {
        u32 val_8 = 0u;
        if (!(val_3 == 0u)) {
            const f32 fres_6 = botw::abi::call<f32>(0x02912eb4u, self);
            u32 val_7 = 0u;
            if (!(static_cast<f64>(fres_6) >
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_16 = val_8;
    } else {
        const bool flag_9 =
            aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        u32 val_15 = 0u;
        if (flag_9) {
            const f32 fres_10 = botw::abi::call<f32>(0x02912eb4u, self);
            u32 val_11 = 0u;
            if (!(static_cast<f64>(fres_10) >
                  static_cast<f64>(static_cast<f32>(
                      fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
                val_11 = 1u;
            }
            val_15 = val_11;
        } else {
            u32 val_14 = 0u;
            if (!(val_3 == 0u)) {
                const f32 fres_12 = botw::abi::call<f32>(0x02912eb4u, self);
                u32 val_13 = 0u;
                if (!(static_cast<f64>(fres_12) >
                      static_cast<f64>(static_cast<f32>(
                          fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))))) {
                    val_13 = 1u;
                }
                val_14 = val_13;
            }
            val_15 = val_14;
        }
        val_16 = val_15;
    }
    u32 val_17 = 0u;
    if (!(val_16 == 0u)) {
        val_17 = 1u;
    }
    return val_17;
}

void helper_ai_02975918(void* self) {
    botw::GuestLocal<LocalStorage<0x698u>> local_buf;
    botw::abi::call<void>(0x029756bcu, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x29763e8u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x694u) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172438u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), local_buf.ptr(),
                          0xffffffffu);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10172444u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    virtualCall<void>(self, 0xcu, 33u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10172430u>("\350\277\275\345\260\276"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u), 0x20u,
                          0x34u, 0x2976484u, 0u);
    return;
}

void helper_ai_0327c0e0(void* self) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u)) ==
          0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 tmp_2 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xf4u));
        const f32 ftmp_3 =
            static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_3);
        auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(self, 0x68u));
        const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_6);
        const f32 ftmp_8 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_8);
        const f32 ftmp_10 = static_cast<f32>(
            static_cast<f64>(ftmp_8) *
            static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x0u))))));
        const f32 ftmp_12 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x0u))))))) *
            static_cast<f64>(30.0f));
        const f32 ftmp_13 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x0u))))))) *
            static_cast<f64>(30.0f));
        const f32 ftmp_14 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
            static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x0u))))));
        const f32 ftmp_15 = static_cast<f32>(
            static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
            static_cast<f64>((-(static_cast<f32>(fieldAt<be<f32>>(tmp_5, 0x0u))))));
        fieldAt<be<f32>>(local_buf.ptr(), 0xcu) = static_cast<f32>(ftmp_12);
        fieldAt<be<f32>>(local_buf.ptr(), 0x10u) = static_cast<f32>(ftmp_13);
        const u32 tmp_16 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_14);
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_15);
        fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_16;
        const u32 tmp_17 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
        const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x14u) =
            static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_10) * static_cast<f64>(30.0f)));
        const u32 tmp_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x1cu) = tmp_17;
        const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
        fieldAt<be<u32>>(local_buf.ptr(), 0x20u) = tmp_20;
        const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
        fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_21);
        fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_18);
        fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_23);
        botw::abi::call<void>(0x03489708u, tmp_2, local_buf.ptr(),
                              static_cast<f32>(1.1920929e-07f));
        botw::abi::call<void>(0x03489868u, tmp_2, 0x10549dd0u);
    }
    return;
}
BOTW_EXPORT(0x0284f6d4, &helper_ai_0284f6d4);
BOTW_EXPORT(0x028c1da0, &helper_ai_028c1da0);
BOTW_EXPORT(0x02d3aef0, &helper_ai_02d3aef0);
BOTW_EXPORT(0x02d3b008, &helper_ai_02d3b008);
BOTW_EXPORT(0x02d3b120, &helper_ai_02d3b120);
BOTW_EXPORT(0x02d3d7b4, &helper_ai_02d3d7b4);
BOTW_EXPORT(0x02d3f84c, &helper_ai_02d3f84c);
BOTW_EXPORT(0x0253bd40, &helper_ai_0253bd40);
BOTW_EXPORT(0x0253be54, &helper_ai_0253be54);
BOTW_EXPORT(0x025741d8, &helper_ai_025741d8);
BOTW_EXPORT(0x0258b344, &helper_ai_0258b344);
BOTW_EXPORT(0x025bf480, &helper_ai_025bf480);
BOTW_EXPORT(0x025c74cc, &helper_ai_025c74cc);
BOTW_EXPORT(0x025f0db8, &helper_ai_025f0db8);
BOTW_EXPORT(0x025f2398, &helper_ai_025f2398);
BOTW_EXPORT(0x0265f254, &helper_ai_0265f254);
BOTW_EXPORT(0x0266b630, &helper_ai_0266b630);
BOTW_EXPORT(0x0266bb40, &helper_ai_0266bb40);
BOTW_EXPORT(0x026ff700, &helper_ai_026ff700);
BOTW_EXPORT(0x027667ec, &helper_ai_027667ec);
BOTW_EXPORT(0x028d2eb0, &helper_ai_028d2eb0);
BOTW_EXPORT(0x028d2fc4, &helper_ai_028d2fc4);
BOTW_EXPORT(0x028d30d8, &helper_ai_028d30d8);
BOTW_EXPORT(0x02949188, &helper_ai_02949188);
BOTW_EXPORT(0x02d3f434, &helper_ai_02d3f434);
BOTW_EXPORT(0x02d41460, &helper_ai_02d41460);
BOTW_EXPORT(0x02d41574, &helper_ai_02d41574);
BOTW_EXPORT(0x032789e8, &helper_ai_032789e8);
BOTW_EXPORT(0x024eab10, &helper_ai_024eab10);
BOTW_EXPORT(0x0254ad1c, &helper_ai_0254ad1c);
BOTW_EXPORT(0x025c94b8, &helper_ai_025c94b8);
BOTW_EXPORT(0x026952e0, &helper_ai_026952e0);
BOTW_EXPORT(0x026ca6f0, &helper_ai_026ca6f0);
BOTW_EXPORT(0x027ff828, &helper_ai_027ff828);
BOTW_EXPORT(0x028ee558, &helper_ai_028ee558);
BOTW_EXPORT(0x02d38b6c, &helper_ai_02d38b6c);
BOTW_EXPORT(0x02d39294, &helper_ai_02d39294);
BOTW_EXPORT(0x02d41350, &helper_ai_02d41350);
BOTW_EXPORT(0x02524444, &helper_ai_02524444);
BOTW_EXPORT(0x02551eac, &helper_ai_02551eac);
BOTW_EXPORT(0x02551fb8, &helper_ai_02551fb8);
BOTW_EXPORT(0x0260eecc, &helper_ai_0260eecc);
BOTW_EXPORT(0x02660b28, &helper_ai_02660b28);
BOTW_EXPORT(0x02738320, &helper_ai_02738320);
BOTW_EXPORT(0x028f75a8, &helper_ai_028f75a8);
BOTW_EXPORT(0x0290e274, &helper_ai_0290e274);
BOTW_EXPORT(0x029617e0, &helper_ai_029617e0);
BOTW_EXPORT(0x02bfebc8, &helper_ai_02bfebc8);
BOTW_EXPORT(0x02d38a60, &helper_ai_02d38a60);
BOTW_EXPORT(0x02528f18, &helper_ai_02528f18);
BOTW_EXPORT(0x02583d3c, &helper_ai_02583d3c);
BOTW_EXPORT(0x025bc820, &helper_ai_025bc820);
BOTW_EXPORT(0x0271545c, &helper_ai_0271545c);
BOTW_EXPORT(0x0276b294, &helper_ai_0276b294);
BOTW_EXPORT(0x0277090c, &helper_ai_0277090c);
BOTW_EXPORT(0x027c17b4, &helper_ai_027c17b4);
BOTW_EXPORT(0x0286b598, &helper_ai_0286b598);
BOTW_EXPORT(0x02d38c7c, &helper_ai_02d38c7c);
BOTW_EXPORT(0x02d39084, &helper_ai_02d39084);
BOTW_EXPORT(0x02d3918c, &helper_ai_02d3918c);
BOTW_EXPORT(0x02d3b238, &helper_ai_02d3b238);
BOTW_EXPORT(0x02d3d268, &helper_ai_02d3d268);
BOTW_EXPORT(0x02d3e730, &helper_ai_02d3e730);
BOTW_EXPORT(0x02d4078c, &helper_ai_02d4078c);
BOTW_EXPORT(0x02d417dc, &helper_ai_02d417dc);
BOTW_EXPORT(0x02527240, &helper_ai_02527240);
BOTW_EXPORT(0x0256793c, &helper_ai_0256793c);
BOTW_EXPORT(0x025c75e0, &helper_ai_025c75e0);
BOTW_EXPORT(0x0266ab80, &helper_ai_0266ab80);
BOTW_EXPORT(0x0266ac84, &helper_ai_0266ac84);
BOTW_EXPORT(0x026fff38, &helper_ai_026fff38);
BOTW_EXPORT(0x02775a0c, &helper_ai_02775a0c);
BOTW_EXPORT(0x02d397ec, &helper_ai_02d397ec);
BOTW_EXPORT(0x02d39f20, &helper_ai_02d39f20);
BOTW_EXPORT(0x02d3a024, &helper_ai_02d3a024);
BOTW_EXPORT(0x02d3a7ac, &helper_ai_02d3a7ac);
BOTW_EXPORT(0x02d3a8b0, &helper_ai_02d3a8b0);
BOTW_EXPORT(0x02d3a9b4, &helper_ai_02d3a9b4);
BOTW_EXPORT(0x02d3aab8, &helper_ai_02d3aab8);
BOTW_EXPORT(0x02d3d5ac, &helper_ai_02d3d5ac);
BOTW_EXPORT(0x02d3d6b0, &helper_ai_02d3d6b0);
BOTW_EXPORT(0x02d3da10, &helper_ai_02d3da10);
BOTW_EXPORT(0x02d3dc30, &helper_ai_02d3dc30);
BOTW_EXPORT(0x02d3dd34, &helper_ai_02d3dd34);
BOTW_EXPORT(0x02d3e838, &helper_ai_02d3e838);
BOTW_EXPORT(0x02d3e93c, &helper_ai_02d3e93c);
BOTW_EXPORT(0x02d3ed30, &helper_ai_02d3ed30);
BOTW_EXPORT(0x02d3ef30, &helper_ai_02d3ef30);
BOTW_EXPORT(0x02d3f130, &helper_ai_02d3f130);
BOTW_EXPORT(0x02d3f330, &helper_ai_02d3f330);
BOTW_EXPORT(0x02d3f548, &helper_ai_02d3f548);
BOTW_EXPORT(0x02d3f748, &helper_ai_02d3f748);
BOTW_EXPORT(0x02d3fb60, &helper_ai_02d3fb60);
BOTW_EXPORT(0x02d3fc64, &helper_ai_02d3fc64);
BOTW_EXPORT(0x02d3fe64, &helper_ai_02d3fe64);
BOTW_EXPORT(0x02d40064, &helper_ai_02d40064);
BOTW_EXPORT(0x02d40360, &helper_ai_02d40360);
BOTW_EXPORT(0x02d40688, &helper_ai_02d40688);
BOTW_EXPORT(0x02d409d8, &helper_ai_02d409d8);
BOTW_EXPORT(0x02d40e60, &helper_ai_02d40e60);
BOTW_EXPORT(0x02d40f64, &helper_ai_02d40f64);
BOTW_EXPORT(0x024cefd8, &helper_ai_024cefd8);
BOTW_EXPORT(0x026464b0, &helper_ai_026464b0);
BOTW_EXPORT(0x0285546c, &helper_ai_0285546c);
BOTW_EXPORT(0x028802ac, &helper_ai_028802ac);
BOTW_EXPORT(0x028d17d0, &helper_ai_028d17d0);
BOTW_EXPORT(0x029130e4, &helper_ai_029130e4);
BOTW_EXPORT(0x029886d0, &helper_ai_029886d0);
BOTW_EXPORT(0x02c019bc, &helper_ai_02c019bc);
BOTW_EXPORT(0x02d3f964, &helper_ai_02d3f964);
BOTW_EXPORT(0x024c5a80, &helper_ai_024c5a80);
BOTW_EXPORT(0x024cd764, &helper_ai_024cd764);
BOTW_EXPORT(0x024fcd04, &helper_ai_024fcd04);
BOTW_EXPORT(0x02527344, &helper_ai_02527344);
BOTW_EXPORT(0x02592dbc, &helper_ai_02592dbc);
BOTW_EXPORT(0x02606cf8, &helper_ai_02606cf8);
BOTW_EXPORT(0x02613198, &helper_ai_02613198);
BOTW_EXPORT(0x0270003c, &helper_ai_0270003c);
BOTW_EXPORT(0x027654d8, &helper_ai_027654d8);
BOTW_EXPORT(0x02779d98, &helper_ai_02779d98);
BOTW_EXPORT(0x02825bc4, &helper_ai_02825bc4);
BOTW_EXPORT(0x0284b35c, &helper_ai_0284b35c);
BOTW_EXPORT(0x029213b8, &helper_ai_029213b8);
BOTW_EXPORT(0x0295be14, &helper_ai_0295be14);
BOTW_EXPORT(0x0295dbe4, &helper_ai_0295dbe4);
BOTW_EXPORT(0x02bfbe8c, &helper_ai_02bfbe8c);
BOTW_EXPORT(0x02d38f88, &helper_ai_02d38f88);
BOTW_EXPORT(0x02d398f0, &helper_ai_02d398f0);
BOTW_EXPORT(0x02d399ec, &helper_ai_02d399ec);
BOTW_EXPORT(0x02d39ae8, &helper_ai_02d39ae8);
BOTW_EXPORT(0x02d39be4, &helper_ai_02d39be4);
BOTW_EXPORT(0x02d39ce0, &helper_ai_02d39ce0);
BOTW_EXPORT(0x02d3a128, &helper_ai_02d3a128);
BOTW_EXPORT(0x02d3a31c, &helper_ai_02d3a31c);
BOTW_EXPORT(0x02d3abbc, &helper_ai_02d3abbc);
BOTW_EXPORT(0x02d3ce78, &helper_ai_02d3ce78);
BOTW_EXPORT(0x02d3cf74, &helper_ai_02d3cf74);
BOTW_EXPORT(0x02d3d070, &helper_ai_02d3d070);
BOTW_EXPORT(0x02d3d16c, &helper_ai_02d3d16c);
BOTW_EXPORT(0x02d3df54, &helper_ai_02d3df54);
BOTW_EXPORT(0x02d3e050, &helper_ai_02d3e050);
BOTW_EXPORT(0x02d3e14c, &helper_ai_02d3e14c);
BOTW_EXPORT(0x02d3e248, &helper_ai_02d3e248);
BOTW_EXPORT(0x02d3e634, &helper_ai_02d3e634);
BOTW_EXPORT(0x02d3eb38, &helper_ai_02d3eb38);
BOTW_EXPORT(0x02d3ec34, &helper_ai_02d3ec34);
BOTW_EXPORT(0x02d3ee34, &helper_ai_02d3ee34);
BOTW_EXPORT(0x02d3f034, &helper_ai_02d3f034);
BOTW_EXPORT(0x02d3f234, &helper_ai_02d3f234);
BOTW_EXPORT(0x02d3f64c, &helper_ai_02d3f64c);
BOTW_EXPORT(0x02d3fa64, &helper_ai_02d3fa64);
BOTW_EXPORT(0x02d3fd68, &helper_ai_02d3fd68);
BOTW_EXPORT(0x02d3ff68, &helper_ai_02d3ff68);
BOTW_EXPORT(0x02d40168, &helper_ai_02d40168);
BOTW_EXPORT(0x02d40264, &helper_ai_02d40264);
BOTW_EXPORT(0x02d4058c, &helper_ai_02d4058c);
BOTW_EXPORT(0x02d40d64, &helper_ai_02d40d64);
BOTW_EXPORT(0x02d418e4, &helper_ai_02d418e4);
BOTW_EXPORT(0x03272260, &helper_ai_03272260);
BOTW_EXPORT(0x0254cb10, &helper_ai_0254cb10);
BOTW_EXPORT(0x02564d04, &helper_ai_02564d04);
BOTW_EXPORT(0x02571724, &helper_ai_02571724);
BOTW_EXPORT(0x025ed9ac, &helper_ai_025ed9ac);
BOTW_EXPORT(0x026917b4, &helper_ai_026917b4);
BOTW_EXPORT(0x026d5ce0, &helper_ai_026d5ce0);
BOTW_EXPORT(0x026e1dcc, &helper_ai_026e1dcc);
BOTW_EXPORT(0x026fd0fc, &helper_ai_026fd0fc);
BOTW_EXPORT(0x0271149c, &helper_ai_0271149c);
BOTW_EXPORT(0x0274ac6c, &helper_ai_0274ac6c);
BOTW_EXPORT(0x027bf4c0, &helper_ai_027bf4c0);
BOTW_EXPORT(0x02888318, &helper_ai_02888318);
BOTW_EXPORT(0x029094a4, &helper_ai_029094a4);
BOTW_EXPORT(0x02d3a224, &helper_ai_02d3a224);
BOTW_EXPORT(0x02d3b340, &helper_ai_02d3b340);
BOTW_EXPORT(0x02d3e53c, &helper_ai_02d3e53c);
BOTW_EXPORT(0x02d3ea40, &helper_ai_02d3ea40);
BOTW_EXPORT(0x024cf0d8, &helper_ai_024cf0d8);
BOTW_EXPORT(0x024e0080, &helper_ai_024e0080);
BOTW_EXPORT(0x02527ea4, &helper_ai_02527ea4);
BOTW_EXPORT(0x02528e24, &helper_ai_02528e24);
BOTW_EXPORT(0x0257c0b8, &helper_ai_0257c0b8);
BOTW_EXPORT(0x0273822c, &helper_ai_0273822c);
BOTW_EXPORT(0x02757140, &helper_ai_02757140);
BOTW_EXPORT(0x027a49b4, &helper_ai_027a49b4);
BOTW_EXPORT(0x027ad664, &helper_ai_027ad664);
BOTW_EXPORT(0x0281ea00, &helper_ai_0281ea00);
BOTW_EXPORT(0x028c268c, &helper_ai_028c268c);
BOTW_EXPORT(0x028d11a8, &helper_ai_028d11a8);
BOTW_EXPORT(0x02912ff0, &helper_ai_02912ff0);
BOTW_EXPORT(0x02975918, &helper_ai_02975918);
BOTW_EXPORT(0x0327c0e0, &helper_ai_0327c0e0);

} // namespace uking::ai
