// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemRootBase.h"

namespace uking::ai {

void GolemRootBase::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mShaderASTargetBone_s, "ShaderASTargetBone");
    getStaticParam(&mBodyShaderSeqBank_s, "BodyShaderSeqBank");
    getStaticParam(&mArmRShaderSeqBank_s, "ArmRShaderSeqBank");
    getStaticParam(&mArmLShaderSeqBank_s, "ArmLShaderSeqBank");
    getStaticParam(&mUpperArmL_PartsKey_s, "UpperArmL_PartsKey");
    getStaticParam(&mLowerArmL_PartsKey_s, "LowerArmL_PartsKey");
    getStaticParam(&mUpperArmR_PartsKey_s, "UpperArmR_PartsKey");
    getStaticParam(&mLowerArmR_PartsKey_s, "LowerArmR_PartsKey");
    getStaticParam(&mChemicalFieldKey_s, "ChemicalFieldKey");
    getStaticParam(&mBodyDeactiveAS_s, "BodyDeactiveAS");
    getStaticParam(&mArmRDeactiveAS_s, "ArmRDeactiveAS");
    getStaticParam(&mArmLDeactiveAS_s, "ArmLDeactiveAS");
    getStaticParam(&mBodyActiveAS_s, "BodyActiveAS");
    getStaticParam(&mArmRActiveAS_s, "ArmRActiveAS");
    getStaticParam(&mArmLActiveAS_s, "ArmLActiveAS");
    getStaticParam(&mBodyMimicAS_s, "BodyMimicAS");
    getStaticParam(&mArmRMimicAS_s, "ArmRMimicAS");
    getStaticParam(&mArmLMimicAS_s, "ArmLMimicAS");
    getMapUnitParam(&mGolemTextureName_m, "GolemTextureName");
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

BOTW_EXPORT(0x02663b64, &GolemRootBase::loadParams_);

} // namespace uking::ai
