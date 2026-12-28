// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "KingSystem/Resource/resParamIOResource.h"
#include "container/seadBuffer.h"

namespace ksys::res {

class LifeCondition : public ParamIOResource {
  public:
    void parseArray(const agl::utl::ResParameterObj* data, agl::utl::IParameterObj* obj,
                    sead::Buffer<agl::utl::Parameter<sead::SafeString>>* buffer,
                    const sead::SafeString& key, const sead::SafeString& desc, void* heap);
    bool parse_(u8* data, u32 size, void* heap);

    agl::utl::ParameterObj mInvalidWeathersObj;
    agl::utl::ParameterObj mInvalidTimesObj;
    agl::utl::ParameterObj mDisplayDistanceObj;
    agl::utl::ParameterObj mDeleteWeathersObj;
    agl::utl::ParameterObj mDeleteTimesObj;
    agl::utl::ParameterObj mBoundingYObj;
    agl::utl::ParameterObj mYLimitAlgorithmObj;

    sead::Buffer<agl::utl::Parameter<sead::SafeString>> mInvalidWeathersBuffer;
    sead::Buffer<agl::utl::Parameter<sead::SafeString>> mInvalidTimesBuffer;
    agl::utl::Parameter<f32> mDisplayDistance;
    agl::utl::Parameter<sead::SafeString> mBoundingY;
    agl::utl::Parameter<sead::SafeString> mYLimitAlgorithm;
    sead::Buffer<agl::utl::Parameter<sead::SafeString>> mDeleteWeathersBuffer;
    sead::Buffer<agl::utl::Parameter<sead::SafeString>> mDeleteTimesBuffer;
};
BOTW_CHECK_SIZE(LifeCondition, 0x35c);
BOTW_CHECK_OFFSET(LifeCondition, mInvalidWeathersObj, 0x240);
BOTW_CHECK_OFFSET(LifeCondition, mInvalidTimesObj, 0x25c);
BOTW_CHECK_OFFSET(LifeCondition, mDisplayDistanceObj, 0x278);
BOTW_CHECK_OFFSET(LifeCondition, mDeleteWeathersObj, 0x294);
BOTW_CHECK_OFFSET(LifeCondition, mDeleteTimesObj, 0x2b0);
BOTW_CHECK_OFFSET(LifeCondition, mBoundingYObj, 0x2cc);
BOTW_CHECK_OFFSET(LifeCondition, mYLimitAlgorithmObj, 0x2e8);
BOTW_CHECK_OFFSET(LifeCondition, mInvalidWeathersBuffer, 0x304);
BOTW_CHECK_OFFSET(LifeCondition, mInvalidTimesBuffer, 0x30c);
BOTW_CHECK_OFFSET(LifeCondition, mDisplayDistance, 0x314);
BOTW_CHECK_OFFSET(LifeCondition, mBoundingY, 0x324);
BOTW_CHECK_OFFSET(LifeCondition, mYLimitAlgorithm, 0x338);
BOTW_CHECK_OFFSET(LifeCondition, mDeleteWeathersBuffer, 0x34c);
BOTW_CHECK_OFFSET(LifeCondition, mDeleteTimesBuffer, 0x354);

} // namespace ksys::res
