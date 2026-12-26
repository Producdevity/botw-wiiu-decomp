// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void calc_AirOctaBoardBurn(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x02898520u, self);
    const bool is_cur =
        aiIsCurrentChildRaw(self, rodataStr<0x100c7cb8u>("\xe5\x85\x88\xe8\xa1\x8c\xe5\x8b\x95"));
    if (!is_cur) {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x0u, 0.0f);
        return;
    } else {
        virtualCall<void>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 92u, 0x4u, 0.0f);
        return;
    }
}

void calc_AnimalRoam(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x024da44cu);
    const u32 res_2 = virtualCall<u32>(self, 0xcu, 37u);
    if (res_2 != 0) {
        virtualCall<void>(self, 0xcu, 33u, 0x0u);
    }
    if ((static_cast<f32>(fieldAt<be<f32>>(self, 0x84u)) > 1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x84u));
    }
    auto* child_4 = self->vcallGetCurrentChild();
    const bool flag_5 = aiIsChildFinished(child_4);
    if (flag_5) {
        const u32 res_6 = virtualCall<u32>(self, 0xcu, 38u);
        if (res_6 == 0) {
            virtualCall<void>(self, 0xcu, 35u);
            return;
        } else {
            botw::abi::call<void>(0x024db69cu, self);
            return;
        }
    } else {
        const bool flag_7 = aiIsChildFailed(child_4);
        if (!flag_7) {
            aiIsChildChangeable(child_4);
            return;
        } else {
            const u32 res_9 = virtualCall<u32>(self, 0xcu, 38u);
            if (res_9 == 0) {
                virtualCall<void>(self, 0xcu, 35u);
                return;
            } else {
                botw::abi::call<void>(0x024db69cu, self);
                return;
            }
        }
    }
}

void calc_RemainsWaterRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0286322cu, self);
    virtualCall<void>(self, 0xcu, 34u, 0x0u);
}

void calc_RemainsWindRoot(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0286322cu, self);
    virtualCall<void>(self, 0xcu, 34u, 0x0u);
}

void calc_SimpleKokkoRoot(ksys::act::ai::Ai* self) {
    const u32 res = botw::abi::call<u32>(0x0378da88u, (reinterpret_cast<u8*>(self) + 0x2cu));
    if (res == 0) {
        fieldAt<be<f32>>(self, 0x40u) = -2.0f;
    }
    botw::abi::call<void>(0x037924b4u, (reinterpret_cast<u8*>(self) + 0x38u));
    auto* res_2 =
        botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (res_2 != 0) {
        const u32 res_3 = botw::abi::call<u32>(0x0344a6a8u, res_2);
        if (res_3 != 0) {
            botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x44u), 1.0f);
        } else {
            if (!((static_cast<u16>(fieldAt<be<u16>>(res_2, 0xe6u)) & 0x4u) == 0)) {
                botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x44u), 1.0f);
            }
        }
    }
    auto* child_6 = self->vcallGetCurrentChild();
    const bool flag_7 = aiIsChildFinished(child_6);
    if (flag_7) {
        botw::abi::call<void>(0x03797a04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
                              0x0u, 0x0u);
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)) ==
              0)) {
            auto* res_8 = virtualCall<void*>(
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)), 0x4u,
                7u);
            virtualCall<void>(res_8, 0x0u, 9u, 0x5u, 0x0u);
        }
    } else {
        const bool flag_9 = aiIsChildFailed(child_6);
        if (flag_9) {
            botw::abi::call<void>(0x03797a04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
                                  0x0u, 0x0u);
            if (!(static_cast<u32>(
                      fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)) == 0)) {
                auto* res_10 = virtualCall<void*>(
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)),
                    0x4u, 7u);
                virtualCall<void>(res_10, 0x0u, 9u, 0x5u, 0x0u);
            }
        } else {
            if (!(static_cast<f32>(fieldAt<be<f32>>(self, 0x38u)) > 1.1920929e-07f)) {
                botw::abi::call<void>(0x03797a04u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                      0x1u, 0x0u, 0x0u);
                if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                        0x388u)) == 0)) {
                    auto* res_11 =
                        virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x388u)),
                                           0x4u, 7u);
                    virtualCall<void>(res_11, 0x0u, 9u, 0x5u, 0x0u);
                }
            } else {
                if ((static_cast<f32>(fieldAt<be<f32>>(self, 0x44u)) > 7.0f)) {
                    botw::abi::call<void>(0x03797a04u,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), 0x1u,
                                          0x0u, 0x0u);
                    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                            0x388u)) == 0)) {
                        auto* res_12 = virtualCall<void*>(
                            rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)),
                                                       0x388u)),
                            0x4u, 7u);
                        virtualCall<void>(res_12, 0x0u, 9u, 0x5u, 0x0u);
                    }
                }
            }
        }
    }
}

BOTW_EXPORT(0x024c3728, &calc_AirOctaBoardBurn);
BOTW_EXPORT(0x024db730, &calc_AnimalRoam);
BOTW_EXPORT(0x0286b4b0, &calc_RemainsWaterRoot);
BOTW_EXPORT(0x02870aa8, &calc_RemainsWindRoot);
BOTW_EXPORT(0x028a44b4, &calc_SimpleKokkoRoot);

} // namespace uking::ai
