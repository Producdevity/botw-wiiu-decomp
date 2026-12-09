// Adapted from open-ead/agl (see CREDITS.md) and verified against Wii U v208.
#include "utility/aglParameterList.h"

namespace agl::utl {

namespace {

[[maybe_unused]] void setParameterListName(IParameterList* self, const sead::SafeString* name) {
    self->mNameHash = botw::abi::call<u32>(ParameterBase::kCalcHash, name);
}

} // namespace

BOTW_EXPORT(0x03ad4148, &setParameterListName);

} // namespace agl::utl
