// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void* ctor_PriestBossMove_0208ddac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xccu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100114acu);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x78, 1.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeField<f32>(self, 0x84, 1.0f);
    detail::writeField<u8>(self, 0xc8, 0x0u);
    detail::writeField<f32>(self, 0xc4, 0.0f);
    detail::writeField<u8>(self, 0xc9, 0x0u);
    return self;
}
BOTW_EXPORT(0x0208ddac, &ctor_PriestBossMove_0208ddac);

void* ctor_AnimalASPlayWithLegTurn_020c1bc8(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x154u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021e7b34u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001704cu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<u8>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, detail::readField<u32>(self, 0x0));
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0xb0));
    detail::writeField<u8>(self, 0x124, 0x0u);
    detail::writeField<f32>(self, 0x128, 0.0f);
    detail::writeField<f32>(self, 0x12c, 0.0f);
    return self;
}
BOTW_EXPORT(0x020c1bc8, &ctor_AnimalASPlayWithLegTurn_020c1bc8);

void* ctor_AnimalLegTurnAutoSpeed_020c47a8(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x15cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021e7b34u, self, arg);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeGuestPtr(self, 0xc, 0x100178a4u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<u8>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, detail::readField<u32>(self, 0x0));
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0xb0));
    detail::writeField<u8>(self, 0x148, 0x0u);
    detail::writeField<f32>(self, 0x150, 0.0f);
    detail::writeField<f32>(self, 0x14c, 0.0f);
    detail::writeField<f32>(self, 0x154, 0.0f);
    detail::writeField<f32>(self, 0x158, 0.0f);
    return self;
}
BOTW_EXPORT(0x020c47a8, &ctor_AnimalLegTurnAutoSpeed_020c47a8);

void* ctor_AnmBackMove_020ccc0c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x30u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10018bc8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x2c, -1.0f);
    return self;
}
BOTW_EXPORT(0x020ccc0c, &ctor_AnmBackMove_020ccc0c);

void* ctor_AnmBlownOff_020cd2a4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x5cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10018e04u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<u8>(self, 0x58, 0x0u);
    detail::writeField<f32>(self, 0x54, 0.0f);
    return self;
}
BOTW_EXPORT(0x020cd2a4, &ctor_AnmBlownOff_020cd2a4);

void* ctor_AnmDirectionMove_020ce7a0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x40u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100192c4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 1.0f);
    detail::writeField<f32>(self, 0x3c, 1.0f);
    return self;
}
BOTW_EXPORT(0x020ce7a0, &ctor_AnmDirectionMove_020ce7a0);

void* ctor_AnmDrivenSpeedBackWalk_020d1040(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10019a88u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x58, -1.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x64, -1.0f);
    return self;
}
BOTW_EXPORT(0x020d1040, &ctor_AnmDrivenSpeedBackWalk_020d1040);

void* ctor_ArrowSkyShootMove_020e9164(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x020e26fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001d294u);
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<u32>(self, 0xf4, 0x0u);
    detail::writeField<u32>(self, 0xfc, 0x0u);
    detail::writeField<u32>(self, 0xf8, 0x0u);
    detail::writeField<u8>(self, 0x104, 0xffu);
    detail::writeField<f32>(self, 0x10c, 0.0f);
    detail::writeField<f32>(self, 0x108, 0.0f);
    detail::writeField<f32>(self, 0x110, -1.0f);
    detail::writeField<f32>(self, 0x118, 0.0f);
    detail::writeField<f32>(self, 0x114, 0.0f);
    detail::writeField<f32>(self, 0x11c, 0.0f);
    return self;
}
BOTW_EXPORT(0x020e9164, &ctor_ArrowSkyShootMove_020e9164);

void* ctor_BackSwim_020fd918(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0245c95cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10020aacu);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x58));
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x64));
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0xa4, 0.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    detail::writeField<f32>(self, 0xa8, 0.0f);
    return self;
}
BOTW_EXPORT(0x020fd918, &ctor_BackSwim_020fd918);

void* ctor_BackWalkBase_020ff788(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10020f6cu);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x34));
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x6c, -1.0f);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x78, -1.0f);
    return self;
}
BOTW_EXPORT(0x020ff788, &ctor_BackWalkBase_020ff788);

void* ctor_BalloonBase_021016f8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10021540u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x10));
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u8>(self, 0x69, 0x0u);
    detail::writeField<f32>(self, 0x54, 1.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x64, 1.0f);
    detail::writeField<u8>(self, 0x68, 0x0u);
    detail::writeField<f32>(self, 0x60, 1.0f);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x6c));
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<u32>(self, 0x78, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x84, -1.0f);
    detail::writeField<u32>(self, 0x88, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x8c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x90, detail::readGlobal<u32>(0x10549dd8u));
    return self;
}
BOTW_EXPORT(0x021016f8, &ctor_BalloonBase_021016f8);

void* ctor_BombExplode_0211d40c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10026d74u);
    detail::writeField<f32>(self, 0x14, 0.0f);
    detail::writeField<f32>(self, 0x10, 0.0f);
    detail::writeField<f32>(self, 0x18, -1.0f);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    return self;
}
BOTW_EXPORT(0x0211d40c, &ctor_BombExplode_0211d40c);

void* ctor_BowChildArrowRain_02122d64(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4d8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100278ecu);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u8>(self, 0x76, 0x0u);
    detail::writeField<u8>(self, 0x74, 0x0u);
    detail::writeField<u8>(self, 0x75, 0x0u);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<f32>(self, 0x68, 0.0f);
    botw::abi::call<void>(0x02022554u, detail::addOffset(self, 0xa4), 0x14u);
    botw::abi::call<void>(0x02022554u, detail::addOffset(self, 0xd0), 0x3c0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0xd0), 24u, 0x28u, 0x02126814u);
    detail::writeField<f32>(self, 0x494, 0.0f);
    detail::writeField<f32>(self, 0x490, 0.0f);
    detail::writeField<f32>(self, 0x498, 0.0f);
    detail::writeField<f32>(self, 0x4a0, 0.0f);
    detail::writeField<f32>(self, 0x49c, 0.0f);
    detail::writeField<f32>(self, 0x4a4, 0.0f);
    botw::abi::call<void>(0x02022554u, detail::addOffset(self, 0x4a8), 0x30u);
    return self;
}
BOTW_EXPORT(0x02122d64, &ctor_BowChildArrowRain_02122d64);

void* ctor_BowChildDeviceGaleArrow_021279bc(void* self,
                                            const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10027e04u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u8>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    return self;
}
BOTW_EXPORT(0x021279bc, &ctor_BowChildDeviceGaleArrow_021279bc);

void* ctor_BowChildDeviceNormal_021293c4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100280e8u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x3u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u8>(self, 0x88, 0x0u);
    return self;
}
BOTW_EXPORT(0x021293c4, &ctor_BowChildDeviceNormal_021293c4);

void* ctor_ChemicalPhysBall_02140350(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0213edc4u, self, arg);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1002b840u);
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x74, -1.0f);
    detail::writeField<u8>(self, 0x78, 0x0u);
    return self;
}
BOTW_EXPORT(0x02140350, &ctor_ChemicalPhysBall_02140350);

void* ctor_CreateActorInAreaBasic_02149ea0(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x8cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002d770u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    botw::abi::call<void>(0x0200c00cu, detail::addOffset(self, 0x3c), 3u, 0x8u, 0x0378c550u);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeField<f32>(self, 0x78, 0.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<f32>(self, 0x84, 0.0f);
    return self;
}
BOTW_EXPORT(0x02149ea0, &ctor_CreateActorInAreaBasic_02149ea0);

void* ctor_CurveMoveToTargetBase_0214e2f4(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1002e3e8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x1c, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    return self;
}
BOTW_EXPORT(0x0214e2f4, &ctor_CurveMoveToTargetBase_0214e2f4);

void* ctor_DgnObj_DLC_CogWheel_Rotate_0215df9c(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<f32>(self, 0x34, 1.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x30, 1.0f);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10031560u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0333333351f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x74, 1.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<u32>(self, 0x78, 0xffffffffu);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x64, 1.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<u8>(self, 0x7c, 0x0u);
    detail::writeField<f32>(self, 0x54, 1.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    return self;
}
BOTW_EXPORT(0x0215df9c, &ctor_DgnObj_DLC_CogWheel_Rotate_0215df9c);

void* ctor_ElectricAttack_0217e6b0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x74u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0242a57cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10037bf4u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeGuestPtr(self, 0x44, 0x10263a00u);
    detail::writeGuestPtr(self, 0x48, 0x10263910u);
    detail::writeGuestPtr(self, 0x4c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x50, 0x10263910u);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x60, -1.0f);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x6c, -1.0f);
    detail::writeField<u8>(self, 0x70, 0x0u);
    return self;
}
BOTW_EXPORT(0x0217e6b0, &ctor_ElectricAttack_0217e6b0);

void* ctor_ElectricBlownOff_0217fa9c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x104u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0211ba28u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10037e64u);
    detail::writeField<u32>(self, 0xd8, 0x0u);
    detail::writeField<u32>(self, 0xd4, 0x0u);
    detail::writeField<u32>(self, 0xdc, 0x0u);
    detail::writeGuestPtr(self, 0xe0, 0x10263a00u);
    detail::writeGuestPtr(self, 0xe4, 0x10263910u);
    detail::writeGuestPtr(self, 0xe8, 0x10263a00u);
    detail::writeGuestPtr(self, 0xec, 0x10263910u);
    detail::writeField<f32>(self, 0xf0, 0.0f);
    detail::writeField<f32>(self, 0xf8, 0.0f);
    detail::writeField<f32>(self, 0xf4, 0.0f);
    detail::writeField<f32>(self, 0xfc, -1.0f);
    detail::writeField<u8>(self, 0x100, 0xffu);
    return self;
}
BOTW_EXPORT(0x0217fa9c, &ctor_ElectricBlownOff_0217fa9c);

void* ctor_EnemyRushAttack_0218a694(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x031162f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10039fecu);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeGuestPtr(self, 0x54, 0x10039ef4u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    detail::writeGuestPtr(self, 0x54, 0x101b21bcu);
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x68, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u8>(self, 0x80, 0x1u);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<f32>(self, 0x90, 0.0f);
    return self;
}
BOTW_EXPORT(0x0218a694, &ctor_EnemyRushAttack_0218a694);

void* ctor_EquipedRod_021912c8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x032676b0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003b288u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, -1.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x54, -1.0f);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x1u);
    detail::writeField<u8>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u8>(self, 0x5d, 0x0u);
    return self;
}
BOTW_EXPORT(0x021912c8, &ctor_EquipedRod_021912c8);

void* ctor_EscapeBackTurn_02195f20(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x68u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02aa9b78u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1003b964u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x10));
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, -1.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0xffffffffu);
    return self;
}
BOTW_EXPORT(0x02195f20, &ctor_EscapeBackTurn_02195f20);

void* ctor_Explode_021cc944(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1004554cu);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, -1.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    return self;
}
BOTW_EXPORT(0x021cc944, &ctor_Explode_021cc944);

void* ctor_FixedMagneStick_021d2360(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x3cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100468d4u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<u8>(self, 0x39, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    return self;
}
BOTW_EXPORT(0x021d2360, &ctor_FixedMagneStick_021d2360);

void* ctor_ForkFollowGround_02205188(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x70u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10052840u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02205188, &ctor_ForkFollowGround_02205188);

void* ctor_FreeMoveRandom_0222cef0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0222a674u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005c64cu);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<f32>(self, 0xb0, 0.0f);
    detail::writeField<f32>(self, 0xac, 0.0f);
    detail::writeField<f32>(self, 0xb4, 0.0f);
    detail::writeField<f32>(self, 0xbc, 0.0f);
    detail::writeField<f32>(self, 0xb8, 0.0f);
    detail::writeField<f32>(self, 0xc0, 0.0f);
    return self;
}
BOTW_EXPORT(0x0222cef0, &ctor_FreeMoveRandom_0222cef0);

void* ctor_FreeMoveToNearGround_0222e5d8(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0222f0ecu, self, arg);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1005c84cu);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0xa0));
    detail::writeField<f32>(self, 0xac, 0.0f);
    return self;
}
BOTW_EXPORT(0x0222e5d8, &ctor_FreeMoveToNearGround_0222e5d8);

void* ctor_GanonChemicalPillarAttack_02240434(void* self,
                                              const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x94u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1005fc94u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x38, 0x10263a00u);
    detail::writeGuestPtr(self, 0x3c, 0x10263910u);
    detail::writeGuestPtr(self, 0x40, 0x10263a00u);
    detail::writeGuestPtr(self, 0x44, 0x10263910u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    detail::writeGuestPtr(self, 0x50, 0x10263a00u);
    detail::writeGuestPtr(self, 0x54, 0x10263910u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeField<u8>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u8>(self, 0x5e, 0x0u);
    detail::writeField<u8>(self, 0x5d, 0x0u);
    detail::writeField<f32>(self, 0x78, 0.0f);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<f32>(self, 0x90, 0.0f);
    return self;
}
BOTW_EXPORT(0x02240434, &ctor_GanonChemicalPillarAttack_02240434);

void* ctor_GanonMove_022442d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100600e8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<f32>(self, 0x88, 0.0f);
    botw::abi::call<void>(0x039886b4u, detail::addOffset(self, 0x8c));
    return self;
}
BOTW_EXPORT(0x022442d8, &ctor_GanonMove_022442d8);

void* ctor_GearRotate_0224dc30(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x4cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10061378u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549ddcu));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549de0u));
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549de4u));
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x38));
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<u32>(self, 0x48, 0x0u);
    return self;
}
BOTW_EXPORT(0x0224dc30, &ctor_GearRotate_0224dc30);

void* ctor_HideBarrelCarried_0227a720(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x110u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x021328a0u, self, arg);
    detail::writeField<u32>(self, 0xf4, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x1006ab1cu);
    detail::writeField<f32>(self, 0xfc, 0.0f);
    detail::writeField<f32>(self, 0xf8, 0.0f);
    detail::writeField<f32>(self, 0x100, 0.0f);
    detail::writeField<f32>(self, 0x108, 0.0f);
    detail::writeField<f32>(self, 0x104, 0.0f);
    detail::writeField<f32>(self, 0x10c, 0.0f);
    return self;
}
BOTW_EXPORT(0x0227a720, &ctor_HideBarrelCarried_0227a720);

void* ctor_JumpMove_022be050(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007422cu);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<u8>(self, 0x5d, 0x0u);
    detail::writeField<u8>(self, 0x5e, 0x0u);
    detail::writeField<u8>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<f32>(self, 0x54, 0.0f);
    return self;
}
BOTW_EXPORT(0x022be050, &ctor_JumpMove_022be050);

void* ctor_KokkoMove_022c5d70(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x58u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100759e8u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<u8>(self, 0x54, 0x0u);
    return self;
}
BOTW_EXPORT(0x022c5d70, &ctor_KokkoMove_022c5d70);

void* ctor_LastBossChemicalPillarAttack_022ce6c4(void* self,
                                                 const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x6cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10077250u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u8>(self, 0x2e, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x10u);
    detail::writeField<u8>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x2d, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    return self;
}
BOTW_EXPORT(0x022ce6c4, &ctor_LastBossChemicalPillarAttack_022ce6c4);

void* ctor_LastBossDemoWarp_022cfd8c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10077474u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x20, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    return self;
}
BOTW_EXPORT(0x022cfd8c, &ctor_LastBossDemoWarp_022cfd8c);

void* ctor_LastBossFlyWait_022d0d38(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x60u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10077654u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    return self;
}
BOTW_EXPORT(0x022d0d38, &ctor_LastBossFlyWait_022d0d38);

void* ctor_LastBossNormalWarp_022d2e00(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x98u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10077cacu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u8>(self, 0x59, 0x0u);
    detail::writeField<u8>(self, 0x58, 0x0u);
    detail::writeField<u8>(self, 0x5a, 0x0u);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<u32>(self, 0x94, 0x0u);
    return self;
}
BOTW_EXPORT(0x022d2e00, &ctor_LastBossNormalWarp_022d2e00);

void* ctor_LastBossPostNormalWarp_022d87d0(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10077f18u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u8>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x3c, 30.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    return self;
}
BOTW_EXPORT(0x022d87d0, &ctor_LastBossPostNormalWarp_022d87d0);

void* ctor_LastBossPreNormalWarp_022da178(void* self,
                                          const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007815cu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<u8>(self, 0x46, 0x0u);
    detail::writeField<u8>(self, 0x45, 0x0u);
    detail::writeField<u8>(self, 0x44, 0x0u);
    detail::writeField<f32>(self, 0x40, 30.0f);
    return self;
}
BOTW_EXPORT(0x022da178, &ctor_LastBossPreNormalWarp_022da178);

void* ctor_LastBossRailWarpAction_022db32c(void* self,
                                           const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x80u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100783c8u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeField<u8>(self, 0x7c, 0x0u);
    return self;
}
BOTW_EXPORT(0x022db32c, &ctor_LastBossRailWarpAction_022db32c);

void* ctor_LevelFlyMoveBase_022e15e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xd4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007943cu);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x54));
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x60));
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeField<f32>(self, 0x78, 0.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0xa8));
    detail::writeField<u32>(self, 0xb4, 0x0u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0xb8));
    botw::abi::call<void>(0x02b14ce4u, detail::addOffset(self, 0xc0), self);
    return self;
}
BOTW_EXPORT(0x022e15e8, &ctor_LevelFlyMoveBase_022e15e8);

void* ctor_LevelFlyRise_022e37dc(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10079600u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x28));
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x74));
    return self;
}
BOTW_EXPORT(0x022e37dc, &ctor_LevelFlyRise_022e37dc);

void* ctor_LynelAttackASPlay_022e99d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x168u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007aa74u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x4c, 0x10263910u);
    detail::writeGuestPtr(self, 0x48, 0x10263a00u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<u8>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x54, detail::readField<u32>(self, 0x0));
    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0xc0));
    detail::writeField<u8>(self, 0x134, 0x0u);
    detail::writeField<f32>(self, 0x13c, 0.0f);
    detail::writeField<f32>(self, 0x140, 0.0f);
    detail::writeField<f32>(self, 0x138, 0.0f);
    return self;
}
BOTW_EXPORT(0x022e99d8, &ctor_LynelAttackASPlay_022e99d8);

void* ctor_Mimic_022f611c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x54u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x023fe8ecu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1007c4f0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x28, 0x10263a00u);
    detail::writeGuestPtr(self, 0x2c, 0x10263910u);
    detail::writeGuestPtr(self, 0x30, 0x10263a00u);
    detail::writeGuestPtr(self, 0x34, 0x10263910u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<u32>(self, 0x40, 0xffffffffu);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x50, 0.0f);
    return self;
}
BOTW_EXPORT(0x022f611c, &ctor_Mimic_022f611c);

void* ctor_NpcSwimMove_023222d8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa8u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10086240u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x4c));
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x74, 0.0f);
    detail::writeGuestPtr(self, 0x5c, 0x100860d4u);
    detail::writeGuestPtr(self, 0x58, 0x100860d0u);
    detail::writeGuestPtr(self, 0x68, 0x102ac7f0u);
    detail::writeGuestPtr(self, 0x64, 0x102ac7ecu);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeGuestPtr(self, 0x54, 0x100860ccu);
    detail::writeGuestPtr(self, 0x60, 0x102ac7e8u);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeGuestPtr(self, 0x78, 0x100860d8u);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<u8>(self, 0xa4, 0x1u);
    detail::writeField<f32>(self, 0x98, 1.30900002f);
    detail::writeField<f32>(self, 0x9c, 1.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    return self;
}
BOTW_EXPORT(0x023222d8, &ctor_NpcSwimMove_023222d8);

void* ctor_NpcSwimNavMove_02324fd4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x031162f8u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10086510u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeGuestPtr(self, 0x68, 0x1008635cu);
    detail::writeGuestPtr(self, 0x6c, 0x10086360u);
    detail::writeGuestPtr(self, 0x78, 0x102ac7f0u);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeGuestPtr(self, 0x74, 0x102ac7ecu);
    detail::writeGuestPtr(self, 0x70, 0x102ac7e8u);
    detail::writeGuestPtr(self, 0x64, 0x10086358u);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeGuestPtr(self, 0x88, 0x10086364u);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<f32>(self, 0xb0, 0.0f);
    detail::writeField<u8>(self, 0xb4, 0x1u);
    detail::writeField<f32>(self, 0xa8, 1.30900002f);
    detail::writeField<f32>(self, 0xac, 1.0f);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0xb8));
    return self;
}
BOTW_EXPORT(0x02324fd4, &ctor_NpcSwimNavMove_02324fd4);

void* ctor_NpcTebaFly_02332390(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x10087628u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<u8>(self, 0x68, 0x0u);
    detail::writeField<u8>(self, 0x69, 0x1u);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x6c));
    detail::writeField<f32>(self, 0x78, 0.0f);
    botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x7c));
    return self;
}
BOTW_EXPORT(0x02332390, &ctor_NpcTebaFly_02332390);

void* ctor_PlayerStoleOpen_0235e6a8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02119228u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1008ee14u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    return self;
}
BOTW_EXPORT(0x0235e6a8, &ctor_PlayerStoleOpen_0235e6a8);

void* ctor_PutFromParent_02368860(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x10090af0u);
    detail::writeGuestPtr(self, 0x18, 0x10263910u);
    detail::writeGuestPtr(self, 0x14, 0x10263a00u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x1c));
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<f32>(self, 0xa8, 0.0f);
    detail::writeField<u8>(self, 0xac, 0x0u);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    detail::writeField<f32>(self, 0x9c, -1.0f);
    detail::writeField<u8>(self, 0x9a, 0x0u);
    detail::writeField<f32>(self, 0xa4, 0.0f);
    detail::writeField<u8>(self, 0x99, 0x0u);
    detail::writeField<u8>(self, 0x98, 0x0u);
    return self;
}
BOTW_EXPORT(0x02368860, &ctor_PutFromParent_02368860);

void* ctor_RemainsWaterChaseBulletMove_0237f414(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xa4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0237adb0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100941fcu);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x60, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x5c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<u32>(self, 0x84, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0x98, 1.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<u8>(self, 0xa0, 0x0u);
    return self;
}
BOTW_EXPORT(0x0237f414, &ctor_RemainsWaterChaseBulletMove_0237f414);

void* ctor_RideHorse_0238ae4c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x120u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100965a4u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x5c));
    detail::writeField<f32>(self, 0x108, 1.0f);
    detail::writeField<f32>(self, 0x10c, 0.0f);
    detail::writeField<f32>(self, 0x114, 0.0f);
    detail::writeField<f32>(self, 0x110, 0.0f);
    detail::writeField<f32>(self, 0x118, 0.0f);
    detail::writeField<u8>(self, 0x11c, 0x0u);
    return self;
}
BOTW_EXPORT(0x0238ae4c, &ctor_RideHorse_0238ae4c);

void* ctor_SiteBossAvoid_023bc2d4(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x74u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a0138u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    return self;
}
BOTW_EXPORT(0x023bc2d4, &ctor_SiteBossAvoid_023bc2d4);

void* ctor_SiteBossBowMoveForArrowRain_023bef8c(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a08c0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    return self;
}
BOTW_EXPORT(0x023bef8c, &ctor_SiteBossBowMoveForArrowRain_023bef8c);

void* ctor_SiteBossMove_023cf174(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x7cu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a2e84u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeGuestPtr(self, 0x28, 0x10263910u);
    detail::writeGuestPtr(self, 0x24, 0x10263a00u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x78, 0.0f);
    detail::writeField<f32>(self, 0x74, 0.0f);
    return self;
}
BOTW_EXPORT(0x023cf174, &ctor_SiteBossMove_023cf174);

void* ctor_SiteBossSwordCreateIronPile_023dcbf8(void* self,
                                                const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xc0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100a526cu);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeGuestPtr(self, 0x4c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x50, 0x10263910u);
    detail::writeGuestPtr(self, 0x54, 0x10263a00u);
    detail::writeGuestPtr(self, 0x58, 0x10263910u);
    detail::writeGuestPtr(self, 0x5c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x60, 0x10263910u);
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x64, 0x0u);
    detail::writeField<u8>(self, 0x6e, 0x0u);
    detail::writeField<u8>(self, 0x6c, 0x0u);
    detail::writeField<u8>(self, 0x6d, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<f32>(self, 0xac, 0.0f);
    detail::writeField<f32>(self, 0xa8, 0.0f);
    detail::writeField<f32>(self, 0xb0, 0.0f);
    detail::writeField<f32>(self, 0xb8, 0.0f);
    detail::writeField<f32>(self, 0xb4, 0.0f);
    detail::writeField<f32>(self, 0xbc, 0.0f);
    return self;
}
BOTW_EXPORT(0x023dcbf8, &ctor_SiteBossSwordCreateIronPile_023dcbf8);

void* ctor_SwitchStepSliderConstraint_0241772c(void* self,
                                               const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x84u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100ae7c0u);
    detail::writeField<u32>(self, 0x30, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeGuestPtr(self, 0x34, 0x10263a00u);
    detail::writeGuestPtr(self, 0x38, 0x10263910u);
    detail::writeGuestPtr(self, 0x3c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x40, 0x10263910u);
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x4c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x54, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<u32>(self, 0x58, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x68, 0.0f);
    detail::writeField<u32>(self, 0x60, detail::readField<u32>(self, 0x0));
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<u8>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0x70, 0x0u);
    detail::writeField<f32>(self, 0x78, 0.0f);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x74, 0x0u);
    return self;
}
BOTW_EXPORT(0x0241772c, &ctor_SwitchStepSliderConstraint_0241772c);

void* ctor_TeleportTargetFrontInAir_02422e28(void* self,
                                             const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x50u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeGuestPtr(self, 0xc, 0x100b0d78u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u8>(self, 0x30, 0x0u);
    detail::writeField<u8>(self, 0x32, 0x1u);
    detail::writeField<u8>(self, 0x31, 0x1u);
    detail::writeField<u32>(self, 0x28, 0x1u);
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x48, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x4c, 0.0f);
    return self;
}
BOTW_EXPORT(0x02422e28, &ctor_TeleportTargetFrontInAir_02422e28);

void* ctor_TornadoMove_0242d40c(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x88u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100b3400u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x44, 0.0f);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeField<f32>(self, 0x78, 0.0f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<u32>(self, 0x84, 0x0u);
    return self;
}
BOTW_EXPORT(0x0242d40c, &ctor_TornadoMove_0242d40c);

void* ctor_ZoraSurfing_0246fee0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x138u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x100beb18u);
    botw::abi::call<void>(0x033a5e34u, detail::addOffset(self, 0x10));
    detail::writeField<u32>(self, 0x58, 0x3u);
    detail::writeField<u8>(self, 0x5c, 0x1u);
    detail::writeField<u8>(self, 0x5d, 0x1u);
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x68, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<u32>(self, 0x80, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    detail::writeField<u32>(self, 0xa8, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0xac, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeField<u32>(self, 0xb4, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    detail::writeField<u32>(self, 0xbc, 0x0u);
    detail::writeField<u32>(self, 0xb8, 0x0u);
    detail::writeField<u32>(self, 0xb0, 0x0u);
    detail::writeGuestPtr(self, 0xc0, 0x10263a00u);
    detail::writeGuestPtr(self, 0xc4, 0x10263910u);
    detail::writeGuestPtr(self, 0xc8, 0x10263a00u);
    detail::writeGuestPtr(self, 0xcc, 0x10263910u);
    detail::writeField<u32>(self, 0xd0, 0x0u);
    detail::writeGuestPtr(self, 0xd4, 0x10263a00u);
    detail::writeGuestPtr(self, 0xd8, 0x10263910u);
    botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0xdc));
    detail::writeField<f32>(self, 0xfc, 0.0f);
    detail::writeField<f32>(self, 0x104, 0.0f);
    detail::writeGuestPtr(self, 0xec, 0x100be958u);
    detail::writeGuestPtr(self, 0xe8, 0x100be954u);
    detail::writeGuestPtr(self, 0xf8, 0x102ac7f0u);
    detail::writeGuestPtr(self, 0xf4, 0x102ac7ecu);
    detail::writeField<f32>(self, 0x100, 0.0f);
    detail::writeGuestPtr(self, 0xe4, 0x100be950u);
    detail::writeGuestPtr(self, 0xf0, 0x102ac7e8u);
    detail::writeField<f32>(self, 0x10c, 0.0f);
    detail::writeGuestPtr(self, 0x108, 0x100be95cu);
    detail::writeField<f32>(self, 0x114, 0.0f);
    detail::writeField<f32>(self, 0x110, 0.0f);
    detail::writeField<f32>(self, 0x118, 0.0f);
    detail::writeField<f32>(self, 0x130, 0.0f);
    detail::writeField<u8>(self, 0x134, 0x1u);
    detail::writeField<f32>(self, 0x12c, 1.0f);
    detail::writeField<f32>(self, 0x128, 1.30900002f);
    detail::writeField<u8>(self, 0x135, 0x0u);
    return self;
}
BOTW_EXPORT(0x0246fee0, &ctor_ZoraSurfing_0246fee0);

void* ctor_CameraEventMultiTalk_02bbdbb4(void* self,
                                         const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x250u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02ba8bf0u, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101b767cu);
    detail::writeGuestPtr(self, 0x14, 0x101b77f4u);
    detail::writeField<u32>(self, 0x28, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x2c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<u32>(self, 0x30, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<u32>(self, 0x3c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x40, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x44, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x48, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x4c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    detail::writeField<u32>(self, 0x50, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0x64, 0.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x68));
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x80), 0x15cu);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x80), 0x3u, 0x74u, 0x2e566b0u);
    detail::writeField<u32>(self, 0x1f8, 0x0u);
    detail::writeField<u32>(self, 0x1ec, 0x0u);
    detail::writeField<u32>(self, 0x1e0, 0x0u);
    detail::writeField<u32>(self, 0x1f4, 0x0u);
    detail::writeField<u32>(self, 0x1f0, 0x0u);
    detail::writeField<u32>(self, 0x1dc, 0x0u);
    detail::writeField<u32>(self, 0x1e8, 0x0u);
    detail::writeField<u32>(self, 0x1e4, 0x0u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x1fc), 0x3cu);
    botw::abi::call<void>(0x0420cbd8u, detail::addOffset(self, 0x1fc), 0x3u, 0x14u, 0x2bc0040u);
    detail::writeField<f32>(self, 0x248, 0.0f);
    detail::writeField<f32>(self, 0x23c, 0.0f);
    detail::writeField<f32>(self, 0x240, 0.0f);
    detail::writeField<f32>(self, 0x238, 0.0f);
    detail::writeField<f32>(self, 0x244, 0.0f);
    botw::abi::call<void>(0x02bbdb54u, detail::addOffset(self, 0x24c));
    return self;
}
BOTW_EXPORT(0x02bbdbb4, &ctor_CameraEventMultiTalk_02bbdbb4);

void* ctor_CameraFinder_02bce4f0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xacu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeGuestPtr(self, 0x14, 0x101b9be0u);
    detail::writeGuestPtr(self, 0xc, 0x101b9bf0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x54, 0.0f);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x60));
    detail::writeField<u32>(self, 0x9c, 0x0u);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x80, 0x0u);
    detail::writeField<u32>(self, 0xa4, 0x0u);
    detail::writeField<u32>(self, 0x94, 0x0u);
    detail::writeField<u8>(self, 0xa8, 0x0u);
    detail::writeField<u32>(self, 0x84, 0x0u);
    detail::writeField<u32>(self, 0x88, 0x0u);
    detail::writeField<u8>(self, 0xa9, 0x0u);
    detail::writeField<u32>(self, 0x98, 0x0u);
    detail::writeField<u32>(self, 0xa0, 0x0u);
    detail::writeField<u32>(self, 0x7c, 0x0u);
    detail::writeField<u32>(self, 0x90, 0x0u);
    return self;
}
BOTW_EXPORT(0x02bce4f0, &ctor_CameraFinder_02bce4f0);

void* ctor_CameraShieldSurfing_02be5c28(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1c4u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101bbfb0u);
    detail::writeGuestPtr(self, 0x14, 0x101bbfa0u);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x40));
    detail::writeField<f32>(self, 0x58, 1.0f);
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x68, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0xf8, 0x0u);
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x114, 0x0u);
    detail::writeField<f32>(self, 0xd8, 0.0f);
    detail::writeField<f32>(self, 0xb4, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<f32>(self, 0xc0, 0.0f);
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<u32>(self, 0xfc, 0x0u);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<u32>(self, 0x110, 0x0u);
    detail::writeField<f32>(self, 0xa4, 0.0f);
    detail::writeField<f32>(self, 0xac, 0.0f);
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<u32>(self, 0x10c, 0x0u);
    detail::writeField<f32>(self, 0xb8, 0.0f);
    detail::writeField<u32>(self, 0x120, 0x0u);
    detail::writeField<u32>(self, 0xf0, 0x0u);
    detail::writeField<u32>(self, 0xdc, 0x0u);
    detail::writeField<f32>(self, 0xcc, 0.0f);
    detail::writeField<u32>(self, 0xec, 0x0u);
    detail::writeField<u32>(self, 0x11c, 0x0u);
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<f32>(self, 0xbc, 0.0f);
    detail::writeField<f32>(self, 0xc8, 0.0f);
    detail::writeField<f32>(self, 0xb0, 0.0f);
    detail::writeField<u32>(self, 0xe0, 0x0u);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    detail::writeField<f32>(self, 0xc4, 0.0f);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<u32>(self, 0x104, 0x0u);
    detail::writeField<u32>(self, 0x124, 0x0u);
    detail::writeField<u32>(self, 0xf4, 0x0u);
    detail::writeField<f32>(self, 0xd4, 0.0f);
    detail::writeField<u32>(self, 0x108, 0x0u);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0x118, 0x0u);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<f32>(self, 0xa8, 0.0f);
    detail::writeField<f32>(self, 0xd0, 0.0f);
    detail::writeField<u32>(self, 0x128, 0x0u);
    detail::writeField<u32>(self, 0x12c, 0x0u);
    detail::writeField<u32>(self, 0x130, 0x0u);
    detail::writeField<u32>(self, 0x134, 0x0u);
    detail::writeField<u32>(self, 0x138, 0x0u);
    detail::writeField<u32>(self, 0x13c, 0x0u);
    detail::writeField<u32>(self, 0x140, 0x0u);
    detail::writeField<u32>(self, 0x144, 0x0u);
    detail::writeField<u32>(self, 0x148, 0x0u);
    detail::writeField<u32>(self, 0x14c, 0x0u);
    detail::writeField<u32>(self, 0x150, 0x0u);
    detail::writeField<u32>(self, 0x154, 0x0u);
    detail::writeField<u32>(self, 0x158, 0x0u);
    detail::writeField<u32>(self, 0x15c, 0x0u);
    detail::writeField<u32>(self, 0x160, 0x0u);
    botw::abi::call<void>(0x02be5b44u, detail::addOffset(self, 0x164));
    detail::writeField<f32>(self, 0x1b4, 0.0f);
    detail::writeField<f32>(self, 0x1ac, 0.0f);
    detail::writeField<f32>(self, 0x1b0, 0.0f);
    detail::writeField<f32>(self, 0x1bc, 0.0f);
    detail::writeField<f32>(self, 0x1b8, 0.0f);
    botw::abi::call<void>(0x02be5bc8u, detail::addOffset(self, 0x1c0));
    botw::abi::call<void>(0x02be5bc8u, detail::addOffset(self, 0x1c1));
    detail::writeField<u8>(self, 0x1c2, 0x6u);
    return self;
}
BOTW_EXPORT(0x02be5c28, &ctor_CameraShieldSurfing_02be5c28);

void* ctor_CameraWakeboard_02bf2d24(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x1ecu);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02b8f3fcu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101bcd34u);
    detail::writeGuestPtr(self, 0x14, 0x101bcd24u);
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x02c11290u, detail::addOffset(self, 0x40));
    detail::writeField<f32>(self, 0x58, 1.0f);
    detail::writeField<u32>(self, 0x5c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x60, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x64, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x68, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x6c, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x70, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x74, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x78, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<f32>(self, 0xb8, 0.0f);
    detail::writeField<u32>(self, 0x7c, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x100, 0x0u);
    detail::writeField<f32>(self, 0xe0, 0.0f);
    detail::writeField<f32>(self, 0x9c, 0.0f);
    detail::writeField<f32>(self, 0xd4, 0.0f);
    detail::writeField<u32>(self, 0xfc, 0x0u);
    detail::writeField<f32>(self, 0xcc, 0.0f);
    detail::writeField<f32>(self, 0xb4, 0.0f);
    detail::writeField<f32>(self, 0x94, 0.0f);
    detail::writeField<u32>(self, 0xf8, 0x0u);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0xc4, 0.0f);
    detail::writeField<f32>(self, 0xc0, 0.0f);
    detail::writeField<u32>(self, 0xe4, 0x0u);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    detail::writeField<u32>(self, 0x150, 0x0u);
    detail::writeField<u32>(self, 0x140, 0x0u);
    detail::writeField<f32>(self, 0xd8, 0.0f);
    detail::writeField<f32>(self, 0xd0, 0.0f);
    detail::writeField<u32>(self, 0x13c, 0x0u);
    detail::writeField<u32>(self, 0x14c, 0x0u);
    detail::writeField<u32>(self, 0xec, 0x0u);
    detail::writeField<u32>(self, 0xf0, 0x0u);
    detail::writeField<u32>(self, 0x110, 0x0u);
    detail::writeField<u32>(self, 0x118, 0x0u);
    detail::writeField<f32>(self, 0x90, 0.0f);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<u32>(self, 0x11c, 0x0u);
    detail::writeField<u32>(self, 0x114, 0x0u);
    detail::writeField<u32>(self, 0xf4, 0x0u);
    detail::writeField<f32>(self, 0xb0, 0.0f);
    detail::writeField<u32>(self, 0x154, 0x0u);
    detail::writeField<u32>(self, 0x144, 0x0u);
    detail::writeField<f32>(self, 0xa4, 0.0f);
    detail::writeField<f32>(self, 0xc8, 0.0f);
    detail::writeField<u32>(self, 0x138, 0x0u);
    detail::writeField<u32>(self, 0x148, 0x0u);
    detail::writeField<f32>(self, 0xa8, 0.0f);
    detail::writeField<u32>(self, 0x104, 0x0u);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<f32>(self, 0xa0, 0.0f);
    detail::writeField<f32>(self, 0xdc, 0.0f);
    detail::writeField<f32>(self, 0x98, 0.0f);
    detail::writeField<u32>(self, 0x158, 0x0u);
    detail::writeField<u32>(self, 0x134, 0x0u);
    detail::writeField<u32>(self, 0x10c, 0x0u);
    detail::writeField<u32>(self, 0x120, 0x0u);
    detail::writeField<u32>(self, 0x15c, 0x0u);
    detail::writeField<u32>(self, 0x130, 0x0u);
    detail::writeField<f32>(self, 0xbc, 0.0f);
    detail::writeField<f32>(self, 0xac, 0.0f);
    detail::writeField<u32>(self, 0x160, 0x0u);
    detail::writeField<u32>(self, 0x12c, 0x0u);
    detail::writeField<u32>(self, 0x108, 0x0u);
    detail::writeField<u32>(self, 0x124, 0x0u);
    detail::writeField<u32>(self, 0x164, 0x0u);
    detail::writeField<u32>(self, 0x128, 0x0u);
    detail::writeField<u32>(self, 0x17c, 0x0u);
    detail::writeField<u32>(self, 0x168, 0x0u);
    detail::writeField<u32>(self, 0x178, 0x0u);
    detail::writeField<u32>(self, 0x16c, 0x0u);
    detail::writeField<u32>(self, 0x174, 0x0u);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<u32>(self, 0x170, 0x0u);
    botw::abi::call<void>(0x02bf2c34u, detail::addOffset(self, 0x180));
    detail::writeField<f32>(self, 0x1d4, 0.0f);
    detail::writeField<f32>(self, 0x1e0, 0.0f);
    detail::writeField<f32>(self, 0x1dc, 0.0f);
    detail::writeField<f32>(self, 0x1e4, 0.0f);
    detail::writeField<f32>(self, 0x1d8, 0.0f);
    botw::abi::call<void>(0x02bf2cc4u, detail::addOffset(self, 0x1e8));
    botw::abi::call<void>(0x02bf2cc4u, detail::addOffset(self, 0x1e9));
    detail::writeField<u8>(self, 0x1ea, 0x5u);
    return self;
}
BOTW_EXPORT(0x02bf2d24, &ctor_CameraWakeboard_02bf2d24);

void* ctor_PlayerRideHorse_02cc2874(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0xb0u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101d6c10u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x10), 0x14u);
    botw::abi::call<void>(0x04211384u, detail::addOffset(self, 0x24), 0x14u);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x44, 0x0u);
    detail::writeField<u32>(self, 0x40, 0x0u);
    detail::writeField<u32>(self, 0x4c, 0x0u);
    detail::writeField<u32>(self, 0x48, 0x0u);
    detail::writeField<u32>(self, 0x54, 0x0u);
    detail::writeField<u32>(self, 0x50, 0x0u);
    detail::writeField<f32>(self, 0x5c, 0.0f);
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<f32>(self, 0x64, 0.075000003f);
    detail::writeField<f32>(self, 0x68, 0.150000006f);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0x7c, 0.0f);
    detail::writeField<f32>(self, 0x70, 0.0f);
    detail::writeField<f32>(self, 0x74, 2.0f);
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<u32>(self, 0x78, 0x0u);
    detail::writeField<f32>(self, 0x84, 0.0f);
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<u32>(self, 0x90, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0x94, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u32>(self, 0x98, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<u32>(self, 0x9c, detail::readGlobal<u32>(0x10549dd0u));
    detail::writeField<u32>(self, 0xa0, detail::readGlobal<u32>(0x10549dd4u));
    detail::writeField<u8>(self, 0xac, 0x0u);
    detail::writeField<u32>(self, 0xa4, detail::readGlobal<u32>(0x10549dd8u));
    detail::writeField<f32>(self, 0xa8, 0.0f);
    detail::writeField<u8>(self, 0xad, 0x0u);
    return self;
}
BOTW_EXPORT(0x02cc2874, &ctor_PlayerRideHorse_02cc2874);

void* ctor_PlayerZoraRide_02cfc550(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x34u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x02c6430cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x101ddf44u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u8>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, -1.0f);
    return self;
}
BOTW_EXPORT(0x02cfc550, &ctor_PlayerZoraRide_02cfc550);

void* ctor_DefTurnAction_032c07e8(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102a7274u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x20, 0x10263910u);
    detail::writeGuestPtr(self, 0x1c, 0x10263a00u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    return self;
}
BOTW_EXPORT(0x032c07e8, &ctor_DefTurnAction_032c07e8);

void* ctor_NPCTurnAction_033281ac(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x44u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102b1254u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeGuestPtr(self, 0x1c, 0x10263910u);
    detail::writeGuestPtr(self, 0x18, 0x10263a00u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<f32>(self, 0x28, 0.0f);
    detail::writeField<f32>(self, 0x24, 0.0f);
    detail::writeField<f32>(self, 0x2c, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    return self;
}
BOTW_EXPORT(0x033281ac, &ctor_NPCTurnAction_033281ac);

void* ctor_PlayerSlippingDown_03348af0(void* self, const ksys::act::ai::ActionBase::InitArg* arg) {
    if (!self) {
        self = detail::allocObject(0x48u);
        if (!self) {
            return nullptr;
        }
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x102b47ccu);
    detail::writeField<u32>(self, 0x14, 0x0u);
    detail::writeField<u32>(self, 0x10, 0x0u);
    detail::writeField<u32>(self, 0x1c, 0x0u);
    detail::writeField<u32>(self, 0x18, 0x0u);
    detail::writeField<u32>(self, 0x24, 0x0u);
    detail::writeField<u32>(self, 0x20, 0x0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    detail::writeField<u32>(self, 0x28, 0x0u);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, 0.0f);
    detail::writeField<f32>(self, 0x40, 0.0f);
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, 0.0f);
    detail::writeField<f32>(self, 0x38, -1.0f);
    detail::writeField<u8>(self, 0x44, 0x0u);
    detail::writeField<f32>(self, 0x3c, 0.0f);
    return self;
}
BOTW_EXPORT(0x03348af0, &ctor_PlayerSlippingDown_03348af0);
} // namespace uking::action
