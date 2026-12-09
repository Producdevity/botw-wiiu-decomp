// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

template <u32 Size> struct SizedQuery : public ksys::act::ai::Query {
    u8 mFields[Size - sizeof(ksys::act::ai::Query)];
};

template <u32 Size, u32 VtableAddr, u32 ZeroMask, u32 SafeStrMask>
static SizedQuery<Size>* constructQueryEx(SizedQuery<Size>* self,
                                          const ksys::act::ai::Query::InitArg* arg) {
#if BOTW_GUEST_LAYOUT
    if (!self)
        self = botw::abi::call<SizedQuery<Size>*>(ksys::act::ai::Query::kOperatorNew, Size);
    if (self) {
        botw::abi::call<void>(ksys::act::ai::Query::kQueryCtor, self, arg);
        self->mVtable = gptr<const void>::from_raw(VtableAddr);
        u32 base = botw::host_to_guest(self) + 0x10u;
        for (u32 i = 0; i < 16; ++i) {
            if ((ZeroMask & (1u << i)) != 0u)
                *botw::guest_to_host<be<u32>>(base + i * 4u) = 0u;
            if ((SafeStrMask & (1u << i)) != 0u) {
                if (base + i * 4u != 0u) {
                    *botw::guest_to_host<be<u32>>(base + i * 4u) = 0x10263a00u;
                    *botw::guest_to_host<be<u32>>(base + i * 4u + 4u) =
                        sead::SafeString::kWiiUVtable;
                }
            }
        }
    }
    return self;
#else
    (void)arg;
    return self;
#endif
}

BOTW_EXPORT(
    0x02a41e0c,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10189ac0u>)); // BranchByGameOver
BOTW_EXPORT(
    0x02a43308,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1018a030u>)); // CanMarkMapPin
BOTW_EXPORT(0x02a43de4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1018a2a0u>)); // Check100EnemyActiveTiming
BOTW_EXPORT(0x02a46c3c, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x1018aadcu>)); // CheckActorAction13
BOTW_EXPORT(0x02a489d8,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1018ae9cu>)); // CheckActorAction14_2
BOTW_EXPORT(
    0x02a4b35c,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1018b1ecu>)); // CheckAppPoint
BOTW_EXPORT(0x02a4b4c4, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x1018b288u>)); // CheckAppShopSelect
BOTW_EXPORT(0x02a4c67c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1018b7e0u>)); // CheckBalladOfHeroActiveTiming
BOTW_EXPORT(0x02a4fa88,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1018c2e4u>)); // CheckDeadHorseResistered
BOTW_EXPORT(0x02a4fbc4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1018c578u>)); // CheckDeadlyQuestEscapeTiming
BOTW_EXPORT(0x02a53db8,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1018d2f0u>)); // CheckDuringBloodyMoon
BOTW_EXPORT(0x02a546a4, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x1018d578u>)); // CheckDyeShopSelect
BOTW_EXPORT(
    0x02a55214,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1018d7dcu>)); // CheckE3Mode
BOTW_EXPORT(
    0x02a5ac08,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1018ec48u>)); // CheckExistArrow
BOTW_EXPORT(
    0x02a62704,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10190764u>)); // CheckGiveReward
BOTW_EXPORT(0x02a62f48,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x101909dcu>)); // CheckHasManifactureArmor
BOTW_EXPORT(0x02a63a60,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10190a68u>)); // CheckHorseCustomizeSelect
BOTW_EXPORT(0x02a63dcc,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10190b14u>)); // CheckHorseDeadCause
BOTW_EXPORT(0x02a64020,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10190b8cu>)); // CheckHorseRegistered
BOTW_EXPORT(0x02a64138, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x10190c2cu>)); // CheckHorseTakenOut
BOTW_EXPORT(0x02a64b78,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10190f30u>)); // CheckItemShopDecide
BOTW_EXPORT(0x02a64d0c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10190fd4u>)); // CheckItemShopPorchVacancy
BOTW_EXPORT(0x02a650b4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10191070u>)); // CheckItemShopSelect
BOTW_EXPORT(0x02a65464,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019110cu>)); // CheckItemShopSelectBuy
BOTW_EXPORT(0x02a6646c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10191610u>)); // CheckManufactResult
BOTW_EXPORT(0x02a67a1c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10191b0cu>)); // CheckMasterSwordState
BOTW_EXPORT(0x02a6852c, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x10191b98u>)); // CheckMaterialValue
BOTW_EXPORT(0x02a69404,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10191f24u>)); // CheckMiniGameTimeOver
BOTW_EXPORT(0x02a69510,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019219cu>)); // CheckNumOfBuyPicture
BOTW_EXPORT(0x02a6a09c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10192438u>)); // CheckOwnedHorseFamiliarity
BOTW_EXPORT(0x02a6b9bc,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10192818u>)); // CheckPlacedItemSaled
BOTW_EXPORT(0x02a6d34c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10192facu>)); // CheckPlayerFastFadeDead
BOTW_EXPORT(0x02a6ea38,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x101934bcu>)); // CheckPlayerPullSwordFailEnd
BOTW_EXPORT(0x02a6f588,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10193548u>)); // CheckPlayerRideHorse
BOTW_EXPORT(0x02a72128, (&ksys::act::ai::Query::constructQuery<
                            ksys::act::ai::Query, 0x10193db4u>)); // CheckPlayerTemperatureCondition
BOTW_EXPORT(
    0x02a741b4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019453cu>)); // CheckProConUse
BOTW_EXPORT(0x02a752d0,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10194868u>)); // CheckRankOfEnemyAttackedNPC
BOTW_EXPORT(0x02a754a8,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10194ad4u>)); // CheckReceiveTerrorLevel
BOTW_EXPORT(0x02a75d74,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10194d74u>)); // CheckResultOfNPCConflict
BOTW_EXPORT(
    0x02a785a4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101957acu>)); // CheckSellResult
BOTW_EXPORT(0x02a79aac,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10195d30u>)); // CheckSiteBossDamageAnm
BOTW_EXPORT(
    0x02a7a8c4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10195da8u>)); // CheckStage
BOTW_EXPORT(
    0x02a7b550,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101962e0u>)); // CheckTerrorLevel
BOTW_EXPORT(
    0x02a7cb70,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10196618u>)); // CheckTimeType
BOTW_EXPORT(0x02a7d408,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10196a88u>)); // CheckTypeOfOwnedHorseForEvent
BOTW_EXPORT(0x02a7dca4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10196d18u>)); // CheckTypeOfWildHorseAssociated
BOTW_EXPORT(
    0x02a7f0e8,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101971f4u>)); // CheckWarpMist
BOTW_EXPORT(
    0x02a80238,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101976ecu>)); // CheckWeather
BOTW_EXPORT(0x02a839ac, (&ksys::act::ai::Query::constructQuery<
                            ksys::act::ai::Query, 0x101983b4u>)); // ComparePlayerFireResistantLevel
BOTW_EXPORT(
    0x02a87dc8,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10199538u>)); // EnemyDieCheck
BOTW_EXPORT(
    0x02a88f94,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10199848u>)); // GeneralChoice2
BOTW_EXPORT(
    0x02a890f0,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101998c8u>)); // GeneralChoice3
BOTW_EXPORT(
    0x02a8924c,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10199948u>)); // GeneralChoice4
BOTW_EXPORT(
    0x02a893a8,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10199bb4u>)); // GeneralChoice8
BOTW_EXPORT(0x02a89c1c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x10199e2cu>)); // HasArmorAlreadyDyed
BOTW_EXPORT(
    0x02a8a718,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x10199eb8u>)); // HasArmorDye
BOTW_EXPORT(
    0x02a8bf90,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019a2bcu>)); // HasEnoughPayment
BOTW_EXPORT(
    0x02a8c340,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019a348u>)); // HasItemDye
BOTW_EXPORT(0x02a8c688,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019a5c0u>)); // HasItemDyeSpecifiedColor
BOTW_EXPORT(0x02a918c4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019b668u>)); // IsAppAlreadyExchanged
BOTW_EXPORT(0x02a91bc4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019b790u>)); // IsArriveAnchorForRain
BOTW_EXPORT(
    0x02a929a4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019bc30u>)); // IsAwakened
BOTW_EXPORT(0x02a94210,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019c2fcu>)); // IsCurrentAocFieldStage
BOTW_EXPORT(0x02a94a24,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019c560u>)); // IsCurrentCDungeonStage
BOTW_EXPORT(0x02a95238,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019c7c4u>)); // IsCurrentMainFieldDungeonStage
BOTW_EXPORT(0x02a95a4c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019ca34u>)); // IsCurrentMainFieldStage
BOTW_EXPORT(0x02a96334, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x1019ccacu>)); // IsEquipedDyedArmor
BOTW_EXPORT(0x02a96e5c,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019cf24u>)); // IsEquippedEnableDye
BOTW_EXPORT(0x02a979b4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019d19cu>)); // IsEquippedWithLowerBody
BOTW_EXPORT(0x02a98c04, (&ksys::act::ai::Query::constructQuery<
                            ksys::act::ai::Query, 0x1019d5fcu>)); // IsHorseFamiliarityPassedAlready
BOTW_EXPORT(
    0x02a99428,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019d674u>)); // IsHorseNumMax
BOTW_EXPORT(0x02a99544,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019d8e0u>)); // IsIgnitionByArrowFire
BOTW_EXPORT(
    0x02a99ddc,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019d984u>)); // IsItemInStock
BOTW_EXPORT(0x02a9a184, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x1019dcbcu>)); // IsNeedEquipWeapon
BOTW_EXPORT(0x02a9b0e8,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019df34u>)); // IsNoEquipArmorAnyTarget
BOTW_EXPORT(0x02a9c4f8,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019e41cu>)); // IsOnEnterDungeonFlag
BOTW_EXPORT(0x02a9cd28, (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                               0x1019e688u>)); // IsOnInstEventFlag
BOTW_EXPORT(
    0x02a9e88c,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019eda8u>)); // IsPlayerGrounded
BOTW_EXPORT(0x02aa02f8,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019f2f0u>)); // IsRest
BOTW_EXPORT(
    0x02aa0ab8,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x1019f55cu>)); // IsRideHorse
BOTW_EXPORT(0x02aa27f4,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019fca4u>)); // IsSuccessEndLastDemoAction
BOTW_EXPORT(0x02aa30a0,
            (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query,
                                                   0x1019ff10u>)); // IsTerrorDisappeared
BOTW_EXPORT(
    0x02aa403c,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a03b0u>)); // IsWeaponDrawn
BOTW_EXPORT(
    0x02aa539c,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a06a4u>)); // RandomChoice2
BOTW_EXPORT(
    0x02aa54ac,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a0908u>)); // RandomChoice3
BOTW_EXPORT(
    0x02aa5ce4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a0980u>)); // RandomChoice4
BOTW_EXPORT(
    0x02aa5df4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a09f8u>)); // RandomChoice8
BOTW_EXPORT(
    0x02aa79b4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a1218u>)); // WhatCurrentItem
BOTW_EXPORT(
    0x02aa82a4,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a147cu>)); // WhatDayOfTheWeek
BOTW_EXPORT(
    0x02aa8afc,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a16e0u>)); // WhatDungeonType
BOTW_EXPORT(
    0x02aa9330,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x101a1944u>)); // WhatMoonName
BOTW_EXPORT(
    0x0315ec68,
    (&ksys::act::ai::Query::constructQuery<ksys::act::ai::Query, 0x102886e0u>)); // DummyQuery

BOTW_EXPORT(0x02a447ac, (&constructQueryEx<24, 0x1018a708u, 0x0u, 0x1u>)); // CheckActorAction
BOTW_EXPORT(0x02a4d060, (&constructQueryEx<24, 0x1018ba6cu, 0x0u, 0x1u>)); // CheckContainerItem
BOTW_EXPORT(0x02a4d9bc, (&constructQueryEx<24, 0x1018bd78u, 0x3u, 0x0u>)); // CheckCookResultStatus
BOTW_EXPORT(0x02a4e808, (&constructQueryEx<24, 0x1018bfecu, 0x0u, 0x1u>)); // CheckCurrentMap
BOTW_EXPORT(0x02a4f18c,
            (&constructQueryEx<20, 0x1018c26cu, 0x1u, 0x0u>)); // CheckCurseRRetryEverOnce
BOTW_EXPORT(0x02a52484,
            (&constructQueryEx<20, 0x1018cdccu, 0x1u, 0x0u>)); // CheckDistanceFromPlayer
BOTW_EXPORT(0x02a53180, (&constructQueryEx<24, 0x1018d084u, 0x3u, 0x0u>)); // CheckDownloadItemNum
BOTW_EXPORT(0x02a55acc, (&constructQueryEx<28, 0x1018da6cu, 0x4u, 0x1u>)); // CheckEatActor
BOTW_EXPORT(0x02a564d0,
            (&constructQueryEx<20, 0x1018dce8u, 0x1u, 0x0u>)); // CheckElapsedTimeOfMiniGame
BOTW_EXPORT(0x02a5804c, (&constructQueryEx<24, 0x1018e39cu, 0x0u, 0x1u>)); // CheckEquipItemType
BOTW_EXPORT(0x02a59308, (&constructQueryEx<24, 0x1018e690u, 0x0u, 0x1u>)); // CheckEquipment
BOTW_EXPORT(0x02a5b7dc,
            (&constructQueryEx<20, 0x1018eed8u, 0x1u, 0x0u>)); // CheckExtraEnergyOfPlayer
BOTW_EXPORT(0x02a5c420, (&constructQueryEx<20, 0x1018f168u, 0x1u, 0x0u>)); // CheckExtraLifeOfPlayer
BOTW_EXPORT(0x02a5d048, (&constructQueryEx<24, 0x1018f42cu, 0x3u, 0x0u>)); // CheckFadeState
BOTW_EXPORT(0x02a5dbfc, (&constructQueryEx<20, 0x1018f6b0u, 0x1u, 0x0u>)); // CheckFame
BOTW_EXPORT(0x02a5e534, (&constructQueryEx<24, 0x1018f92cu, 0x0u, 0x1u>)); // CheckFlag
BOTW_EXPORT(0x02a642bc,
            (&constructQueryEx<20, 0x10190ea8u, 0x1u, 0x0u>)); // CheckIsOpenItemCategory
BOTW_EXPORT(0x02a657f0,
            (&constructQueryEx<24, 0x10191394u, 0x0u, 0x1u>)); // CheckLastDamageAttacker
BOTW_EXPORT(0x02a66fc0, (&constructQueryEx<24, 0x10191894u, 0x0u, 0x1u>)); // CheckMapArea
BOTW_EXPORT(0x02a6bb58, (&constructQueryEx<20, 0x10192a9cu, 0x1u, 0x0u>)); // CheckPlayerDeadCause
BOTW_EXPORT(0x02a6c728, (&constructQueryEx<20, 0x10192d34u, 0x1u, 0x0u>)); // CheckPlayerEquip
BOTW_EXPORT(0x02a6de78, (&constructQueryEx<20, 0x10193244u, 0x1u, 0x0u>)); // CheckPlayerHellType
BOTW_EXPORT(0x02a70950, (&constructQueryEx<20, 0x10193b3cu, 0x1u, 0x0u>)); // CheckPlayerState
BOTW_EXPORT(0x02a72cb0, (&constructQueryEx<20, 0x1019404cu, 0x1u, 0x0u>)); // CheckPlayerWeaponFired
BOTW_EXPORT(0x02a738bc, (&constructQueryEx<24, 0x101942d8u, 0x0u, 0x1u>)); // CheckPorchInItem
BOTW_EXPORT(0x02a749f0, (&constructQueryEx<20, 0x101947b8u, 0x1u, 0x0u>)); // CheckRainRatio
BOTW_EXPORT(0x02a7665c, (&constructQueryEx<24, 0x10195020u, 0x0u, 0x1u>)); // CheckRoad
BOTW_EXPORT(0x02a770fc, (&constructQueryEx<20, 0x101952a4u, 0x1u, 0x0u>)); // CheckRupee
BOTW_EXPORT(0x02a77a24, (&constructQueryEx<24, 0x10195534u, 0x0u, 0x1u>)); // CheckSelectPicture
BOTW_EXPORT(0x02a790ec,
            (&constructQueryEx<24, 0x10195a44u, 0x0u, 0x1u>)); // CheckShopSelectedItemName
BOTW_EXPORT(0x02a7e818, (&constructQueryEx<20, 0x10196f8cu, 0x1u, 0x0u>)); // CheckVacancyItem
BOTW_EXPORT(0x02a7f934, (&constructQueryEx<20, 0x10197484u, 0x1u, 0x0u>)); // CheckWeaponVacancyItem
BOTW_EXPORT(0x02a844ec, (&constructQueryEx<20, 0x10198638u, 0x1u, 0x0u>)); // ComparePlayerHeart
BOTW_EXPORT(0x02a84e14, (&constructQueryEx<20, 0x101988bcu, 0x1u, 0x0u>)); // ComparePlayerMaxHeart
BOTW_EXPORT(0x02a85740,
            (&constructQueryEx<20, 0x10198b40u, 0x1u, 0x0u>)); // ComparePlayerMaxStamina
BOTW_EXPORT(0x02a860a8,
            (&constructQueryEx<20, 0x10198dc4u, 0x1u, 0x0u>)); // ComparePlayerOriginalHeart
BOTW_EXPORT(0x02a88618, (&constructQueryEx<20, 0x101997c8u, 0x1u, 0x0u>)); // EnemyRestLifeRate
BOTW_EXPORT(0x02a8d18c, (&constructQueryEx<20, 0x1019a88cu, 0x1u, 0x0u>)); // HasPorchArrow
BOTW_EXPORT(0x02a8e498, (&constructQueryEx<24, 0x1019ae28u, 0x3u, 0x0u>)); // HasPorchItemByCategory
BOTW_EXPORT(0x02a8f40c,
            (&constructQueryEx<24, 0x1019b0d4u, 0x3u, 0x0u>)); // HasPouchItemByPouchCategory
BOTW_EXPORT(0x02a90b8c, (&constructQueryEx<20, 0x1019b5dcu, 0x1u, 0x0u>)); // HasSpecificArmorSeries
BOTW_EXPORT(0x02a9bc10, (&constructQueryEx<20, 0x1019e1b8u, 0x1u, 0x0u>)); // IsOffLinkTag
BOTW_EXPORT(0x02a9dccc, (&constructQueryEx<20, 0x1019eb30u, 0x1u, 0x0u>)); // IsOwnedHorseAssociated
BOTW_EXPORT(0x02aa1acc, (&constructQueryEx<24, 0x1019fa38u, 0x0u, 0x1u>)); // IsSoldOut
BOTW_EXPORT(0x02aa4938, (&constructQueryEx<28, 0x101a062cu, 0x7u, 0x0u>)); // KeyInputCheck

} // namespace uking::query
