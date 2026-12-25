// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAIProgram.h"
#include "botw/globals.h"

namespace ksys::res {

namespace {

using agl::utl::ParameterBase;
using agl::utl::ParameterType;

template <typename R> R callParameterVirtual(const ParameterBase* param, u32 vtable_offset) {
#if BOTW_GUEST_LAYOUT
    const u32 fn = *botw::guest_to_host<be<u32>>(param->mVtable.raw() + vtable_offset);
    return botw::abi::call<R>(fn, param);
#else
    (void)param;
    (void)vtable_offset;
    return R{};
#endif
}

ParameterType getParameterType(const ParameterBase* param) {
    return static_cast<ParameterType>(callParameterVirtual<u32>(param, 0x3cu));
}

template <typename T> const T* getParameterPtr(const ParameterBase* param) {
    return callParameterVirtual<const T*>(param, 0x44u);
}

} // namespace

const sead::Buffer<AIProgram::AIActionDef>&
AIProgram::getActionsOrAIs(act::ai::ActionType type) const {
    return type == act::ai::ActionType::AI ? mAIs : mActions;
}

const AIProgram::AIActionDef& AIProgram::getAction(act::ai::ActionType type, s32 index) const {
    const sead::Buffer<AIActionDef>& defs = getActionsOrAIs(type);
    const auto idx = static_cast<u32>(index);
#if BOTW_GUEST_LAYOUT
    // Address arithmetic is 32-bit, even for a null buffer.
    u32 addr = defs.mBuffer.raw();
    if (defs.isRangeValid(idx))
        addr += idx * static_cast<u32>(sizeof(AIActionDef));
    return *botw::guest_to_host<AIActionDef>(addr);
#else
    return defs[idx];
#endif
}

template <typename T>
bool AIProgram::getSInstParamImpl(gptr<const T>* value, const Definition& def,
                                  const sead::SafeString& param_name, ParameterType type,
                                  const T* default_value) const {
    const ParameterBase* param = findSInstParam(def.mSInstParams, param_name);
    if (!param || getParameterType(param) != type) {
        *value = default_value;
        return false;
    }
    *value = getParameterPtr<T>(param);
    return true;
}

bool AIProgram::getSInstParam(gptr<const char>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::StringRef,
                             botw::global_ptr_at<const char, 0x10263a00u>());
}

bool AIProgram::getSInstParam(sead::SafeString* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    const ParameterBase* param = findSInstParam(def.mSInstParams, param_name);
    if (!param || getParameterType(param) != ParameterType::StringRef) {
        value->assignVirtual(botw::global_at<sead::SafeString, 0x10549fecu>());
        return false;
    }
    botw::GuestLocal<sead::SafeString> str(getParameterPtr<char>(param));
    value->assignVirtual(*str);
    return true;
}

bool AIProgram::getSInstParam(gptr<const be<s32>>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::Int,
                             botw::global_ptr_at<const be<s32>, 0x10316c20u>());
}

bool AIProgram::getSInstParam(gptr<const be<f32>>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::F32,
                             botw::global_ptr_at<const be<f32>, 0x10316c24u>());
}

bool AIProgram::getSInstParam(gptr<const sead::Vector3f>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::Vec3,
                             botw::global_ptr_at<const sead::Vector3f, 0x10549dd0u>());
}

bool AIProgram::getSInstParam(gptr<const be<bool>>* value, const Definition& def,
                              const sead::SafeString& param_name) const {
    return getSInstParamImpl(value, def, param_name, ParameterType::Bool,
                             botw::global_ptr_at<const be<bool>, 0x10316c28u>());
}

BOTW_EXPORT(0x037751c0, &AIProgram::getActionsOrAIs);
BOTW_EXPORT_OVERLOAD(0x03774db0,
                     bool (AIProgram::*)(gptr<const char>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03774e54,
                     bool (AIProgram::*)(sead::SafeString*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03774f30,
                     bool (AIProgram::*)(gptr<const be<s32>>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03774fd4,
                     bool (AIProgram::*)(gptr<const be<f32>>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x03775078,
                     bool (AIProgram::*)(gptr<const sead::Vector3f>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);
BOTW_EXPORT_OVERLOAD(0x0377511c,
                     bool (AIProgram::*)(gptr<const be<bool>>*, const AIProgram::Definition&,
                                         const sead::SafeString&) const,
                     &AIProgram::getSInstParam);

} // namespace ksys::res
