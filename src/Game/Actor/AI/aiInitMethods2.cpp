// Dual-mode Wii U / native layout.
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool init_EnemyChemicalSelect(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u) !=
        botw::global_at<u8, 0x10263a00u>()) {
        const u32 res =
            botw::abi::call<u32>(0x03799dd4u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                                 (reinterpret_cast<u8*>(self) + 0x24u));
        fieldAt<be<u32>>(self, 0x2cu) = res;
    } else {
        const u32 res_2 =
            virtualCall<u32>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 96u, heap);
        fieldAt<be<u32>>(self, 0x2cu) = res_2;
    }
    return true;
}

bool init_MagneStickRoot(ksys::act::ai::Ai* self, sead::Heap* heap) {
    if (!(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u) == 0)) {
        virtualCall<void>(self, 0xcu, 33u, heap);
    }
    fieldAt<be<f32>>(self, 0x58u) = 1.0f;
    fieldAt<be<f32>>(self, 0x5cu) = -1.0f;
    fieldAt<be<f32>>(self, 0x54u) = 1.0f;
    return true;
}

BOTW_EXPORT(0x0259d240, &init_EnemyChemicalSelect);
BOTW_EXPORT(0x0275a3cc, &init_MagneStickRoot);

} // namespace uking::ai
