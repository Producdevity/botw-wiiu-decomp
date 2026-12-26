// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void dtor_AppearFollowChallenge_02067b38(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x2c8), 0x11u, 0x4cu, 0x206a704u);
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(self, 0x18), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02067b38, &dtor_AppearFollowChallenge_02067b38);

void dtor_CollaboShootingStarAreaTag_020704c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020704c0, &dtor_CollaboShootingStarAreaTag_020704c0);

void dtor_DgnObjDlcGondolaCreateTag_02074b98(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x69c));
    detail::writeField<u32>(self, 0x684, 0xffffffffu);
    detail::writeField<u32>(self, 0x690, 0x0u);
    detail::writeField<u32>(self, 0x688, 0xffffffffu);
    detail::writeField<u32>(self, 0x68c, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x678));
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x670));
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x648), 0x5u, 0x8u, 0x2075c04u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02074b98, &dtor_DgnObjDlcGondolaCreateTag_02074b98);

void dtor_EquipedDeadlyBlowWeapon_02077f68(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02077f68, &dtor_EquipedDeadlyBlowWeapon_02077f68);

void dtor_ExpandSensorSlowly_020791f8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0362a47cu, detail::addOffset(self, 0x24), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020791f8, &dtor_ExpandSensorSlowly_020791f8);

void dtor_FollowIgniteToBonePos_0207b0a8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02092ee4u, detail::addOffset(self, 0x70), 0x2u);
    botw::abi::call<void>(0x020eba44u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0207b0a8, &dtor_FollowIgniteToBonePos_0207b0a8);

void dtor_MotorcycleRiddenByPlayer_02083d90(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x1000fbd8u);
    botw::abi::call<void>(0x03177798u, detail::addOffset(self, 0x68));
    detail::writeGuestPtr(self, 0xec, 0x1000f900u);
    botw::abi::call<void>(0x03177798u, detail::addOffset(self, 0x68));
    botw::abi::call<void>(0x03176280u, detail::addOffset(self, 0x78), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02083d90, &dtor_MotorcycleRiddenByPlayer_02083d90);

void dtor_PriestBossAimBeam_02088d2c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b12214u, detail::addOffset(self, 0x40), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02088d2c, &dtor_PriestBossAimBeam_02088d2c);

void dtor_PriestBossSideMove_0209038c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0209038c, &dtor_PriestBossSideMove_0209038c);

void dtor_PriestBossSlowWarpMove_02090918(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02090918, &dtor_PriestBossSlowWarpMove_02090918);

void dtor_SandwichDetectionAreaTag_02090cb8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02090cb8, &dtor_SandwichDetectionAreaTag_02090cb8);

void dtor_SandwichDetectionAreaTagSimple_0209136c(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0209136c, &dtor_SandwichDetectionAreaTagSimple_0209136c);

void dtor_WindControlLength_02093e1c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0362b074u, detail::addOffset(self, 0xac), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x28), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02093e1c, &dtor_WindControlLength_02093e1c);

void dtor_AirOctaMoveBase_020ba87c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xd8), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x64), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020ba87c, &dtor_AirOctaMoveBase_020ba87c);

void dtor_AlertNearbyEnemies_020bef28(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x60));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x54));
    botw::abi::call<void>(0x02357290u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020bef28, &dtor_AlertNearbyEnemies_020bef28);

void dtor_AnimalASPlayWithLegTurn_020c1d2c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xc8), 0x2u);
    botw::abi::call<void>(0x021e7c20u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020c1d2c, &dtor_AnimalASPlayWithLegTurn_020c1d2c);

void dtor_AnimalLegTurnAutoSpeed_020c4914(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xc8), 0x2u);
    botw::abi::call<void>(0x021e7c20u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020c4914, &dtor_AnimalLegTurnAutoSpeed_020c4914);

void dtor_AnmDamage_020ce3b4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020ce3b4, &dtor_AnmDamage_020ce3b4);

void dtor_AnmDrivenHoverBase_020cf58c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x24), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020cf58c, &dtor_AnmDrivenHoverBase_020cf58c);

void dtor_AnmUpDownMove_020d37f0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x30), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020d37f0, &dtor_AnmUpDownMove_020d37f0);

void dtor_AreaActorObserve_020dc814(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1001b7ccu);
    botw::abi::call<void>(0x0327fc84u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020dc814, &dtor_AreaActorObserve_020dc814);

void dtor_AreaActorObserveByGroup_020dcc70(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1001ba3cu);
    botw::abi::call<void>(0x0327fc84u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020dcc70, &dtor_AreaActorObserveByGroup_020dcc70);

void dtor_AreaFireObserve_020ddfec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029f538u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020ddfec, &dtor_AreaFireObserve_020ddfec);

void dtor_AreaLocation_020df2d4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x148));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020df2d4, &dtor_AreaLocation_020df2d4);

void dtor_ArrowShootHoming_020e12e4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020e12e4, &dtor_ArrowShootHoming_020e12e4);

void dtor_ArrowShootMoveForLargeObject_020e8410(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020e8410, &dtor_ArrowShootMoveForLargeObject_020e8410);

void dtor_ArrowShootMoveWithStickOffset_020e8d7c(ksys::act::ai::ActionBase* self,
                                                 s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020e8d7c, &dtor_ArrowShootMoveWithStickOffset_020e8d7c);

void dtor_ArrowSkyShootMove_020e9284(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020e9284, &dtor_ArrowSkyShootMove_020e9284);

void dtor_AscendingCurrent_020ea5bc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x1001d4dcu);
    botw::abi::call<void>(0x020ea578u, self);
    botw::abi::call<void>(0x03670340u, detail::addOffset(self, 0x14), 0x0u);
    botw::abi::call<void>(0x0366fea8u, detail::addOffset(self, 0x14), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020ea5bc, &dtor_AscendingCurrent_020ea5bc);

void dtor_AwarenessShareOnePartsASPlay_020f6ed8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x48));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x3c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020f6ed8, &dtor_AwarenessShareOnePartsASPlay_020f6ed8);

void dtor_BackSwim_020fda44(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x020fda44, &dtor_BackSwim_020fda44);

void dtor_BasicSignalEnemyForceNotice_02106914(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x34));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x02106f70u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02106914, &dtor_BasicSignalEnemyForceNotice_02106914);

void dtor_BattleHover_0210f064(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x022316e4u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0210f064, &dtor_BattleHover_0210f064);

void dtor_BattleWalk_021107bc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021107bc, &dtor_BattleWalk_021107bc);

void dtor_BeamNeckSpin_02112af8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b13690u, detail::addOffset(self, 0x64), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02112af8, &dtor_BeamNeckSpin_02112af8);

void dtor_BeamosStaticBeam_02113248(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b13690u, detail::addOffset(self, 0x54), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02113248, &dtor_BeamosStaticBeam_02113248);

void dtor_BeeAttack_02113c78(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x84), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02113c78, &dtor_BeeAttack_02113c78);

void dtor_BindActionForManyActor_021174c8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x94));
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021174c8, &dtor_BindActionForManyActor_021174c8);

void dtor_BindParentAction_02118940(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02118940, &dtor_BindParentAction_02118940);

void dtor_BirdEscape_021196ec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x44), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021196ec, &dtor_BirdEscape_021196ec);

void dtor_Bolt_0211cdd4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeField<u32>(self, 0x2c, 0xffffffffu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x34, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x20));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0211cdd4, &dtor_Bolt_0211cdd4);

void dtor_BowArrowHold_02121da8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02121da8, &dtor_BowArrowHold_02121da8);

void dtor_BowArrowReload_021224e4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021224e4, &dtor_BowArrowReload_021224e4);

void dtor_BowArrowShoot_02122ce8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02122ce8, &dtor_BowArrowShoot_02122ce8);

void dtor_BowChildCreate_021269b8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021269b8, &dtor_BowChildCreate_021269b8);

void dtor_BurnDamage_0213057c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0213057c, &dtor_BurnDamage_0213057c);

void dtor_CapturedActElectricParalyisis_021318e8(ksys::act::ai::ActionBase* self,
                                                 s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021318e8, &dtor_CapturedActElectricParalyisis_021318e8);

void dtor_CapturedActKnockBack_021325b8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021325b8, &dtor_CapturedActKnockBack_021325b8);

void dtor_Carried_021329d8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x10029498u);
    botw::abi::call<void>(0x02b1b0dcu, detail::addOffset(self, 0xa8));
    botw::abi::call<void>(0x02b1b04cu, detail::addOffset(self, 0xa8), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x54), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x38));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021329d8, &dtor_Carried_021329d8);

void dtor_ChemicalElectricWaterBall_0213f498(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xd8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xc0));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x78));
    botw::abi::call<void>(0x0213ee34u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0213f498, &dtor_ChemicalElectricWaterBall_0213f498);

void dtor_Chemicalward_02143ebc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x60), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02143ebc, &dtor_Chemicalward_02143ebc);

void dtor_CreateActorInAreaBasic_0214a04c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x3c), 0x3u, 0x8u, 0x214ab48u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0214a04c, &dtor_CreateActorInAreaBasic_0214a04c);

void dtor_DemoBeastGanonGrudgeDrop_02153d90(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02153d90, &dtor_DemoBeastGanonGrudgeDrop_02153d90);

void dtor_DemoCookPotCook_02155178(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x84), 0x5u, 0x20u, 0x39883bcu);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x64), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x44), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x24), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02155178, &dtor_DemoCookPotCook_02155178);

void dtor_DemoFindPlayer_021574c4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021574c4, &dtor_DemoFindPlayer_021574c4);

void dtor_DemoTurnToActor_0215aac0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x44));
    botw::abi::call<void>(0x03117f30u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0215aac0, &dtor_DemoTurnToActor_0215aac0);

void dtor_DieAnmDropWeapon_021601c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021601c0, &dtor_DieAnmDropWeapon_021601c0);

void dtor_DieAnmKnockBack_02160644(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02160644, &dtor_DieAnmKnockBack_02160644);

void dtor_DragonFixPlacement_021691f8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021691f8, &dtor_DragonFixPlacement_021691f8);

void dtor_DragonFollow_0216a388(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x8a4), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x888));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x804));
    detail::writeField<u32>(self, 0x7e8, 0xffffffffu);
    detail::writeField<u32>(self, 0x7f4, 0x0u);
    detail::writeField<u32>(self, 0x7ec, 0xffffffffu);
    detail::writeField<u32>(self, 0x7f0, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x7dc));
    botw::abi::call<void>(0x02067b38u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0216a388, &dtor_DragonFollow_0216a388);

void dtor_DropWeapon_02170b0c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02170b0c, &dtor_DropWeapon_02170b0c);

void dtor_DrowningDeath_02171c2c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x18), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02171c2c, &dtor_DrowningDeath_02171c2c);

void dtor_DungeonEntranceASPlay_0217204c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0217204c, &dtor_DungeonEntranceASPlay_0217204c);

void dtor_ElectricAttack_0217e8d4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x10037bf4u);
    botw::abi::call<void>(0x0217e814u, self);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0217e8d4, &dtor_ElectricAttack_0217e8d4);

void dtor_ElectricBlownOff_0217fca0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x10037e64u);
    botw::abi::call<void>(0x0217fbe0u, self);
    botw::abi::call<void>(0x0211bb00u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0217fca0, &dtor_ElectricBlownOff_0217fca0);

void dtor_EnemyFortressChatCall_02184c00(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xa4));
    botw::abi::call<void>(0x021866a8u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02184c00, &dtor_EnemyFortressChatCall_02184c00);

void dtor_EnemyFortressChatSpeak_02185ecc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xf8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xd8));
    detail::writeField<u32>(self, 0xc0, 0xffffffffu);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    detail::writeField<u32>(self, 0xc4, 0xffffffffu);
    detail::writeField<u32>(self, 0xc8, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xb4));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xa4));
    botw::abi::call<void>(0x021866a8u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02185ecc, &dtor_EnemyFortressChatSpeak_02185ecc);

void dtor_EnemyFortressChatTalk_021866a8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x78));
    detail::writeField<u32>(self, 0x68, 0x0u);
    detail::writeField<u32>(self, 0x6c, 0x0u);
    detail::writeField<u32>(self, 0x64, 0xffffffffu);
    detail::writeField<u32>(self, 0x60, 0xffffffffu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x54));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x44));
    detail::writeField<u32>(self, 0x34, 0x0u);
    detail::writeField<u32>(self, 0x38, 0x0u);
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x2c, 0xffffffffu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x20));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021866a8, &dtor_EnemyFortressChatTalk_021866a8);

void dtor_EnemyFortressChatTurn_021878b0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xbc));
    botw::abi::call<void>(0x02185210u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021878b0, &dtor_EnemyFortressChatTurn_021878b0);

void dtor_EnemyFortressSimpleAction_02188144(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x34));
    botw::abi::call<void>(0x022254ecu, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02188144, &dtor_EnemyFortressSimpleAction_02188144);

void dtor_EquipDisplay_0218be7c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x10));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0218be7c, &dtor_EquipDisplay_0218be7c);

void dtor_EquipDisplayCreate_0218cae4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x58));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0218cae4, &dtor_EquipDisplayCreate_0218cae4);

void dtor_EquipedASPlay_0218e310(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0218e310, &dtor_EquipedASPlay_0218e310);

void dtor_EquipedChemicalWeapon_0218e6b0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0218e6b0, &dtor_EquipedChemicalWeapon_0218e6b0);

void dtor_EquipedDefaultWindWeapon_0219062c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0219062c, &dtor_EquipedDefaultWindWeapon_0219062c);

void dtor_EquipedQuiver_02190914(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02190914, &dtor_EquipedQuiver_02190914);

void dtor_EquipedRod_02191408(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02191408, &dtor_EquipedRod_02191408);

void dtor_EquipedWithScale_021952e0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021952e0, &dtor_EquipedWithScale_021952e0);

void dtor_EquipHornUseBase_021955e4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021955e4, &dtor_EquipHornUseBase_021955e4);

void dtor_Escape_02195ec4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02195ec4, &dtor_Escape_02195ec4);

void dtor_EventBind_0219ab28(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x64), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x48));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0219ab28, &dtor_EventBind_0219ab28);

void dtor_EventCreateParaShawlSetToPlayer_021a043c(ksys::act::ai::ActionBase* self,
                                                   s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021a043c, &dtor_EventCreateParaShawlSetToPlayer_021a043c);

void dtor_EventHoverNullASPlay_021a7364(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x28), 0x2u);
    botw::abi::call<void>(0x021aabd8u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021a7364, &dtor_EventHoverNullASPlay_021a7364);

void dtor_EventPickOutFromPorch_021add2c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021add2c, &dtor_EventPickOutFromPorch_021add2c);

void dtor_EventSendCatchWeaponMsgToPlayer_021b9360(ksys::act::ai::ActionBase* self,
                                                   s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x20));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021b9360, &dtor_EventSendCatchWeaponMsgToPlayer_021b9360);

void dtor_ExpandSensor_021cbc8c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0362a47cu, detail::addOffset(self, 0x20), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021cbc8c, &dtor_ExpandSensor_021cbc8c);

void dtor_ExplodeReserved_021cd600(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021cd600, &dtor_ExplodeReserved_021cd600);

void dtor_FloatDrownDeath_021d4278(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x20), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021d4278, &dtor_FloatDrownDeath_021d4278);

void dtor_FloatWait_021d4898(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021d4898, &dtor_FloatWait_021d4898);

void dtor_FlyingCharacterFreeFallBase_021d81a8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x48), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021d81a8, &dtor_FlyingCharacterFreeFallBase_021d81a8);

void dtor_FlyMove_021da230(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x84), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021da230, &dtor_FlyMove_021da230);

void dtor_FollowIgniteToSelfPos_021dc818(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0244412cu, detail::addOffset(self, 0x4c), 0x2u);
    botw::abi::call<void>(0x020eba44u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021dc818, &dtor_FollowIgniteToSelfPos_021dc818);

void dtor_ForbidComeback_021dcbec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021dcbec, &dtor_ForbidComeback_021dcbec);

void dtor_ForkAlwaysHoverTurn_021e52e8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x80), 0x2u);
    botw::abi::call<void>(0x021e703cu, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021e52e8, &dtor_ForkAlwaysHoverTurn_021e52e8);

void dtor_ForkASHoldLegTurn_021e9bcc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xb4), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021e9bcc, &dtor_ForkASHoldLegTurn_021e9bcc);

void dtor_ForkCapsuleWindFollow_021f84ec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x1004f96cu);
    botw::abi::call<void>(0x0362aee8u, detail::addOffset(self, 0x20), 0x0u);
    botw::abi::call<void>(0x0362b074u, detail::addOffset(self, 0x20), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021f84ec, &dtor_ForkCapsuleWindFollow_021f84ec);

void dtor_ForkDisableContact_021fa658(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x10), 0x5u, 0x8u, 0x21fb31cu);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021fa658, &dtor_ForkDisableContact_021fa658);

void dtor_ForkDisableContactByPreAS_021fb3fc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x74), 0x5u, 0x8u, 0x21fb944u);
    botw::abi::call<void>(0x021fa658u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x021fb3fc, &dtor_ForkDisableContactByPreAS_021fb3fc);

void dtor_ForkForceIgniteCarriedActor_02206014(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02443aa4u, detail::addOffset(self, 0x1c), 0x2u);
    botw::abi::call<void>(0x0221d998u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02206014, &dtor_ForkForceIgniteCarriedActor_02206014);

void dtor_ForkFourFootActorLustGrass_02206604(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x60), 0x4u, 0x20u, 0x39883bcu);
    botw::abi::call<void>(0x0200bfecu, detail::addOffset(self, 0x20), 0x4u, 0x8u, 0x2206b24u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02206604, &dtor_ForkFourFootActorLustGrass_02206604);

void dtor_ForkGanonAscendingCreateManage_022072b0(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeField<u32>(self, 0x30, 0xffffffffu);
    detail::writeField<u32>(self, 0x3c, 0x0u);
    detail::writeField<u32>(self, 0x34, 0xffffffffu);
    detail::writeField<u32>(self, 0x38, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x24));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022072b0, &dtor_ForkGanonAscendingCreateManage_022072b0);

void dtor_ForkGanonBeastBeamShoot_02208194(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b13690u, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02208194, &dtor_ForkGanonBeastBeamShoot_02208194);

void dtor_ForkGanonBeastHeadBarrier_02208854(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x34));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02208854, &dtor_ForkGanonBeastHeadBarrier_02208854);

void dtor_ForkHoverKeepRotateTurn_0220e4b8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x4c), 0x2u);
    botw::abi::call<void>(0x02210130u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0220e4b8, &dtor_ForkHoverKeepRotateTurn_0220e4b8);

void dtor_ForkIgniteCarriedActor_0220e858(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02443aa4u, detail::addOffset(self, 0x18), 0x2u);
    botw::abi::call<void>(0x0221d998u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0220e858, &dtor_ForkIgniteCarriedActor_0220e858);

void dtor_ForkKnockBackNoRot_02210b60(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02210b60, &dtor_ForkKnockBackNoRot_02210b60);

void dtor_ForkNoWeaponAttackBase_022176f0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x38), 0x3u, 0x8u, 0x2217ed8u, 0x0u);
    botw::abi::call<void>(0x021f5e78u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022176f0, &dtor_ForkNoWeaponAttackBase_022176f0);

void dtor_ForkOctarockEnterReloadWig_02218ea4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02443aa4u, detail::addOffset(self, 0x20), 0x2u);
    botw::abi::call<void>(0x0221d998u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02218ea4, &dtor_ForkOctarockEnterReloadWig_02218ea4);

void dtor_ForkSeparateThreeASPart_0221bf28(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x48), 0x2u, 0x20u, 0x39883bcu,
                          0x0u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x28), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0221bf28, &dtor_ForkSeparateThreeASPart_0221bf28);

void dtor_ForkSeqNoWeaponAttack_0221c5e0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b551d8u, detail::addOffset(self, 0x40), 0x2u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x30), 0x2u, 0x8u, 0x221c988u, 0x0u);
    botw::abi::call<void>(0x021f5e78u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0221c5e0, &dtor_ForkSeqNoWeaponAttack_0221c5e0);

void dtor_ForkSwapPartsItemFromDropTable_02223e70(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x40), 0x5u, 0x8u, 0x2224a30u, 0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x18), 0x5u, 0x8u, 0x2224800u, 0x0u);
    botw::abi::call<void>(0x0221d998u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02223e70, &dtor_ForkSwapPartsItemFromDropTable_02223e70);

void dtor_ForkVacuumShootToTarget_02227b90(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b7e148u, detail::addOffset(self, 0x10), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02227b90, &dtor_ForkVacuumShootToTarget_02227b90);

void dtor_GanonBeamIgnite_0223b684(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0223b684, &dtor_GanonBeamIgnite_0223b684);

void dtor_GanonFallAttack_02242e34(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x58));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02242e34, &dtor_GanonFallAttack_02242e34);

void dtor_GanonMove_02244424(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x8c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02244424, &dtor_GanonMove_02244424);

void dtor_GanonSmallDamage_022460b0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022460b0, &dtor_GanonSmallDamage_022460b0);

void dtor_GanonThrowFireBall_02247144(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x4c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02247144, &dtor_GanonThrowFireBall_02247144);

void dtor_GiantArmorEquip_02258d94(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02258d94, &dtor_GiantArmorEquip_02258d94);

void dtor_GiantCatchTreeWeapon_02259bc0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02259bc0, &dtor_GiantCatchTreeWeapon_02259bc0);

void dtor_GiantDoubleGroundPunch_0225a864(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0xac), 0x4u, 0x10u, 0x225cd7cu,
                          0x0u);
    botw::abi::call<void>(0x0221c5e0u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0225a864, &dtor_GiantDoubleGroundPunch_0225a864);

void dtor_GiantOneHandAttackWithLegTurn_0225e7cc(ksys::act::ai::ActionBase* self,
                                                 s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b2d1bcu, detail::addOffset(self, 0x1b0), 0x2u);
    botw::abi::call<void>(0x02341de0u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0225e7cc, &dtor_GiantOneHandAttackWithLegTurn_0225e7cc);

void dtor_GiantOneHandPunchWithLegTurn_0225eb54(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b2c7ecu, detail::addOffset(self, 0x1b0), 0x2u);
    botw::abi::call<void>(0x02341de0u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0225eb54, &dtor_GiantOneHandPunchWithLegTurn_0225eb54);

void dtor_GolemDieFromRagdoll_022618f0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x28), 0x4u, 0x10u, 0x2262b14u,
                          0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022618f0, &dtor_GolemDieFromRagdoll_022618f0);

void dtor_GrabLeftTurn_02269884(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02269884, &dtor_GrabLeftTurn_02269884);

void dtor_GrabLeftWalk_02269b88(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02269b88, &dtor_GrabLeftWalk_02269b88);

void dtor_GrabRightTurn_0226a1e4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0226a1e4, &dtor_GrabRightTurn_0226a1e4);

void dtor_GrabRightWalk_0226a4e8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0226a4e8, &dtor_GrabRightWalk_0226a4e8);

void dtor_Guard_0226b674(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0226b674, &dtor_Guard_0226b674);

void dtor_GuardianAimBeam_0226cf70(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b12214u, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0226cf70, &dtor_GuardianAimBeam_0226cf70);

void dtor_GuardianMiniGuardNavMeshWalk_022711ec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022711ec, &dtor_GuardianMiniGuardNavMeshWalk_022711ec);

void dtor_GuardianMiniGuardSideWalk_022716c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022716c0, &dtor_GuardianMiniGuardSideWalk_022716c0);

void dtor_GuardianMiniGuardTurn_02271b88(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02271b88, &dtor_GuardianMiniGuardTurn_02271b88);

void dtor_GuardianMiniLineBeam_02272c00(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x30));
    botw::abi::call<void>(0x023ba32cu, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02272c00, &dtor_GuardianMiniLineBeam_02272c00);

void dtor_GuardianMiniNeckSpinBeam_02273818(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b13690u, detail::addOffset(self, 0x64), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02273818, &dtor_GuardianMiniNeckSpinBeam_02273818);

void dtor_GuardianMoveToPosition_02275eec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x10, 0x10069b98u);
    botw::abi::call<void>(0x0226c824u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02275eec, &dtor_GuardianMoveToPosition_02275eec);

void dtor_GuardianMoveToTarget_02277470(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x10, 0x10069d30u);
    botw::abi::call<void>(0x0226c824u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02277470, &dtor_GuardianMoveToTarget_02277470);

void dtor_GuardianSearch_02277e30(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x10, 0x10009d0cu);
    botw::abi::call<void>(0x0226c824u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02277e30, &dtor_GuardianSearch_02277e30);

void dtor_GuardianStopWait_022785c8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x10, 0x1006a0a4u);
    botw::abi::call<void>(0x0226c824u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022785c8, &dtor_GuardianStopWait_022785c8);

void dtor_GuardJust_02279190(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02279190, &dtor_GuardJust_02279190);

void dtor_GuardTurn_02279af0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02279af0, &dtor_GuardTurn_02279af0);

void dtor_GuardWithAS_02279bec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02279bec, &dtor_GuardWithAS_02279bec);

void dtor_HideShootArrow_0227b3e8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0227b3e8, &dtor_HideShootArrow_0227b3e8);

void dtor_HoldArrowTurn_0227cd90(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0227cd90, &dtor_HoldArrowTurn_0227cd90);

void dtor_HoldArrowWalk_0227ce58(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0227ce58, &dtor_HoldArrowWalk_0227ce58);

void dtor_HopFlyByTriggers_0227d4d4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x20), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0227d4d4, &dtor_HopFlyByTriggers_0227d4d4);

void dtor_HornUse_0227e030(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x11c, 0x1006b8b8u);
    botw::abi::call<void>(0x03177798u, detail::addOffset(self, 0x98));
    botw::abi::call<void>(0x03176280u, detail::addOffset(self, 0xa8), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x70));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x64));
    botw::abi::call<void>(0x021955e4u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0227e030, &dtor_HornUse_0227e030);

void dtor_HorseRideChargeCommand_02297214(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xa0));
    botw::abi::call<void>(0x030bb614u, detail::addOffset(self, 0x64), 0x2u);
    botw::abi::call<void>(0x0229ade4u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02297214, &dtor_HorseRideChargeCommand_02297214);

void dtor_HorseRideChaseCommand_02297768(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xa4));
    botw::abi::call<void>(0x030bb614u, detail::addOffset(self, 0x68), 0x2u);
    botw::abi::call<void>(0x0229ade4u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02297768, &dtor_HorseRideChaseCommand_02297768);

void dtor_HorseRideMoveToCommand_02299a44(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030bb614u, detail::addOffset(self, 0x64), 0x2u);
    botw::abi::call<void>(0x0229ade4u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02299a44, &dtor_HorseRideMoveToCommand_02299a44);

void dtor_HorseRideTurnCommand_0229c65c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030bb614u, detail::addOffset(self, 0x3c), 0x2u);
    botw::abi::call<void>(0x02297c74u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0229c65c, &dtor_HorseRideTurnCommand_0229c65c);

void dtor_HoverNoticeTurn_022a062c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61a14u, detail::addOffset(self, 0x50), 0x2u);
    botw::abi::call<void>(0x0230ba64u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022a062c, &dtor_HoverNoticeTurn_022a062c);

void dtor_HoverPredictVacuumShoot_022a09bc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0xb0), 0x2u);
    botw::abi::call<void>(0x02361c10u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022a09bc, &dtor_HoverPredictVacuumShoot_022a09bc);

void dtor_HoverTurn_022a0d8c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x6c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022a0d8c, &dtor_HoverTurn_022a0d8c);

void dtor_IgniteGrabAndShoot_022a3438(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02443aa4u, detail::addOffset(self, 0x30), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022a3438, &dtor_IgniteGrabAndShoot_022a3438);

void dtor_IgniteThreeActorAttack_022a3d5c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022a3d5c, &dtor_IgniteThreeActorAttack_022a3d5c);

void dtor_IgniteToTarget_022a4f90(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022a4f90, &dtor_IgniteToTarget_022a4f90);

void dtor_IgniteToTargetSimple_022a686c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022a686c, &dtor_IgniteToTargetSimple_022a686c);

void dtor_IsMorphEndASPlay_022ad82c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022ad82c, &dtor_IsMorphEndASPlay_022ad82c);

void dtor_ItemAmiiboCreateFromDropTable_022ae1e8(ksys::act::ai::ActionBase* self,
                                                 s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x8a8));
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x564), 0x2u, 0xd8u, 0x22b5794u,
                          0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x2dc), 0x3u, 0xd8u, 0x22b5794u,
                          0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x114), 0x3u, 0x98u, 0x22b57a8u,
                          0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x98), 0x8u, 0xcu, 0x22b57bcu, 0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022ae1e8, &dtor_ItemAmiiboCreateFromDropTable_022ae1e8);

void dtor_JumpToTargetFromWater_022c1b18(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x94), 0x2u);
    botw::abi::call<void>(0x022c059cu, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022c1b18, &dtor_JumpToTargetFromWater_022c1b18);

void dtor_LevelFlyRise_022e4408(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x74), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022e4408, &dtor_LevelFlyRise_022e4408);

void dtor_LiftTurn_022e59d0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022e59d0, &dtor_LiftTurn_022e59d0);

void dtor_LiftWalk_022e5ce0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022e5ce0, &dtor_LiftWalk_022e5ce0);

void dtor_LookAtTarget_022e8f00(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022e8f00, &dtor_LookAtTarget_022e8f00);

void dtor_LynelAttackASPlay_022e9b9c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xd8), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022e9b9c, &dtor_LynelAttackASPlay_022e9b9c);

void dtor_LynelMove_022ed53c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b3b9e0u, detail::addOffset(self, 0x44), 0x2u);
    botw::abi::call<void>(0x020c5aa4u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022ed53c, &dtor_LynelMove_022ed53c);

void dtor_LynelNavMeshMove_022edd64(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b3b9e0u, detail::addOffset(self, 0x44), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022edd64, &dtor_LynelNavMeshMove_022edd64);

void dtor_LyzalfosFlame_022efa14(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x90), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x74));
    botw::abi::call<void>(0x0213ee34u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022efa14, &dtor_LyzalfosFlame_022efa14);

void dtor_MoveByAnimeDrivenToTarget_022fbb20(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02000d78u, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x022fa430u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x022fbb20, &dtor_MoveByAnimeDrivenToTarget_022fbb20);

void dtor_MoveWithAS_0230078c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0230078c, &dtor_MoveWithAS_0230078c);

void dtor_MoveWithDynAS_02300b3c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02300b3c, &dtor_MoveWithDynAS_02300b3c);

void dtor_NavMeshBattleWalk_02304e3c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02304e3c, &dtor_NavMeshBattleWalk_02304e3c);

void dtor_NavMeshEscape_02305104(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02305104, &dtor_NavMeshEscape_02305104);

void dtor_NavMeshFly_023051fc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x7c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023051fc, &dtor_NavMeshFly_023051fc);

void dtor_NavMeshGrabLeftWalk_0230583c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0230583c, &dtor_NavMeshGrabLeftWalk_0230583c);

void dtor_NavMeshGrabRightWalk_02305b04(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02305b04, &dtor_NavMeshGrabRightWalk_02305b04);

void dtor_NavMeshGuardRun_02305bc4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02305bc4, &dtor_NavMeshGuardRun_02305bc4);

void dtor_NavMeshGuardWalk_02305e8c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02305e8c, &dtor_NavMeshGuardWalk_02305e8c);

void dtor_NavMeshLiftWalk_02306688(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02306688, &dtor_NavMeshLiftWalk_02306688);

void dtor_NavMeshMoveWithAS_02307e58(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02307e58, &dtor_NavMeshMoveWithAS_02307e58);

void dtor_NavMeshRun_023084a4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023084a4, &dtor_NavMeshRun_023084a4);

void dtor_NavMeshSlippedWalk_023085a0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023085a0, &dtor_NavMeshSlippedWalk_023085a0);

void dtor_NavMeshSwim_02308c6c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x84), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02308c6c, &dtor_NavMeshSwim_02308c6c);

void dtor_NavMeshWalk_023094b8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023094b8, &dtor_NavMeshWalk_023094b8);

void dtor_NeckSpin_02309eec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02309eec, &dtor_NeckSpin_02309eec);

void dtor_NPCAnchorWait_0230c078(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030bb614u, detail::addOffset(self, 0x28), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0230c078, &dtor_NPCAnchorWait_0230c078);

void dtor_NPCLerpDynAS_02319150(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02319150, &dtor_NPCLerpDynAS_02319150);

void dtor_NPCMakeArtifact_023197c4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x100843acu);
    botw::abi::call<void>(0x02e4ae28u, detail::addOffset(self, 0x10));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023197c4, &dtor_NPCMakeArtifact_023197c4);

void dtor_NpcRideWaitAction_0231d97c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0231d97c, &dtor_NpcRideWaitAction_0231d97c);

void dtor_NpcSwimMove_023224c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x4c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023224c0, &dtor_NpcSwimMove_023224c0);

void dtor_NpcSwimNavMove_023251c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0xb8), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023251c0, &dtor_NpcSwimNavMove_023251c0);

void dtor_NPCTebaApproachPlayer_02330884(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeField<u32>(self, 0x80, 0xffffffffu);
    detail::writeField<u32>(self, 0x8c, 0x0u);
    detail::writeField<u32>(self, 0x84, 0xffffffffu);
    detail::writeField<u32>(self, 0x88, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x74));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02330884, &dtor_NPCTebaApproachPlayer_02330884);

void dtor_NPCTurnToObject_02334c20(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x30));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02334c20, &dtor_NPCTurnToObject_02334c20);

void dtor_OnCliffTurn_02340ff8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02340ff8, &dtor_OnCliffTurn_02340ff8);

void dtor_OneHandActionWithLegTurn_02341de0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b44da0u, detail::addOffset(self, 0xf8), 0x2u);
    botw::abi::call<void>(0x020f4078u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02341de0, &dtor_OneHandActionWithLegTurn_02341de0);

void dtor_OnetimeChangeableASPlay_02343aa4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02343aa4, &dtor_OnetimeChangeableASPlay_02343aa4);

void dtor_OnetimeMoveASPlay_023442a4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023442a4, &dtor_OnetimeMoveASPlay_023442a4);

void dtor_OneTimeStopASPlayerNoEnd_02344d34(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02344d34, &dtor_OneTimeStopASPlayerNoEnd_02344d34);

void dtor_OnetimeStopASSyncPlay_02345140(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02345140, &dtor_OnetimeStopASSyncPlay_02345140);

void dtor_OneTimeWaterFloatStopASPlay_02345ce8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02345ce8, &dtor_OneTimeWaterFloatStopASPlay_02345ce8);

void dtor_OpenMessageDialogBase_0234ff10(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0234ff10, &dtor_OpenMessageDialogBase_0234ff10);

void dtor_PlayASForDemo_02357a28(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02357a28, &dtor_PlayASForDemo_02357a28);

void dtor_PlayerAreaInOutSendMessage_0235c71c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1008e724u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x54));
    botw::abi::call<void>(0x020de238u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0235c71c, &dtor_PlayerAreaInOutSendMessage_0235c71c);

void dtor_PlayerStoleOpen_0235ec88(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0235ec88, &dtor_PlayerStoleOpen_0235ec88);

void dtor_PredictVacuumShoot_02361c10(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b7e148u, detail::addOffset(self, 0x4c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02361c10, &dtor_PredictVacuumShoot_02361c10);

void dtor_PriestBossClonesSpawn_02363434(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x80));
    botw::abi::call<void>(0x0208c118u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02363434, &dtor_PriestBossClonesSpawn_02363434);

void dtor_PriestBossFastWarpMove_02364254(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x40), 0x6u, 0x2cu, 0x2365fa0u,
                          0x0u);
    botw::abi::call<void>(0x02363080u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02364254, &dtor_PriestBossFastWarpMove_02364254);

void dtor_PullOut_02366b18(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x64));
    detail::writeField<u32>(self, 0x4c, 0xffffffffu);
    detail::writeField<u32>(self, 0x58, 0x0u);
    detail::writeField<u32>(self, 0x50, 0xffffffffu);
    detail::writeField<u32>(self, 0x54, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x40));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x30));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02366b18, &dtor_PullOut_02366b18);

void dtor_PutFromParent_02369e68(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02369e68, &dtor_PutFromParent_02369e68);

void dtor_RegistedActorSetActionBase_023719e4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b0f69cu, detail::addOffset(self, 0x10), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023719e4, &dtor_RegistedActorSetActionBase_023719e4);

void dtor_RemainElectricCannonBeamHerald_02374478(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b27110u, detail::addOffset(self, 0x74), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02374478, &dtor_RemainElectricCannonBeamHerald_02374478);

void dtor_RemainElectricCannonCharge_02375990(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b27110u, detail::addOffset(self, 0x24), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02375990, &dtor_RemainElectricCannonCharge_02375990);

void dtor_RideHorse_0238af84(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x78), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x5c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0238af84, &dtor_RideHorse_0238af84);

void dtor_RodMagicPhysBall_0238dd94(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xe0));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x98));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x8c));
    botw::abi::call<void>(0x0214042cu, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0238dd94, &dtor_RodMagicPhysBall_0238dd94);

void dtor_Run_02391eac(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02391eac, &dtor_Run_02391eac);

void dtor_SandwormBlownOff_02392e40(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x60), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x40), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02392e40, &dtor_SandwormBlownOff_02392e40);

void dtor_SandwormTackleMove_02397acc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0xc, 0x100983c8u);
    botw::abi::call<void>(0x02b53620u, detail::addOffset(self, 0xbc));
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x9c), 0x2u);
    botw::abi::call<void>(0x0241b608u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02397acc, &dtor_SandwormTackleMove_02397acc);

void dtor_SendMessageBroadCast_0239abd8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x34));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x0239a158u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0239abd8, &dtor_SendMessageBroadCast_0239abd8);

void dtor_SendTargetActorRequestShareAwn_0239d068(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x0239c92cu, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0239d068, &dtor_SendTargetActorRequestShareAwn_0239d068);

void dtor_SeqPunchByASEvent_0239d44c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b551d8u, detail::addOffset(self, 0x28), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0239d44c, &dtor_SeqPunchByASEvent_0239d44c);

void dtor_SetComebackPosition_0239f460(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0239f460, &dtor_SetComebackPosition_0239f460);

void dtor_ShockDynamicWeapon_023ae11c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023ae11c, &dtor_ShockDynamicWeapon_023ae11c);

void dtor_ShootingStarBrightTower_023b0ebc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x28));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023b0ebc, &dtor_ShootingStarBrightTower_023b0ebc);

void dtor_SideMoveBase_023b64ec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023b64ec, &dtor_SideMoveBase_023b64ec);

void dtor_SiteBossBowHoldTurn_023beb34(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023beb34, &dtor_SiteBossBowHoldTurn_023beb34);

void dtor_SiteBossLswordThrowFireBall_023caee4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x44), 0x15u, 0x54u, 0x23cd02cu,
                          0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023caee4, &dtor_SiteBossLswordThrowFireBall_023caee4);

void dtor_SiteBossLswordTornadoAttack_023cd3c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b7d648u, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023cd3c0, &dtor_SiteBossLswordTornadoAttack_023cd3c0);

void dtor_SiteBossShootIceSplinter_023d2fb8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x38), 0x9u, 0x54u, 0x23d4204u,
                          0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023d2fb8, &dtor_SiteBossShootIceSplinter_023d2fb8);

void dtor_SiteBossSpearAttackVertical_023d8154(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x90));
    botw::abi::call<void>(0x023d6b38u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023d8154, &dtor_SiteBossSpearAttackVertical_023d8154);

void dtor_SiteBossSwordGuard_023df434(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023df434, &dtor_SiteBossSwordGuard_023df434);

void dtor_SiteBossSwordGuardBreak_023e0170(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023e0170, &dtor_SiteBossSwordGuardBreak_023e0170);

void dtor_SiteBossSwordShieldRepair_023e26cc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023e26cc, &dtor_SiteBossSwordShieldRepair_023e26cc);

void dtor_SiteBossSwordThrowElectricBall_023e48ac(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0xa4), 0x3u, 0x2cu, 0x23e566cu,
                          0x0u);
    botw::abi::call<void>(0x023e60a4u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023e48ac, &dtor_SiteBossSwordThrowElectricBall_023e48ac);

void dtor_SlideMoveViewTarget_023e82e4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023e82e4, &dtor_SlideMoveViewTarget_023e82e4);

void dtor_SmallDamage_023ebfe4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023ebfe4, &dtor_SmallDamage_023ebfe4);

void dtor_SmallDamageDirectPreTargetBone_023ec9ac(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023ec9ac, &dtor_SmallDamageDirectPreTargetBone_023ec9ac);

void dtor_SpreadToEnemy_023eddc8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x44));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x38));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023eddc8, &dtor_SpreadToEnemy_023eddc8);

void dtor_StalEnemyBlownOff_023f2970(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x13c), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x130));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023f2970, &dtor_StalEnemyBlownOff_023f2970);

void dtor_Stick_023fd7c4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x9c), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x80));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x6c));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x24));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023fd7c4, &dtor_Stick_023fd7c4);

void dtor_StopASIgnite_023fe4b4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x023fe4b4, &dtor_StopASIgnite_023fe4b4);

void dtor_SubAnmSmallDamage_0240486c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0240486c, &dtor_SubAnmSmallDamage_0240486c);

void dtor_SwarmDamagedBase_02407a34(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x40), 0xau, 0x10u, 0x2408c98u,
                          0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02407a34, &dtor_SwarmDamagedBase_02407a34);

void dtor_SwarmFlyMove_024099a0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x84), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x024099a0, &dtor_SwarmFlyMove_024099a0);

void dtor_SwimGetUp_0240f360(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x118), 0x2u);
    botw::abi::call<void>(0x02254478u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0240f360, &dtor_SwimGetUp_0240f360);

void dtor_SwimMove_0240fcfc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0240fcfc, &dtor_SwimMove_0240fcfc);

void dtor_SwimMoveASHoldEvent_0240fe18(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0240fe18, &dtor_SwimMoveASHoldEvent_0240fe18);

void dtor_SwimMoveOneTimeAS_02411608(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02411608, &dtor_SwimMoveOneTimeAS_02411608);

void dtor_SwimNoticeTurn_02411a80(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02411a80, &dtor_SwimNoticeTurn_02411a80);

void dtor_SwimSmallDamage_02412fa4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x70), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02412fa4, &dtor_SwimSmallDamage_02412fa4);

void dtor_SwitchWindmill_02419544(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x48), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x10), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02419544, &dtor_SwitchWindmill_02419544);

void dtor_TargetCircleGuardWalk_0241e4a0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0241e4a0, &dtor_TargetCircleGuardWalk_0241e4a0);

void dtor_TargetCircleMoveKeepDist_0241f8b4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0241f8b4, &dtor_TargetCircleMoveKeepDist_0241f8b4);

void dtor_TargetCircleSwim_0241fcdc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x70), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0241fcdc, &dtor_TargetCircleSwim_0241fcdc);

void dtor_TargetCircleWalk_0242047c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0242047c, &dtor_TargetCircleWalk_0242047c);

void dtor_TeachPlayerInAreaForRefActor_024206c4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x38));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x024206c4, &dtor_TeachPlayerInAreaForRefActor_024206c4);

void dtor_TimeredNeckSpin_0242ae34(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0242ae34, &dtor_TimeredNeckSpin_0242ae34);

void dtor_TreasureBoxBurnedOut_0242f218(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x10));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0242f218, &dtor_TreasureBoxBurnedOut_0242f218);

void dtor_Turn_02430cb8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02430cb8, &dtor_Turn_02430cb8);

void dtor_TurnIgnite_0243aad4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0243aad4, &dtor_TurnIgnite_0243aad4);

void dtor_TurnWithAS_0243bb80(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0243bb80, &dtor_TurnWithAS_0243bb80);

void dtor_VacuumedItemShootToTarget_02444df0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b7e148u, detail::addOffset(self, 0x24), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02444df0, &dtor_VacuumedItemShootToTarget_02444df0);

void dtor_Vanish_02445354(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02445354, &dtor_Vanish_02445354);

void dtor_Walk_0244bf04(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0244bf04, &dtor_Walk_0244bf04);

void dtor_Warn_0244bfc4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0244bfc4, &dtor_Warn_0244bfc4);

void dtor_WarpOwnedHorse_0244ce84(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x40));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0244ce84, &dtor_WarpOwnedHorse_0244ce84);

void dtor_WaterDepthMoveBase_0245a92c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b257f8u, detail::addOffset(self, 0x4c), 0x2u);
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x44), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245a92c, &dtor_WaterDepthMoveBase_0245a92c);

void dtor_WaterEmitter_0245c39c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x3c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245c39c, &dtor_WaterEmitter_0245c39c);

void dtor_WaterFloatBase_0245d030(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245d030, &dtor_WaterFloatBase_0245d030);

void dtor_WaterFloatElectricParalysis_0245d0f4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245d0f4, &dtor_WaterFloatElectricParalysis_0245d0f4);

void dtor_WaterFloatFreeze_0245d6d0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245d6d0, &dtor_WaterFloatFreeze_0245d6d0);

void dtor_WaterFloatIgniteToTarget_0245dfd4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245dfd4, &dtor_WaterFloatIgniteToTarget_0245dfd4);

void dtor_WaterFloatImmobile_0245f390(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245f390, &dtor_WaterFloatImmobile_0245f390);

void dtor_WaterFloatWait_0245fac0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245fac0, &dtor_WaterFloatWait_0245fac0);

void dtor_WaterFloatWaitEx_0245fbd8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0245fbd8, &dtor_WaterFloatWaitEx_0245fbd8);

void dtor_WaterUpDownAnmDrivenMove_02461168(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b257f8u, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0x2c), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02461168, &dtor_WaterUpDownAnmDrivenMove_02461168);

void dtor_WeaponDrawn_02462b9c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02462b9c, &dtor_WeaponDrawn_02462b9c);

void dtor_WeaponHold_02463040(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02463040, &dtor_WeaponHold_02463040);

void dtor_WindControl_02468c10(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0362b074u, detail::addOffset(self, 0xac), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x28), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02468c10, &dtor_WindControl_02468c10);

void dtor_ZoraSurfing_02470170(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x02b61568u, detail::addOffset(self, 0xdc), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02470170, &dtor_ZoraSurfing_02470170);

void dtor_CameraAbyss_02b8f08c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02b8f08c, &dtor_CameraAbyss_02b8f08c);

void dtor_CameraAiming_02b93504(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02b93504, &dtor_CameraAiming_02b93504);

void dtor_CameraAiming2_02b961a4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02b961a4, &dtor_CameraAiming2_02b961a4);

void dtor_CameraChase_02b9dd8c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02b9dd8c, &dtor_CameraChase_02b9dd8c);

void dtor_CameraClimbObj_02b9f788(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02b9f788, &dtor_CameraClimbObj_02b9f788);

void dtor_CameraEventAnim_02ba12c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b45c4u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ba12c0, &dtor_CameraEventAnim_02ba12c0);

void dtor_CameraEventAnimFlow_02ba6d54(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b45c4u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ba6d54, &dtor_CameraEventAnimFlow_02ba6d54);

void dtor_CameraEventAnimFlowAbs_02ba7864(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b45c4u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ba7864, &dtor_CameraEventAnimFlowAbs_02ba7864);

void dtor_CameraEventAnimFlowForMapTower_02ba83a4(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b45c4u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ba83a4, &dtor_CameraEventAnimFlowForMapTower_02ba83a4);

void dtor_CameraEventFocusDistSetting_02ba9be4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b5778u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ba9be4, &dtor_CameraEventFocusDistSetting_02ba9be4);

void dtor_CameraEventGameOver_02baa8b0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02baa8b0, &dtor_CameraEventGameOver_02baa8b0);

void dtor_CameraEventIdling_02baac68(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02baac68, &dtor_CameraEventIdling_02baac68);

void dtor_CameraEventLook_02babbc8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b60a0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xc0));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02babbc8, &dtor_CameraEventLook_02babbc8);

void dtor_CameraEventLookDirect_02baf2b4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02baf2b4, &dtor_CameraEventLookDirect_02baf2b4);

void dtor_CameraEventMove_02bb369c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b671cu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xdc));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0xd0));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bb369c, &dtor_CameraEventMove_02bb369c);

void dtor_CameraEventMovePos_02bb536c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b705cu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x150));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x144));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bb536c, &dtor_CameraEventMovePos_02bb536c);

void dtor_CameraEventMovePosFlow_02bbcba0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b705cu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x150));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x144));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bbcba0, &dtor_CameraEventMovePosFlow_02bbcba0);

void dtor_CameraEventMultiTalk_02bbf5d4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b77f4u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x1fc), 0x3u, 0x14u, 0x2bbf570u,
                          0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x80), 0x3u, 0x74u, 0x2bbf584u,
                          0x0u);
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bbf5d4, &dtor_CameraEventMultiTalk_02bbf5d4);

void dtor_CameraEventOverwriteFar_02bc04ec(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b7940u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bc04ec, &dtor_CameraEventOverwriteFar_02bc04ec);

void dtor_CameraEventOverwriteNear_02bc0b30(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b7a90u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bc0b30, &dtor_CameraEventOverwriteNear_02bc0b30);

void dtor_CameraEventPolarCoordPlayerRel_02bc5000(ksys::act::ai::ActionBase* self,
                                                  s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b83c4u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0xc4), 0x3u, 0xcu, 0x2bc4fb0u, 0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x94), 0x3u, 0x8u, 0x2bc4f9cu, 0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x7c), 0x3u, 0x8u, 0x2bc4f9cu, 0x0u);
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bc5000, &dtor_CameraEventPolarCoordPlayerRel_02bc5000);

void dtor_CameraEventReserveConnectTime_02bc5f30(ksys::act::ai::ActionBase* self,
                                                 s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b8888u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bc5f30, &dtor_CameraEventReserveConnectTime_02bc5f30);

void dtor_CameraEventSavePoint_02bc6478(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bc6478, &dtor_CameraEventSavePoint_02bc6478);

void dtor_CameraEventTalk_02bc98b0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bc98b0, &dtor_CameraEventTalk_02bc98b0);

void dtor_CameraEventTalkManualCtrl_02bca364(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b958cu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bca364, &dtor_CameraEventTalkManualCtrl_02bca364);

void dtor_CameraEventTalkManualCtrlRet_02bccc5c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b958cu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x28));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bccc5c, &dtor_CameraEventTalkManualCtrlRet_02bccc5c);

void dtor_CameraEventTurn_02bcdebc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bcdebc, &dtor_CameraEventTurn_02bcdebc);

void dtor_CameraFinder_02bcfcb8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bcfcb8, &dtor_CameraFinder_02bcfcb8);

void dtor_CameraHorse_02bd38d4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bd38d4, &dtor_CameraHorse_02bd38d4);

void dtor_CameraHorseLockOnEmpty_02bd52fc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bd52fc, &dtor_CameraHorseLockOnEmpty_02bd52fc);

void dtor_CameraKeep_02bd5890(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bd5890, &dtor_CameraKeep_02bd5890);

void dtor_CameraLockOn_02bd5f2c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bd5f2c, &dtor_CameraLockOn_02bd5f2c);

void dtor_CameraLockOnAimingAt_02bd8444(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101ba91cu);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x104));
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bd8444, &dtor_CameraLockOnAimingAt_02bd8444);

void dtor_CameraMagneCatch_02bd95a8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bd95a8, &dtor_CameraMagneCatch_02bd95a8);

void dtor_CameraMotorcycle_02be0bb8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02be0bb8, &dtor_CameraMotorcycle_02be0bb8);

void dtor_CameraMotorcycleLockOnEmpty_02be413c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02be413c, &dtor_CameraMotorcycleLockOnEmpty_02be413c);

void dtor_CameraRevolve_02be5910(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02be5910, &dtor_CameraRevolve_02be5910);

void dtor_CameraShieldSurfing_02beace8(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02beace8, &dtor_CameraShieldSurfing_02beace8);

void dtor_CameraTail_02bef568(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bef568, &dtor_CameraTail_02bef568);

void dtor_CameraWakeboard_02bf7d50(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bf7d50, &dtor_CameraWakeboard_02bf7d50);

void dtor_CameraWaterfallClimb_02bf98c0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bf98c0, &dtor_CameraWaterfallClimb_02bf98c0);

void dtor_CameraWaterRemainsHowling_02bfa988(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x14, 0x101b2958u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02bfa988, &dtor_CameraWaterRemainsHowling_02bfa988);

void dtor_DemoPlayerZoraRide_02c5e8bc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x34), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02c5e8bc, &dtor_DemoPlayerZoraRide_02c5e8bc);

void dtor_PlayerCaught_02c68040(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02c68040, &dtor_PlayerCaught_02c68040);

void dtor_PlayerClimbRest_02c69d54(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02c69d54, &dtor_PlayerClimbRest_02c69d54);

void dtor_PlayerDestinationTurnRefActor_02c83880(ksys::act::ai::ActionBase* self,
                                                 s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x2c));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x20));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02c83880, &dtor_PlayerDestinationTurnRefActor_02c83880);

void dtor_PlayerDestinationTurnStarter_02c83984(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02c83984, &dtor_PlayerDestinationTurnStarter_02c83984);

void dtor_PlayerIceBlockRemove_02ca075c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ca075c, &dtor_PlayerIceBlockRemove_02ca075c);

void dtor_PlayerIceGrabReady_02ca170c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ca170c, &dtor_PlayerIceGrabReady_02ca170c);

void dtor_PlayerPickUp_02cb90bc(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x30), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02cb90bc, &dtor_PlayerPickUp_02cb90bc);

void dtor_PlayerSetVisibleWeapon_02ccb124(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x037d6a30u, detail::addOffset(self, 0x18), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ccb124, &dtor_PlayerSetVisibleWeapon_02ccb124);

void dtor_PlayerStainWait_02cdbe4c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x037d6a30u, detail::addOffset(self, 0x18), 0x2u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02cdbe4c, &dtor_PlayerStainWait_02cdbe4c);

void dtor_PlayerTalk_02ce7d24(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x30), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02ce7d24, &dtor_PlayerTalk_02ce7d24);

void dtor_PlayerUnequip_02cee2b0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x30), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02cee2b0, &dtor_PlayerUnequip_02cee2b0);

void dtor_PlayerUpdateEquip_02cef64c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x30), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x14));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02cef64c, &dtor_PlayerUpdateEquip_02cef64c);

void dtor_PlayerWakeBoardReady_02cf6240(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x20));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02cf6240, &dtor_PlayerWakeBoardReady_02cf6240);

void dtor_PlayerCutJump_02d03654(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x037b7d90u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x02d03654, &dtor_PlayerCutJump_02d03654);

void dtor_EquipedOptionalWeaponAction_03268930(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x03268930, &dtor_EquipedOptionalWeaponAction_03268930);

void dtor_EquipedWeaponChild_03268fd4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0x38), 0x2u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1c));
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x03268fd4, &dtor_EquipedWeaponChild_03268fd4);

void dtor_AreaObserveActorAction_0327f58c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029ed5cu);
    botw::abi::call<void>(0x0327fc84u, self, 0x0u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0327f58c, &dtor_AreaObserveActorAction_0327f58c);

void dtor_OwnedHorseObserveAction_0328122c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x0328122c, &dtor_OwnedHorseObserveAction_0328122c);

void dtor_SetQuestStepAction_032bb144(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x032bb144, &dtor_SetQuestStepAction_032bb144);

void dtor_HorseManeGrabbedAction_032c94b0(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x24, 0x102a8054u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x30), 0xcu, 0x80u, 0x32c9d94u,
                          0x0u);
    botw::abi::call<void>(0x0385a654u, detail::addOffset(self, 0x10), 0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x032c94b0, &dtor_HorseManeGrabbedAction_032c94b0);

void dtor_HorseReinsBindAction_032cc62c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xa50), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xa30), 0x2u);
    detail::writeGuestPtr(self, 0x24, 0x102a87d4u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x30), 0x14u, 0x80u, 0x32ccf94u,
                          0x0u);
    botw::abi::call<void>(0x0385a654u, detail::addOffset(self, 0x10), 0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x032cc62c, &dtor_HorseReinsBindAction_032cc62c);

void dtor_HorseReinsDefaultAction_032ce7a4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xa50), 0x2u);
    botw::abi::call<void>(0x039883bcu, detail::addOffset(self, 0xa30), 0x2u);
    detail::writeGuestPtr(self, 0x24, 0x102a89c0u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x30), 0x14u, 0x80u, 0x32ce604u,
                          0x0u);
    botw::abi::call<void>(0x0385a654u, detail::addOffset(self, 0x10), 0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x032ce7a4, &dtor_HorseReinsDefaultAction_032ce7a4);

void dtor_HorseSaddleDefaultAction_032cfb3c(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    detail::writeGuestPtr(self, 0x24, 0x102a8e08u);
    detail::writeField<u32>(self, 0x2c, 0x0u);
    botw::abi::call<void>(0x0420cd64u, detail::addOffset(self, 0x30), 0x24u, 0x80u, 0x32d03d0u,
                          0x0u);
    botw::abi::call<void>(0x0385a654u, detail::addOffset(self, 0x10), 0x0u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x032cfb3c, &dtor_HorseSaddleDefaultAction_032cfb3c);

void dtor_NPCLerpAction_03325c88(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x03325c88, &dtor_NPCLerpAction_03325c88);

void dtor_NPCTalkASyncAction_03325d94(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x03325d94, &dtor_NPCTalkASyncAction_03325d94);

void dtor_NPCTurnAction_03328dc4(ksys::act::ai::ActionBase* self, s32 delete_flags) {
    if (!self) {
        return;
    }
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
    if ((delete_flags & 1) != 0) {
        detail::freeObject(self);
    }
}
BOTW_EXPORT(0x03328dc4, &dtor_NPCTurnAction_03328dc4);
} // namespace uking::action
