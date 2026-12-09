// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonRotateTag4WaterApp.h"

namespace uking::ai {

void DungeonRotateTag4WaterApp::loadParams_() {
    getStaticParam(&mLv0_s, "Lv0");
    getStaticParam(&mLv1_s, "Lv1");
    getStaticParam(&mLv2_s, "Lv2");
    getStaticParam(&mLv3_s, "Lv3");
    getStaticParam(&mLv4_s, "Lv4");
    getStaticParam(&mLv5_s, "Lv5");
    getStaticParam(&mLv6_s, "Lv6");
    getStaticParam(&mLv7_s, "Lv7");
    getStaticParam(&mLv8_s, "Lv8");
    getStaticParam(&mLv9_s, "Lv9");
    getAITreeVariable(&mTargetRad_a, "TargetRad");
    getAITreeVariable(&mTargetRadMax_a, "TargetRadMax");
    getAITreeVariable(&mTargetRadMin_a, "TargetRadMin");
}

BOTW_EXPORT(0x02588d20, &DungeonRotateTag4WaterApp::loadParams_);

} // namespace uking::ai
