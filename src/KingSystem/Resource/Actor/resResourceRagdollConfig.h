// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "utility/aglParameterList.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::res {

class RagdollConfig : public ParamIOResource {
  public:
    bool parse_(u8* data, u32 size, sead::Heap* heap);

    agl::utl::IParameterList mConfig;
};
BOTW_CHECK_OFFSET(RagdollConfig, mConfig, 0x240);

} // namespace ksys::res
