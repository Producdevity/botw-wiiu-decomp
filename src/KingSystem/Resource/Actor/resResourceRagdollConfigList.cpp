// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceRagdollConfigList.h"

namespace ksys::res {

namespace {

static constexpr ParamIOResourceVtables kRagdollConfigListVtables = {
    0x1033df58u, 0x1033dcc8u, 0x1033dcd8u, 0x1033dd08u,
    0x1033e148u, 0x1033e1f0u, 0x1033e210u, 0x1033e200u,
};

} // namespace

RagdollConfigList::RagdollConfigList()
    : ParamIOResource("rgconfiglist", 0u, kRagdollConfigListVtables),
      mImpulseParamList(kListVtable), mCommonData(kObjVtable),
      mUpperLimitHeight(0.0f, "UpperLimitHight", "", "", &mCommonData, kParamF32Vtable),
      mLowerLimitHeight(0.0f, "LowerLimitHight", "", "", &mCommonData, kParamF32Vtable),
      mBodyParamList(kListVtable) {}

BOTW_EXPORT(0x0393c4cc, &constructParamIOResource<RagdollConfigList>);

} // namespace ksys::res
