// Dual-mode Wii U / native layout.
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

template <u32 TargetAddr> bool forwardPredBool(const ksys::act::ai::ActionBase* self) {
    return botw::abi::call<bool>(TargetAddr, self);
}

template <u8 FlagBit, u32 FnOffset, u32 StrAddr>
bool flagOrNamedChildBool(const ksys::act::ai::Ai* self) {
    if (self->mFlags.isOn(FlagBit))
        return true;
    if (!aiIsCurrentChildRaw(self, rodataStr<StrAddr>("")))
        return false;
    return forwardChildBool<FnOffset>(self);
}

template <u32 FnOffset, u32 StrAddr> bool namedChildBool(const ksys::act::ai::Ai* self) {
    if (!aiIsCurrentChildRaw(self, rodataStr<StrAddr>("")))
        return false;
    return forwardChildBool<FnOffset>(self);
}

BOTW_EXPORT(0x024cf604, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x024d7fc8, (&forwardPredBool<0x037b7e30u>));
BOTW_EXPORT(0x024d9c9c, (&forwardPredBool<0x037b7e30u>));
BOTW_EXPORT(0x024e1504, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100cbb90u>));
BOTW_EXPORT(0x024eeb90, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x024f0d40, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x0250921c, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x0250a464, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100d2becu>));
BOTW_EXPORT(0x0251600c, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100d4e44u>));
BOTW_EXPORT(0x025311a8, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x02598124, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x0259857c, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x025a9144, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x025aeecc, (&forwardOrFlagBool<0x02u, 0x24u>));
BOTW_EXPORT(0x025b8a60, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100ec474u>));
BOTW_EXPORT(0x025bb3d0, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x025bb40c, (&forwardOrFlagBool<0x01u, 0x2cu>));
BOTW_EXPORT(0x025bb470, (&forwardOrFlagBool<0x02u, 0x24u>));
BOTW_EXPORT(0x025cc6f8, (&namedChildBool<0x2cu, 0x100edfe8u>));
BOTW_EXPORT(0x025cc788, (&namedChildBool<0x24u, 0x100edff0u>));
BOTW_EXPORT(0x025cdc3c, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100ee1a0u>));
BOTW_EXPORT(0x025cfea0, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100ee870u>));
BOTW_EXPORT(0x025d1440, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100eed8cu>));
BOTW_EXPORT(0x025d4734, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100ef5d0u>));
BOTW_EXPORT(0x025d47dc, (&flagOrNamedChildBool<0x02u, 0x24u, 0x100ef5e0u>));
BOTW_EXPORT(0x025dbc60, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x025dee24, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x025e1458, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100f0990u>));
BOTW_EXPORT(0x025e1500, (&flagOrNamedChildBool<0x02u, 0x24u, 0x100f0998u>));
BOTW_EXPORT(0x025e6e24, (&namedChildBool<0x2cu, 0x100f11f8u>));
BOTW_EXPORT(0x025f01ec, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100f1bf8u>));
BOTW_EXPORT(0x025f0294, (&flagOrNamedChildBool<0x02u, 0x24u, 0x100f1c08u>));
BOTW_EXPORT(0x0260a9b8, (&namedChildBool<0x34u, 0x100f60f8u>));
BOTW_EXPORT(0x02621d18, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100f93d0u>));
BOTW_EXPORT(0x0262813c, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x0262966c, (&forwardChildBool<0x24u>));
BOTW_EXPORT(0x0263ad88, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x100fd030u>));
BOTW_EXPORT(0x0263ae30, (&flagOrNamedChildBool<0x02u, 0x24u, 0x100fd038u>));
BOTW_EXPORT(0x02659774, (&namedChildBool<0x2cu, 0x10101a74u>));
BOTW_EXPORT(0x02659804, (&flagOrNamedChildBool<0x02u, 0x24u, 0x10101a7cu>));
BOTW_EXPORT(0x02688da0, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1010980cu>));
BOTW_EXPORT(0x026a06b4, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x026a06f0, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1010c498u>));
BOTW_EXPORT(0x026c51b4, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x026c8af8, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x026d815c, (&forwardChildBool<0x24u>));
BOTW_EXPORT(0x0273a1ac, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x0273b584, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x10121298u>));
BOTW_EXPORT(0x02740e04, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x027440bc, (&namedChildBool<0x2cu, 0x10122638u>));
BOTW_EXPORT(0x0274d378, (&namedChildBool<0x34u, 0x10123a44u>));
BOTW_EXPORT(0x02754120, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x101245c4u>));
BOTW_EXPORT(0x02755f5c, (&namedChildBool<0x34u, 0x10124974u>));
BOTW_EXPORT(0x02757980, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x02765ba0, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x10127c70u>));
BOTW_EXPORT(0x027673fc, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x10127fa4u>));
BOTW_EXPORT(0x027684f8, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x101285f8u>));
BOTW_EXPORT(0x027d86dc, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x027debb8, (&namedChildBool<0x34u, 0x10134b74u>));
BOTW_EXPORT(0x027e093c, (&namedChildBool<0x34u, 0x10134e40u>));
BOTW_EXPORT(0x027e1060, (&forwardChildBool<0x24u>));
BOTW_EXPORT(0x027e332c, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x027e3368, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x10135740u>));
BOTW_EXPORT(0x027ead44, (&namedChildBool<0x2cu, 0x101376e0u>));
BOTW_EXPORT(0x027eadd4, (&namedChildBool<0x24u, 0x101376e8u>));
BOTW_EXPORT(0x027eb358, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x10137888u>));
BOTW_EXPORT(0x027eb400, (&flagOrNamedChildBool<0x02u, 0x24u, 0x10137890u>));
BOTW_EXPORT(0x0284c6d8, (&forwardOrFlagBool<0x01u, 0x2cu>));
BOTW_EXPORT(0x0284c73c, (&forwardOrFlagBool<0x02u, 0x24u>));
BOTW_EXPORT(0x0284d134, (&forwardOrFlagBool<0x01u, 0x2cu>));
BOTW_EXPORT(0x0284d198, (&forwardOrFlagBool<0x02u, 0x24u>));
BOTW_EXPORT(0x0284ef6c, (&forwardOrFlagBool<0x01u, 0x2cu>));
BOTW_EXPORT(0x0284efd0, (&forwardOrFlagBool<0x02u, 0x24u>));
BOTW_EXPORT(0x02854eac, (&namedChildBool<0x2cu, 0x10146ab0u>));
BOTW_EXPORT(0x02855d28, (&forwardChildBool<0x24u>));
BOTW_EXPORT(0x0287f518, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1014ca64u>));
BOTW_EXPORT(0x0289e2c4, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x0290b35c, (&flagOrNamedChildBool<0x02u, 0x24u, 0x1016173cu>));
BOTW_EXPORT(0x02935c78, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1016a800u>));
BOTW_EXPORT(0x0295f458, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1016e178u>));
BOTW_EXPORT(0x02960828, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x02960864, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1016e378u>));
BOTW_EXPORT(0x02960d38, (&forwardChildBool<0x34u>));
BOTW_EXPORT(0x02960d74, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1016e598u>));
BOTW_EXPORT(0x02962a4c, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1016e770u>));
BOTW_EXPORT(0x02962eb4, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1016e9f0u>));
BOTW_EXPORT(0x0296357c, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x1016eb90u>));
BOTW_EXPORT(0x0298a948, (&flagOrNamedChildBool<0x01u, 0x2cu, 0x10174a38u>));

} // namespace uking::ai
