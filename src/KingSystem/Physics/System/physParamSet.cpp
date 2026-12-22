// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physParamSet.h"

#include <new>

namespace ksys::phys {

ParamSet::ParamSet()
    : use_rigid_body_set_num(0, "use_rigid_body_set_num", "use_rigid_body_set_num", "", &obj,
                             kParamS32Vtable),
      use_character_controller(false, "use_character_controller", "use_character_controller", "",
                               &obj, kParamBoolVtable),
      use_ragdoll(false, "use_ragdoll", "use_ragdoll", "", &obj, kParamBoolVtable),
      use_support_bone(false, "use_support_bone", "use_support_bone", "", &obj, kParamBoolVtable),
      use_cloth(false, "use_cloth", "use_cloth", "", &obj, kParamBoolVtable),
      use_contact_info(false, "use_contact_info", "use_contact_info", "", &obj, kParamBoolVtable),
      use_system_group_handler(true, "use_system_group_handler", "use_system_group_handler", "",
                               &obj, kParamBoolVtable),
      use_edge_rigid_body_num(0, "use_edge_rigid_body_num", "use_edge_rigid_body_num", "", &obj,
                              kParamS32Vtable) {
#if BOTW_GUEST_LAYOUT
    mVtable = gptr<const void>::from_raw(kVtable);
#endif
    rigid_body_sets.mBuffer = nullptr;
    rigid_body_sets.mSize = 0;
}

ParamSet* ParamSet::construct(ParamSet* self) {
    if (!self) {
#if BOTW_GUEST_LAYOUT
        self =
            botw::abi::call<ParamSet*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(ParamSet)));
        if (!self)
            return nullptr;
#else
        return new ParamSet();
#endif
    }
    new (self) ParamSet();
    return self;
}

BOTW_EXPORT(0x034c89e4, &ParamSet::construct);

} // namespace ksys::phys
