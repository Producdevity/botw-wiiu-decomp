// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAnimalFollowOffset.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAnimalUnit.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmor.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmorEffect.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmorHead.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArmorUpper.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectArrow.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttack.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAttackInterval.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectAutoGen.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBeam.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBindActor.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBindBone.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBow.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectBullet.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectCamera.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectClothReaction.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectCookSpice.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectCureItem.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEatTarget.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyLevel.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyRace.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEnemyShown.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectEvent.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectExtendedEntity.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectFish.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGelEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGeneral.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGiantArmorSlot.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGlobal.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGolem.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGolemIK.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGrab.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardian.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardianMini.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectGuardianMiniWeapon.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorse.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseCreator.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseObject.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseRider.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseTargetedInfo.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectHorseUnit.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectInsect.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectItem.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLiftable.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectLumberjackTree.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectMasterSword.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectMonsterShop.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectMotorcycle.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNest.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpc.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectNpcEquipment.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPictureBook.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPlayer.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectPrey.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectRod.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectRope.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectRupee.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSandworm.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSeriesArmor.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectShiekerStone.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSpear.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectStalEnemy.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSwarm.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectSystem.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponCommon.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWeaponThrow.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWizzrobe.h"
#include "KingSystem/Resource/GeneralParamList/resGParamListObjectWolfLink.h"

namespace ksys::res {

BOTW_EXPORT(0x037446ac, &constructGParamListObject<GParamListObjectSystem, 0x1030e404u>);
BOTW_EXPORT(0x03744854, &constructGParamListObject<GParamListObjectGeneral, 0x1030e41cu>);
BOTW_EXPORT(0x03744c90, &constructGParamListObject<GParamListObjectEnemy, 0x1030e434u>);
BOTW_EXPORT(0x037454f0, &constructGParamListObject<GParamListObjectEnemyLevel, 0x1030e44cu>);
BOTW_EXPORT(0x03745a28, &constructGParamListObject<GParamListObjectEnemyRace, 0x1030e464u>);
BOTW_EXPORT(0x03746e9c, &constructGParamListObject<GParamListObjectAttackInterval, 0x1030e47cu>);
BOTW_EXPORT(0x037471b0, &constructGParamListObject<GParamListObjectEnemyShown, 0x1030e494u>);
BOTW_EXPORT(0x037473d8, &constructGParamListObject<GParamListObjectBindBone, 0x1030e4acu>);
BOTW_EXPORT(0x03747614, &constructGParamListObject<GParamListObjectAttack, 0x1030e4c4u>);
BOTW_EXPORT(0x03747b08, &constructGParamListObject<GParamListObjectWeaponCommon, 0x1030e4dcu>);
BOTW_EXPORT(0x03749208, &constructGParamListObject<GParamListObjectWeaponThrow, 0x1030e4f4u>);
BOTW_EXPORT(0x03749494, &constructGParamListObject<GParamListObjectSandworm, 0x1030e50cu>);
BOTW_EXPORT(0x0374ac30, &constructGParamListObject<GParamListObjectRod, 0x1030e53cu>);
BOTW_EXPORT(0x0374bf68, &constructGParamListObject<GParamListObjectSpear, 0x1030e56cu>);
BOTW_EXPORT(0x0374d6f8, &constructGParamListObject<GParamListObjectBow, 0x1030e59cu>);
BOTW_EXPORT(0x0374ed34, &constructGParamListObject<GParamListObjectMasterSword, 0x1030e5ccu>);
BOTW_EXPORT(0x0374f168,
            &constructGParamListObject<GParamListObjectGuardianMiniWeapon, 0x1030e5e4u>);
BOTW_EXPORT(0x0374f474, &constructGParamListObject<GParamListObjectPlayer, 0x1030e5fcu>);
BOTW_EXPORT(0x037535c4, &constructGParamListObject<GParamListObjectCamera, 0x1030e614u>);
BOTW_EXPORT(0x03753af0, &constructGParamListObject<GParamListObjectGrab, 0x1030e62cu>);
BOTW_EXPORT(0x0375413c, &constructGParamListObject<GParamListObjectArmor, 0x1030e644u>);
BOTW_EXPORT(0x03754524, &constructGParamListObject<GParamListObjectArmorEffect, 0x1030e65cu>);
BOTW_EXPORT(0x037547f4, &constructGParamListObject<GParamListObjectArmorHead, 0x1030e674u>);
BOTW_EXPORT(0x03754a1c, &constructGParamListObject<GParamListObjectArmorUpper, 0x1030e68cu>);
BOTW_EXPORT(0x03754cf4, &constructGParamListObject<GParamListObjectShiekerStone, 0x1030e6a4u>);
BOTW_EXPORT(0x037550a0, &constructGParamListObject<GParamListObjectSeriesArmor, 0x1030e6bcu>);
BOTW_EXPORT(0x03755248, &constructGParamListObject<GParamListObjectLiftable, 0x1030e6d4u>);
BOTW_EXPORT(0x03755b2c, &constructGParamListObject<GParamListObjectItem, 0x1030e6ecu>);
BOTW_EXPORT(0x03755ee0, &constructGParamListObject<GParamListObjectRupee, 0x1030e704u>);
BOTW_EXPORT(0x03755ff0, &constructGParamListObject<GParamListObjectArrow, 0x1030e71cu>);
BOTW_EXPORT(0x037562d8, &constructGParamListObject<GParamListObjectBullet, 0x1030e734u>);
BOTW_EXPORT(0x0375645c, &constructGParamListObject<GParamListObjectCureItem, 0x1030e74cu>);
BOTW_EXPORT(0x037566bc, &constructGParamListObject<GParamListObjectCookSpice, 0x1030e764u>);
BOTW_EXPORT(0x03756944, &constructGParamListObject<GParamListObjectLumberjackTree, 0x1030e77cu>);
BOTW_EXPORT(0x03756cbc, &constructGParamListObject<GParamListObjectNpc, 0x1030e794u>);
BOTW_EXPORT(0x037573a0, &constructGParamListObject<GParamListObjectNpcEquipment, 0x1030e7acu>);
BOTW_EXPORT(0x0375fc08, &constructGParamListObject<GParamListObjectPrey, 0x1030e7f4u>);
BOTW_EXPORT(0x0375fed8,
            &constructGParamListObject<GParamListObjectAnimalFollowOffset, 0x1030e80cu>);
BOTW_EXPORT(0x0375fff4, &constructGParamListObject<GParamListObjectExtendedEntity, 0x1030e824u>);
BOTW_EXPORT(0x03760184, &constructGParamListObject<GParamListObjectBindActor, 0x1030e83cu>);
BOTW_EXPORT(0x0376032c, &constructGParamListObject<GParamListObjectEatTarget, 0x1030e854u>);
BOTW_EXPORT(0x037606a8, &constructGParamListObject<GParamListObjectAnimalUnit, 0x1030e86cu>);
BOTW_EXPORT(0x03760e90, &constructGParamListObject<GParamListObjectInsect, 0x1030e884u>);
BOTW_EXPORT(0x03760fa0, &constructGParamListObject<GParamListObjectFish, 0x1030e89cu>);
BOTW_EXPORT(0x03761274, &constructGParamListObject<GParamListObjectRope, 0x1030e8b4u>);
BOTW_EXPORT(0x03761720, &constructGParamListObject<GParamListObjectHorse, 0x1030e8ccu>);
BOTW_EXPORT(0x03761d34, &constructGParamListObject<GParamListObjectHorseUnit, 0x1030e8e4u>);
BOTW_EXPORT(0x03761fa8, &constructGParamListObject<GParamListObjectHorseObject, 0x1030e8fcu>);
BOTW_EXPORT(0x03762110, &constructGParamListObject<GParamListObjectHorseRider, 0x1030e914u>);
BOTW_EXPORT(0x03762940, &constructGParamListObject<GParamListObjectHorseCreator, 0x1030e92cu>);
BOTW_EXPORT(0x03762adc, &constructGParamListObject<GParamListObjectGiantArmorSlot, 0x1030e944u>);
BOTW_EXPORT(0x037632d4, &constructGParamListObject<GParamListObjectGuardian, 0x1030e974u>);
BOTW_EXPORT(0x03763770, &constructGParamListObject<GParamListObjectMonsterShop, 0x1030e98cu>);
BOTW_EXPORT(0x037638d8, &constructGParamListObject<GParamListObjectSwarm, 0x1030e9a4u>);
BOTW_EXPORT(0x03763aec, &constructGParamListObject<GParamListObjectGelEnemy, 0x1030e9bcu>);
BOTW_EXPORT(0x03764280, &constructGParamListObject<GParamListObjectNest, 0x1030e9d4u>);
BOTW_EXPORT(0x037643b4, &constructGParamListObject<GParamListObjectWizzrobe, 0x1030e9ecu>);
BOTW_EXPORT(0x03764844, &constructGParamListObject<GParamListObjectStalEnemy, 0x1030ea04u>);
BOTW_EXPORT(0x037649e0, &constructGParamListObject<GParamListObjectGuardianMini, 0x1030ea1cu>);
BOTW_EXPORT(0x03764d58, &constructGParamListObject<GParamListObjectClothReaction, 0x1030ea34u>);
BOTW_EXPORT(0x037655a4, &constructGParamListObject<GParamListObjectGlobal, 0x1030ea4cu>);
BOTW_EXPORT(0x03767f6c, &constructGParamListObject<GParamListObjectBeam, 0x1030ea64u>);
BOTW_EXPORT(0x0376807c, &constructGParamListObject<GParamListObjectAutoGen, 0x1030ea7cu>);
BOTW_EXPORT(0x03768434, &constructGParamListObject<GParamListObjectGolem, 0x1030eaacu>);
BOTW_EXPORT(0x037687ac, &constructGParamListObject<GParamListObjectHorseTargetedInfo, 0x1030eac4u>);
BOTW_EXPORT(0x037689bc, &constructGParamListObject<GParamListObjectWolfLink, 0x1030eadcu>);
BOTW_EXPORT(0x0376aa1c, &constructGParamListObject<GParamListObjectEvent, 0x1030eaf4u>);
BOTW_EXPORT(0x0376ae88, &constructGParamListObject<GParamListObjectGolemIK, 0x1030eb0cu>);
BOTW_EXPORT(0x0376b928, &constructGParamListObject<GParamListObjectPictureBook, 0x1030eb24u>);
BOTW_EXPORT(0x0376bc4c, &constructGParamListObject<GParamListObjectMotorcycle, 0x1030eb54u>);

} // namespace ksys::res
