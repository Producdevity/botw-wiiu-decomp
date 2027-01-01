#include "Game/Actor/actStaticInit.h"

namespace uking::actor_init {
namespace {
enum class Defaults {
    Enums,
    Bounds,
    TaggedBounds,
    BoundsWithOffset,
    Colors,
    TaggedColors,
    ExtendedColors
};

struct ActorEnumNames {
    std::array<u32, 12> addresses;
};

template <Defaults Kind, u32 Base, u32 Constructor, ActorEnumNames Names,
          u32 ArrayConstructor = 0x0420cbd8u, bool ReverseLastPair = false>
void initializeActorEnums() {
#if BOTW_GUEST_LAYOUT
    constexpr u32 max_float = 0x7f7fffffu;
    if constexpr (Kind != Defaults::Enums) {
        writeGlobalU32(Base, 0);
        writeGlobalU32(Base + 4, 0x7f800000u);
        writeGlobalU32(Base + 8, max_float);
        writeGlobalU32(Base + 12, kDefaultFlagWord);
    }
    if constexpr (Kind == Defaults::TaggedBounds) {
        writeGlobalU8(Base + 0x10, 0);
        writeGlobalU8(Base + 0x11, kDefaultTagByte);
    }
    if constexpr (Kind == Defaults::BoundsWithOffset) {
        writeGlobalU32(Base + 0x10, 0);
        writeGlobalU32(Base + 0x14, 0);
    }
    if constexpr (Kind == Defaults::ExtendedColors) {
        for (u32 i = 0; i < 4; ++i)
            writeGlobalU32(Base + 0x10 + i * 4, 0);
        writeGlobalU8(Base + 0x20, 0);
        writeGlobalU8(Base + 0x21, kDefaultTagByte);
    }
    if constexpr (Kind == Defaults::Colors || Kind == Defaults::TaggedColors ||
                  Kind == Defaults::ExtendedColors) {
        if constexpr (Kind == Defaults::TaggedColors) {
            writeGlobalU8(Base + 0x10, 0);
            writeGlobalU8(Base + 0x11, kDefaultTagByte);
        }
        constexpr u32 colors = Base + (Kind == Defaults::ExtendedColors ? 0x24
                                       : Kind == Defaults::TaggedColors ? 0x14
                                                                        : 0x10);
        writeColorTable(colors, 0, 0x3f800000u, 0x3f000000u);
        for (u32 i = 0; i < 3; ++i)
            writeGlobalU32(colors + 0x130 + 4 * i, max_float);
    }
    std::array<EnumDescStrings, 6> strings{};
    for (u32 i = 0; i < strings.size(); ++i)
        strings[i] = {Names.addresses[2 * i], Names.addresses[2 * i + 1]};
    initSharedEnumDescs(strings, ArrayConstructor, Constructor, ReverseLastPair);
#endif
}

#if BOTW_GUEST_LAYOUT
constexpr ActorEnumNames enumNames(u32 base) {
    return {{base + 176u, base + 220u, base + 344u, base + 232u, base + 24u, base + 64u,
             base + 244u, base + 0u, base + 80u, base + 120u, base + 132u, base + 12u}};
}
#endif

} // namespace

BOTW_EXPORT(0x021b09f4, (&initializeActorEnums<Defaults::Colors, 0x104a9034u, 0x021b1880u,
                                               enumNames(0x1003fe1cu), 0x0200c00cu>));
BOTW_EXPORT(0x021b5088, (&initializeActorEnums<Defaults::Colors, 0x104a91ecu, 0x021b5d44u,
                                               enumNames(0x10040a8cu), 0x0200c00cu>));
BOTW_EXPORT(0x021b6470, (&initializeActorEnums<Defaults::Colors, 0x104a9338u, 0x021b712cu,
                                               enumNames(0x10040e14u), 0x0200c00cu>));
BOTW_EXPORT(
    0x021c7404,
    (&initializeActorEnums<Defaults::Bounds, 0x104a9a24u, 0x021c8020u,
                           ActorEnumNames{{0x10044378u, 0x100443a4u, 0x10044454u, 0x100443b0u,
                                           0x100443bcu, 0x100443e4u, 0x100444e8u, 0x10044360u,
                                           0x100443f4u, 0x1004441cu, 0x10044428u, 0x1004436cu}},
                           0x0200c00cu>));
BOTW_EXPORT(
    0x02423e48,
    (&initializeActorEnums<Defaults::Bounds, 0x104c61f4u, 0x02424560u,
                           ActorEnumNames{{0x100b0ec0u, 0x100b0eecu, 0x100b0f9cu, 0x100b0ef8u,
                                           0x100b0f04u, 0x100b0f2cu, 0x100b1030u, 0x100b0ea8u,
                                           0x100b0f3cu, 0x100b0f64u, 0x100b0f70u, 0x100b0eb4u}}>));
BOTW_EXPORT(
    0x0242c504,
    (&initializeActorEnums<Defaults::TaggedColors, 0x104c689cu, 0x0242d120u,
                           ActorEnumNames{{0x100b2ee4u, 0x100b2f10u, 0x100b2fc0u, 0x100b2f1cu,
                                           0x100b2f28u, 0x100b2f50u, 0x100b3054u, 0x100b2eccu,
                                           0x100b2f60u, 0x100b2f88u, 0x100b2f94u, 0x100b2ed8u}}>));
BOTW_EXPORT(0x024340a4, (&initializeActorEnums<Defaults::TaggedColors, 0x104c6ec0u, 0x02435540u,
                                               enumNames(0x100b437cu)>));
BOTW_EXPORT(
    0x02452a88,
    (&initializeActorEnums<Defaults::Bounds, 0x104c83fcu, 0x024531a0u,
                           ActorEnumNames{{0x100b97ccu, 0x100b97f8u, 0x100b98a8u, 0x100b9804u,
                                           0x100b9810u, 0x100b9838u, 0x100b993cu, 0x100b97b4u,
                                           0x100b9848u, 0x100b9870u, 0x100b987cu, 0x100b97c0u}}>));
BOTW_EXPORT(0x024bf570, (&initializeActorEnums<Defaults::TaggedColors, 0x104cb3acu, 0x024bff98u,
                                               enumNames(0x100c6eacu)>));
BOTW_EXPORT(0x024e3ee4, (&initializeActorEnums<Defaults::TaggedColors, 0x104cc5a0u, 0x024e4d44u,
                                               enumNames(0x100cc30cu)>));
BOTW_EXPORT(
    0x024f8208,
    (&initializeActorEnums<Defaults::Bounds, 0x104cd280u, 0x024f8ab0u,
                           ActorEnumNames{{0x100cf578u, 0x100cf5a4u, 0x100cf654u, 0x100cf5b0u,
                                           0x100cf5bcu, 0x100cf5e4u, 0x100cf6e8u, 0x100cf560u,
                                           0x100cf5f4u, 0x100cf61cu, 0x100cf628u, 0x100cf56cu}}>));
BOTW_EXPORT(
    0x024fce00,
    (&initializeActorEnums<Defaults::TaggedColors, 0x104cd5d0u, 0x024fdf48u,
                           ActorEnumNames{{0x100d02ecu, 0x100d0318u, 0x100d0394u, 0x100d0324u,
                                           0x100d0254u, 0x100d027cu, 0x100d0330u, 0x100d0228u,
                                           0x100d028cu, 0x100d02b4u, 0x100d02c0u, 0x100d0234u}}>));
BOTW_EXPORT(
    0x024fe4c8,
    (&initializeActorEnums<Defaults::TaggedColors, 0x104cd720u, 0x024fef00u,
                           ActorEnumNames{{0x100d09d4u, 0x100d0a00u, 0x100d0a7cu, 0x100d0a0cu,
                                           0x100d0928u, 0x100d0950u, 0x100d0a18u, 0x100d0910u,
                                           0x100d0960u, 0x100d0988u, 0x100d0994u, 0x100d091cu}}>));
BOTW_EXPORT(
    0x0253876c,
    (&initializeActorEnums<Defaults::Bounds, 0x104cfb70u, 0x02539134u, enumNames(0x100d8888u)>));
BOTW_EXPORT(0x025a2e64, (&initializeActorEnums<Defaults::TaggedColors, 0x104d377cu, 0x025a389cu,
                                               enumNames(0x100e9c8cu)>));
BOTW_EXPORT(0x0266e4a8, (&initializeActorEnums<Defaults::TaggedColors, 0x104da8a0u, 0x0266f6fcu,
                                               enumNames(0x10104b78u)>));
BOTW_EXPORT(0x026e8088, (&initializeActorEnums<Defaults::TaggedColors, 0x104df144u, 0x026e8f20u,
                                               enumNames(0x101176b8u)>));
BOTW_EXPORT(
    0x0272c9b0,
    (&initializeActorEnums<Defaults::Bounds, 0x104e1940u, 0x0272d144u,
                           ActorEnumNames{{0x1011eef8u, 0x1011ef24u, 0x1011efd4u, 0x1011ef30u,
                                           0x1011ef3cu, 0x1011ef64u, 0x1011f068u, 0x1011eee0u,
                                           0x1011ef74u, 0x1011ef9cu, 0x1011efa8u, 0x1011eeecu}}>));
BOTW_EXPORT(
    0x0275efdc,
    (&initializeActorEnums<Defaults::Bounds, 0x104e2f00u, 0x0275f780u, enumNames(0x101265c8u)>));
BOTW_EXPORT(
    0x02796380,
    (&initializeActorEnums<Defaults::TaggedColors, 0x104e4940u, 0x02796ed4u,
                           ActorEnumNames{{0x1012de5cu, 0x1012de88u, 0x1012e0b4u, 0x1012de94u,
                                           0x1012ddc4u, 0x1012ddecu, 0x1012e050u, 0x1012ddacu,
                                           0x1012ddfcu, 0x1012de24u, 0x1012de30u, 0x1012ddb8u}}>));
BOTW_EXPORT(0x027be1f4, (&initializeActorEnums<Defaults::TaggedColors, 0x104e4f78u, 0x027c0220u,
                                               enumNames(0x10130da4u)>));
BOTW_EXPORT(0x02835688, (&initializeActorEnums<Defaults::TaggedColors, 0x104e8b38u, 0x02836530u,
                                               enumNames(0x101416c4u)>));
BOTW_EXPORT(
    0x02836a88,
    (&initializeActorEnums<Defaults::TaggedColors, 0x104e8c88u, 0x02837620u,
                           ActorEnumNames{{0x10141b38u, 0x10141b64u, 0x10141c14u, 0x10141b70u,
                                           0x10141b7cu, 0x10141ba4u, 0x10141ca8u, 0x10141b20u,
                                           0x10141bb4u, 0x10141bdcu, 0x10141be8u, 0x10141b2cu}}>));
BOTW_EXPORT(
    0x028e7610,
    (&initializeActorEnums<Defaults::Bounds, 0x104ef14cu, 0x028e7db4u, enumNames(0x1015b9f4u)>));
BOTW_EXPORT(
    0x02933cd8,
    (&initializeActorEnums<Defaults::Bounds, 0x104f22f8u, 0x0293447cu, enumNames(0x10169d34u)>));
BOTW_EXPORT(0x0293d2e0, (&initializeActorEnums<Defaults::TaggedColors, 0x104f2a38u, 0x0293dd18u,
                                               enumNames(0x1016b5d4u)>));
BOTW_EXPORT(
    0x029b7b58,
    (&initializeActorEnums<Defaults::Bounds, 0x104f6eb8u, 0x029b8290u, enumNames(0x1017b2c4u)>));
BOTW_EXPORT(0x02a2ea18, (&initializeActorEnums<Defaults::TaggedColors, 0x10502b30u, 0x02a2f63cu,
                                               enumNames(0x10188148u)>));
BOTW_EXPORT(
    0x02a3d2e4,
    (&initializeActorEnums<Defaults::TaggedColors, 0x10503268u, 0x02a3dd34u,
                           ActorEnumNames{{0x10188f50u, 0x10188f7cu, 0x10188ff8u, 0x10188f88u,
                                           0x10188eb8u, 0x10188ee0u, 0x10188f94u, 0x10188e88u,
                                           0x10188ef0u, 0x10188f18u, 0x10188f24u, 0x10188eacu}}>));
BOTW_EXPORT(
    0x02a416c4,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a41dccu, enumNames(0x10189654u)>));
BOTW_EXPORT(
    0x02a41f10,
    (&initializeActorEnums<Defaults::Colors, 0x105039b0u, 0x02a428c8u, enumNames(0x101898b8u)>));
BOTW_EXPORT(
    0x02a42b8c,
    (&initializeActorEnums<Defaults::Bounds, 0x10503afcu, 0x02a432c8u,
                           ActorEnumNames{{0x10189c0cu, 0x10189c38u, 0x10189cb4u, 0x10189c44u,
                                           0x10189b74u, 0x10189b9cu, 0x10189c50u, 0x10189b50u,
                                           0x10189bacu, 0x10189bd4u, 0x10189be0u, 0x10189b5cu}}>));
BOTW_EXPORT(
    0x02a433ec,
    (&initializeActorEnums<Defaults::Colors, 0x10503b0cu, 0x02a43da4u, enumNames(0x10189e30u)>));
BOTW_EXPORT(
    0x02a44064,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a4476cu, enumNames(0x1018a0a8u)>));
BOTW_EXPORT(
    0x02a45fe8,
    (&initializeActorEnums<Defaults::Bounds, 0x10503c58u, 0x02a46bfcu,
                           ActorEnumNames{{0x1018a514u, 0x1018a540u, 0x1018a5bcu, 0x1018a54cu,
                                           0x1018a47cu, 0x1018a4a4u, 0x1018a558u, 0x1018a3d8u,
                                           0x1018a4b4u, 0x1018a4dcu, 0x1018a4e8u, 0x1018a3e4u}}>));
BOTW_EXPORT(
    0x02a48084,
    (&initializeActorEnums<Defaults::Bounds, 0x10503c68u, 0x02a48998u, enumNames(0x1018a818u)>));
BOTW_EXPORT(
    0x02a49e18,
    (&initializeActorEnums<Defaults::Bounds, 0x10503c78u, 0x02a4a724u, enumNames(0x1018abecu)>));
BOTW_EXPORT(
    0x02a4a964,
    (&initializeActorEnums<Defaults::Colors, 0x10503c88u, 0x02a4b31cu, enumNames(0x1018af14u)>));
BOTW_EXPORT(
    0x02a4bf00,
    (&initializeActorEnums<Defaults::Bounds, 0x10503f20u, 0x02a4c63cu, enumNames(0x1018b310u)>));
BOTW_EXPORT(
    0x02a4c8e4,
    (&initializeActorEnums<Defaults::Bounds, 0x10503f30u, 0x02a4d020u, enumNames(0x1018b5e0u)>));
BOTW_EXPORT(
    0x02a4d240,
    (&initializeActorEnums<Defaults::Bounds, 0x10503f40u, 0x02a4d97cu, enumNames(0x1018b858u)>));
BOTW_EXPORT(
    0x02a4ea44,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a4f14cu, enumNames(0x1018bdf0u)>));
BOTW_EXPORT(
    0x02a4f340,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a4fa48u, enumNames(0x1018c064u)>));
BOTW_EXPORT(0x02a500a0, (&initializeActorEnums<Defaults::TaggedColors, 0x10503f64u, 0x02a50a70u,
                                               enumNames(0x1018c36cu)>));
BOTW_EXPORT(
    0x02a50dac,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a51684u, enumNames(0x1018c658u)>));
BOTW_EXPORT(0x02a51a74, (&initializeActorEnums<Defaults::TaggedColors, 0x105040b4u, 0x02a52444u,
                                               enumNames(0x1018c8f4u)>));
BOTW_EXPORT(0x02a52770, (&initializeActorEnums<Defaults::TaggedColors, 0x10504204u, 0x02a53140u,
                                               enumNames(0x1018cbbcu)>));
BOTW_EXPORT(
    0x02a533c0,
    (&initializeActorEnums<Defaults::Colors, 0x10504354u, 0x02a53d78u, enumNames(0x1018ce44u)>));
BOTW_EXPORT(
    0x02a53f5c,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a54664u, enumNames(0x1018d0fcu)>));
BOTW_EXPORT(
    0x02a54814,
    (&initializeActorEnums<Defaults::Colors, 0x105044a0u, 0x02a551d4u, enumNames(0x1018d368u)>));
BOTW_EXPORT(
    0x02a55384,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a55a8cu, enumNames(0x1018d5f0u)>));
BOTW_EXPORT(
    0x02a55d88,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a56490u, enumNames(0x1018d854u)>));
BOTW_EXPORT(
    0x02a566f0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a56df8u, enumNames(0x1018dae4u)>));
BOTW_EXPORT(0x02a5746c, (&initializeActorEnums<Defaults::TaggedColors, 0x105045ecu, 0x02a5800cu,
                                               enumNames(0x1018ddd8u)>));
BOTW_EXPORT(
    0x02a589bc,
    (&initializeActorEnums<Defaults::Bounds, 0x1050473cu, 0x02a592c8u, enumNames(0x1018e118u)>));
BOTW_EXPORT(
    0x02a596f4,
    (&initializeActorEnums<Defaults::Bounds, 0x1050474cu, 0x02a5a000u, enumNames(0x1018e47cu)>));
BOTW_EXPORT(
    0x02a5a438,
    (&initializeActorEnums<Defaults::Bounds, 0x1050475cu, 0x02a5abc8u, enumNames(0x1018e720u)>));
BOTW_EXPORT(
    0x02a5b00c,
    (&initializeActorEnums<Defaults::Bounds, 0x1050476cu, 0x02a5b79cu, enumNames(0x1018ea00u)>));
BOTW_EXPORT(0x02a5ba10, (&initializeActorEnums<Defaults::TaggedColors, 0x1050477cu, 0x02a5c3e0u,
                                               enumNames(0x1018ecc0u)>));
BOTW_EXPORT(0x02a5c638, (&initializeActorEnums<Defaults::TaggedColors, 0x105048ccu, 0x02a5d008u,
                                               enumNames(0x1018ef50u)>));
BOTW_EXPORT(
    0x02a5d488,
    (&initializeActorEnums<Defaults::Bounds, 0x10504a18u, 0x02a5dbbcu, enumNames(0x1018f210u)>));
BOTW_EXPORT(
    0x02a5ddec,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a5e4f4u, enumNames(0x1018f4a4u)>));
BOTW_EXPORT(
    0x02a5e6ec,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a5edf4u, enumNames(0x1018f728u)>));
BOTW_EXPORT(
    0x02a5f600,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a5fed8u, enumNames(0x1018fa0cu)>));
BOTW_EXPORT(
    0x02a606c0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a60f98u, enumNames(0x1018fd84u)>));
BOTW_EXPORT(
    0x02a60fd8,
    (&initializeActorEnums<Defaults::Colors, 0x10504a28u, 0x02a6196cu, enumNames(0x10190088u)>));
BOTW_EXPORT(
    0x02a61d0c,
    (&initializeActorEnums<Defaults::Colors, 0x10504b74u, 0x02a626c4u, enumNames(0x10190298u)>));
BOTW_EXPORT(
    0x02a627bc,
    (&initializeActorEnums<Defaults::Bounds, 0x10504cc0u, 0x02a62f00u, enumNames(0x10190570u)>));
BOTW_EXPORT(
    0x02a63068,
    (&initializeActorEnums<Defaults::Colors, 0x10504cd0u, 0x02a63a20u, enumNames(0x101907dcu)>));
BOTW_EXPORT(
    0x02a64430,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a64b38u, enumNames(0x10190ca4u)>));
BOTW_EXPORT(0x02a65a5c, (&initializeActorEnums<Defaults::TaggedColors, 0x1050535cu, 0x02a6642cu,
                                               enumNames(0x10191184u)>));
BOTW_EXPORT(
    0x02a665c0,
    (&initializeActorEnums<Defaults::Colors, 0x105054acu, 0x02a66f80u, enumNames(0x1019140cu)>));
BOTW_EXPORT(
    0x02a672a0,
    (&initializeActorEnums<Defaults::Bounds, 0x105055f8u, 0x02a679dcu, enumNames(0x10191688u)>));
BOTW_EXPORT(0x02a67b24, (&initializeActorEnums<Defaults::TaggedColors, 0x10505608u, 0x02a684ecu,
                                               enumNames(0x1019190cu)>));
BOTW_EXPORT(
    0x02a68ab8,
    (&initializeActorEnums<Defaults::Bounds, 0x10505758u, 0x02a693c4u, enumNames(0x10191c78u)>));
BOTW_EXPORT(
    0x02a696a4,
    (&initializeActorEnums<Defaults::Colors, 0x10505768u, 0x02a6a05cu, enumNames(0x10191f9cu)>));
BOTW_EXPORT(
    0x02a6a290,
    (&initializeActorEnums<Defaults::Bounds, 0x105058b4u, 0x02a6a9ccu, enumNames(0x10192234u)>));
BOTW_EXPORT(
    0x02a6afc4,
    (&initializeActorEnums<Defaults::Colors, 0x105058c4u, 0x02a6b97cu, enumNames(0x101924b0u)>));
BOTW_EXPORT(0x02a6bd18, (&initializeActorEnums<Defaults::TaggedColors, 0x10505a20u, 0x02a6c6e8u,
                                               enumNames(0x10192890u)>));
BOTW_EXPORT(0x02a6c93c, (&initializeActorEnums<Defaults::TaggedColors, 0x10505b70u, 0x02a6d30cu,
                                               enumNames(0x10192b14u)>));
BOTW_EXPORT(0x02a6d468, (&initializeActorEnums<Defaults::TaggedColors, 0x10505cc0u, 0x02a6de38u,
                                               enumNames(0x10192dacu)>));
BOTW_EXPORT(0x02a6e028, (&initializeActorEnums<Defaults::TaggedColors, 0x10505e10u, 0x02a6e9f8u,
                                               enumNames(0x10193024u)>));
BOTW_EXPORT(0x02a6eb78, (&initializeActorEnums<Defaults::TaggedColors, 0x10505f60u, 0x02a6f548u,
                                               enumNames(0x101932bcu)>));
BOTW_EXPORT(0x02a71718, (&initializeActorEnums<Defaults::TaggedColors, 0x10506368u, 0x02a720e8u,
                                               enumNames(0x101938d0u)>));
BOTW_EXPORT(0x02a722a0, (&initializeActorEnums<Defaults::TaggedColors, 0x105064b8u, 0x02a72c70u,
                                               enumNames(0x10193bb4u)>));
BOTW_EXPORT(0x02a72eac, (&initializeActorEnums<Defaults::TaggedColors, 0x10506608u, 0x02a7387cu,
                                               enumNames(0x10193e2cu)>));
BOTW_EXPORT(
    0x02a73a38,
    (&initializeActorEnums<Defaults::Bounds, 0x10506758u, 0x02a74174u, enumNames(0x101940c4u)>));
BOTW_EXPORT(
    0x02a742a8,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a749b0u, enumNames(0x10194350u)>));
BOTW_EXPORT(
    0x02a74b88,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a75290u, enumNames(0x101945b4u)>));
BOTW_EXPORT(
    0x02a755f8,
    (&initializeActorEnums<Defaults::Bounds, 0x10506778u, 0x02a75d34u, enumNames(0x101948e0u)>));
BOTW_EXPORT(
    0x02a75ee0,
    (&initializeActorEnums<Defaults::Bounds, 0x10506788u, 0x02a7661cu, enumNames(0x10194b7cu)>));
BOTW_EXPORT(
    0x02a76980,
    (&initializeActorEnums<Defaults::Bounds, 0x10506798u, 0x02a770bcu, enumNames(0x10194e1cu)>));
BOTW_EXPORT(
    0x02a772dc,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a779e4u, enumNames(0x10195098u)>));
BOTW_EXPORT(
    0x02a77bac,
    (&initializeActorEnums<Defaults::Colors, 0x105067a8u, 0x02a78564u, enumNames(0x1019531cu)>));
BOTW_EXPORT(
    0x02a786ec,
    (&initializeActorEnums<Defaults::Colors, 0x105068f4u, 0x02a790acu, enumNames(0x101955acu)>));
BOTW_EXPORT(
    0x02a79364,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a79a6cu, enumNames(0x10195824u)>));
BOTW_EXPORT(0x02a79eb4, (&initializeActorEnums<Defaults::TaggedColors, 0x10506a40u, 0x02a7a884u,
                                               enumNames(0x10195b14u)>));
BOTW_EXPORT(
    0x02a7add4,
    (&initializeActorEnums<Defaults::Bounds, 0x10506b90u, 0x02a7b510u, enumNames(0x10195e20u)>));
BOTW_EXPORT(
    0x02a7b6ac,
    (&initializeActorEnums<Defaults::Bounds, 0x10506ba0u, 0x02a7bde8u, enumNames(0x101960ecu)>));
BOTW_EXPORT(
    0x02a7c428,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a7cb30u, enumNames(0x10196358u)>));
BOTW_EXPORT(
    0x02a7ccb0,
    (&initializeActorEnums<Defaults::Bounds, 0x10506bb0u, 0x02a7d3c8u, enumNames(0x10196690u)>));
BOTW_EXPORT(
    0x02a7d528,
    (&initializeActorEnums<Defaults::Bounds, 0x10506bc0u, 0x02a7dc64u, enumNames(0x10196894u)>));
BOTW_EXPORT(
    0x02a7e09c,
    (&initializeActorEnums<Defaults::Bounds, 0x10506bd0u, 0x02a7e7d8u, enumNames(0x10196b10u)>));
BOTW_EXPORT(
    0x02a7e9a0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a7f0a8u, enumNames(0x10196d90u)>));
BOTW_EXPORT(
    0x02a7f1ec,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a7f8f4u, enumNames(0x10197004u)>));
BOTW_EXPORT(
    0x02a7fabc,
    (&initializeActorEnums<Defaults::Bounds, 0x10506be0u, 0x02a801f8u, enumNames(0x1019726cu)>));
BOTW_EXPORT(
    0x02a803a4,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a80aacu, enumNames(0x101974fcu)>));
BOTW_EXPORT(
    0x02a812f0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a81bc8u, enumNames(0x101977ccu)>));
BOTW_EXPORT(
    0x02a82400,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a82cd8u, enumNames(0x10197b5cu)>));
BOTW_EXPORT(
    0x02a83264,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a8396cu, enumNames(0x10197e80u)>));
BOTW_EXPORT(0x02a83adc, (&initializeActorEnums<Defaults::TaggedColors, 0x10506bf0u, 0x02a844acu,
                                               enumNames(0x101981b4u)>));
BOTW_EXPORT(
    0x02a84698,
    (&initializeActorEnums<Defaults::Bounds, 0x10506d40u, 0x02a84dd4u, enumNames(0x1019842cu)>));
BOTW_EXPORT(
    0x02a84fc4,
    (&initializeActorEnums<Defaults::Bounds, 0x10506d50u, 0x02a85700u, enumNames(0x101986b0u)>));
BOTW_EXPORT(
    0x02a8592c,
    (&initializeActorEnums<Defaults::Bounds, 0x10506d60u, 0x02a86068u, enumNames(0x10198934u)>));
BOTW_EXPORT(
    0x02a86284,
    (&initializeActorEnums<Defaults::Bounds, 0x10506d70u, 0x02a869c0u, enumNames(0x10198bb8u)>));
BOTW_EXPORT(
    0x02a86a00,
    (&initializeActorEnums<Defaults::Bounds, 0x10506d80u, 0x02a87118u, enumNames(0x10198e3cu)>));
BOTW_EXPORT(
    0x02a87680,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a87d88u, enumNames(0x10199040u)>));
BOTW_EXPORT(
    0x02a87e9c,
    (&initializeActorEnums<Defaults::Bounds, 0x10506d90u, 0x02a885d8u, enumNames(0x10199344u)>));
BOTW_EXPORT(
    0x02a88818,
    (&initializeActorEnums<Defaults::Bounds, 0x10506da0u, 0x02a88f54u, enumNames(0x101995b0u)>));
BOTW_EXPORT(
    0x02a89498,
    (&initializeActorEnums<Defaults::Bounds, 0x10506de0u, 0x02a89bdcu, enumNames(0x101999c0u)>));
BOTW_EXPORT(
    0x02a89d20,
    (&initializeActorEnums<Defaults::Colors, 0x10506df0u, 0x02a8a6d8u, enumNames(0x10199c2cu)>));
BOTW_EXPORT(
    0x02a8b598,
    (&initializeActorEnums<Defaults::Colors, 0x10507088u, 0x02a8bf50u, enumNames(0x10199f30u)>));
BOTW_EXPORT(
    0x02a8c78c,
    (&initializeActorEnums<Defaults::Colors, 0x1050746cu, 0x02a8d14cu, enumNames(0x1019a3c0u)>));
BOTW_EXPORT(
    0x02a8d3d0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a8dad8u, enumNames(0x1019a638u)>));
BOTW_EXPORT(
    0x02a8dd50,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a8e458u, enumNames(0x1019a904u)>));
BOTW_EXPORT(
    0x02a8ea14,
    (&initializeActorEnums<Defaults::Colors, 0x105075b8u, 0x02a8f3ccu, enumNames(0x1019ab98u)>));
BOTW_EXPORT(
    0x02a8f76c,
    (&initializeActorEnums<Defaults::Colors, 0x10507704u, 0x02a90124u, enumNames(0x1019aea0u)>));
BOTW_EXPORT(
    0x02a90444,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a90b4cu, enumNames(0x1019b14cu)>));
BOTW_EXPORT(
    0x02a9117c,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a91884u, enumNames(0x1019b3d8u)>));
BOTW_EXPORT(
    0x02a9224c,
    (&initializeActorEnums<Defaults::Bounds, 0x10507a90u, 0x02a92964u, enumNames(0x1019b808u)>));
BOTW_EXPORT(
    0x02a92b0c,
    (&initializeActorEnums<Defaults::Bounds, 0x10507aa0u, 0x02a93248u, enumNames(0x1019ba3cu)>));
BOTW_EXPORT(
    0x02a93370,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a93a78u, enumNames(0x1019bca8u)>));
BOTW_EXPORT(
    0x02a93ab8,
    (&initializeActorEnums<Defaults::Bounds, 0x10507ab0u, 0x02a941d0u, enumNames(0x1019bf0cu)>));
BOTW_EXPORT(
    0x02a942dc,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a949e4u, enumNames(0x1019c110u)>));
BOTW_EXPORT(
    0x02a94af0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a951f8u, enumNames(0x1019c374u)>));
BOTW_EXPORT(
    0x02a95304,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a95a0cu, enumNames(0x1019c5d8u)>));
BOTW_EXPORT(
    0x02a95bec,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a962f4u, enumNames(0x1019c83cu)>));
BOTW_EXPORT(0x02a9644c, (&initializeActorEnums<Defaults::TaggedColors, 0x10507ac0u, 0x02a96e1cu,
                                               enumNames(0x1019caacu)>));
BOTW_EXPORT(0x02a96fa4, (&initializeActorEnums<Defaults::TaggedColors, 0x10507c10u, 0x02a97974u,
                                               enumNames(0x1019cd24u)>));
BOTW_EXPORT(0x02a97ad0, (&initializeActorEnums<Defaults::TaggedColors, 0x10507d60u, 0x02a984a0u,
                                               enumNames(0x1019cf9cu)>));
BOTW_EXPORT(
    0x02a984e0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a98bc4u, enumNames(0x1019d214u)>));
BOTW_EXPORT(
    0x02a98ce0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a993e8u, enumNames(0x1019d410u)>));
BOTW_EXPORT(
    0x02a99660,
    (&initializeActorEnums<Defaults::Bounds, 0x10507eb0u, 0x02a99d9cu, enumNames(0x1019d6ecu)>));
BOTW_EXPORT(
    0x02a9a79c,
    (&initializeActorEnums<Defaults::Bounds, 0x1050800cu, 0x02a9b0a8u, enumNames(0x1019da9cu)>));
BOTW_EXPORT(0x02a9b200, (&initializeActorEnums<Defaults::TaggedColors, 0x1050801cu, 0x02a9bbd0u,
                                               enumNames(0x1019dd34u)>));
BOTW_EXPORT(
    0x02a9bd7c,
    (&initializeActorEnums<Defaults::Bounds, 0x1050816cu, 0x02a9c4b8u, enumNames(0x1019dfacu)>));
BOTW_EXPORT(
    0x02a9c5e0,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02a9cce8u, enumNames(0x1019e230u)>));
BOTW_EXPORT(
    0x02a9cdf8,
    (&initializeActorEnums<Defaults::Bounds, 0x1050817cu, 0x02a9d534u, enumNames(0x1019e494u)>));
BOTW_EXPORT(
    0x02a9d574,
    (&initializeActorEnums<Defaults::Bounds, 0x1050818cu, 0x02a9dc8cu, enumNames(0x1019e700u)>));
BOTW_EXPORT(
    0x02a9e110,
    (&initializeActorEnums<Defaults::Bounds, 0x1050819cu, 0x02a9e84cu, enumNames(0x1019e914u)>));
BOTW_EXPORT(0x02a9ea38, (&initializeActorEnums<Defaults::TaggedColors, 0x105081acu, 0x02a9f408u,
                                               enumNames(0x1019eba8u)>));
BOTW_EXPORT(
    0x02a9f448,
    (&initializeActorEnums<Defaults::Bounds, 0x105082fcu, 0x02a9fb60u, enumNames(0x1019ee20u)>));
BOTW_EXPORT(
    0x02a9fba0,
    (&initializeActorEnums<Defaults::Bounds, 0x1050830cu, 0x02aa02b8u, enumNames(0x1019f024u)>));
BOTW_EXPORT(
    0x02aa0bf0,
    (&initializeActorEnums<Defaults::Bounds, 0x1050832cu, 0x02aa1334u, enumNames(0x1019f368u)>));
BOTW_EXPORT(
    0x02aa1374,
    (&initializeActorEnums<Defaults::Bounds, 0x1050833cu, 0x02aa1a8cu, enumNames(0x1019f5e4u)>));
BOTW_EXPORT(
    0x02aa1dfc,
    (&initializeActorEnums<Defaults::Colors, 0x1050834cu, 0x02aa27b4u, enumNames(0x1019f818u)>));
BOTW_EXPORT(
    0x02aa2924,
    (&initializeActorEnums<Defaults::Bounds, 0x10508498u, 0x02aa3060u, enumNames(0x1019fab0u)>));
BOTW_EXPORT(
    0x02aa3158,
    (&initializeActorEnums<Defaults::Bounds, 0x105084a8u, 0x02aa389cu, enumNames(0x1019fd1cu)>));
BOTW_EXPORT(
    0x02aa38e4,
    (&initializeActorEnums<Defaults::Bounds, 0x105084b8u, 0x02aa3ffcu, enumNames(0x1019ff88u)>));
BOTW_EXPORT(
    0x02aa41bc,
    (&initializeActorEnums<Defaults::Bounds, 0x105084c8u, 0x02aa48f8u, enumNames(0x101a01bcu)>));
BOTW_EXPORT(
    0x02aa4c54,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02aa535cu, enumNames(0x101a0428u)>));
BOTW_EXPORT(
    0x02aa559c,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02aa5ca4u, enumNames(0x101a071cu)>));
BOTW_EXPORT(
    0x02aa66a8,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x02aa6db0u, enumNames(0x101a0a70u)>));
BOTW_EXPORT(
    0x02aa708c,
    (&initializeActorEnums<Defaults::Bounds, 0x105084d8u, 0x02aa7974u,
                           ActorEnumNames{{0x101a0e34u, 0x101a0e60u, 0x101a0f10u, 0x101a0e6cu,
                                           0x101a0e78u, 0x101a0ea0u, 0x101a0fa4u, 0x101a0e1cu,
                                           0x101a0eb0u, 0x101a0ed8u, 0x101a0ee4u, 0x101a0e28u}}>));
BOTW_EXPORT(
    0x02aa7b28,
    (&initializeActorEnums<Defaults::Bounds, 0x105084e8u, 0x02aa8264u, enumNames(0x101a1020u)>));
BOTW_EXPORT(
    0x02ba5100,
    (&initializeActorEnums<Defaults::Bounds, 0x1050e230u, 0x02ba611cu, enumNames(0x101b40e0u)>));
BOTW_EXPORT(0x02bc8f0c, (&initializeActorEnums<Defaults::TaggedColors, 0x1050e7d0u, 0x02bc9ee4u,
                                               enumNames(0x101b8ab4u)>));
BOTW_EXPORT(
    0x02bea344,
    (&initializeActorEnums<Defaults::TaggedColors, 0x1050f1a4u, 0x02beaf20u,
                           ActorEnumNames{{0x101bbc28u, 0x101bbc54u, 0x101bbcd0u, 0x101bbc60u,
                                           0x101bbb90u, 0x101bbbb8u, 0x101bbc6cu, 0x101bbb00u,
                                           0x101bbbc8u, 0x101bbbf0u, 0x101bbbfcu, 0x101bbb30u}}>));
BOTW_EXPORT(
    0x02bf73ac,
    (&initializeActorEnums<Defaults::TaggedColors, 0x1050f5a4u, 0x02bf7f88u,
                           ActorEnumNames{{0x101bc960u, 0x101bc98cu, 0x101bca08u, 0x101bc998u,
                                           0x101bc8c8u, 0x101bc8f0u, 0x101bc9a4u, 0x101bc838u,
                                           0x101bc900u, 0x101bc928u, 0x101bc934u, 0x101bc868u}}>));
BOTW_EXPORT(0x02c1f168, (&initializeActorEnums<Defaults::TaggedColors, 0x10510c6cu, 0x02c1fb14u,
                                               enumNames(0x101c0c6cu)>));
BOTW_EXPORT(
    0x02c21230,
    (&initializeActorEnums<Defaults::Colors, 0x10510dbcu, 0x02c21e8cu,
                           ActorEnumNames{{0x101c102cu, 0x101c1058u, 0x101c1108u, 0x101c1064u,
                                           0x101c1070u, 0x101c1098u, 0x101c119cu, 0x101c1014u,
                                           0x101c10a8u, 0x101c10d0u, 0x101c10dcu, 0x101c1020u}}>));
BOTW_EXPORT(
    0x02c34618,
    (&initializeActorEnums<Defaults::Bounds, 0x10512cd8u, 0x02c34d54u,
                           ActorEnumNames{{0x101c31c4u, 0x101c31f0u, 0x101c32a0u, 0x101c31fcu,
                                           0x101c3208u, 0x101c3230u, 0x101c3334u, 0x101c31acu,
                                           0x101c3240u, 0x101c3268u, 0x101c3274u, 0x101c31b8u}}>));
BOTW_EXPORT(0x02c7766c, (&initializeActorEnums<Defaults::TaggedColors, 0x10515f54u, 0x02c78250u,
                                               enumNames(0x101cb7c8u)>));
BOTW_EXPORT(
    0x02c79f4c,
    (&initializeActorEnums<Defaults::TaggedColors, 0x105160a4u, 0x02c7ab30u,
                           ActorEnumNames{{0x101cbd54u, 0x101cbd80u, 0x101cbdfcu, 0x101cbd8cu,
                                           0x101cbcbcu, 0x101cbce4u, 0x101cbd98u, 0x101cbc8cu,
                                           0x101cbcf4u, 0x101cbd1cu, 0x101cbd28u, 0x101cbcb0u}}>));
BOTW_EXPORT(0x02c7b554, (&initializeActorEnums<Defaults::TaggedColors, 0x10516734u, 0x02c7c140u,
                                               enumNames(0x101cc2ccu)>));
BOTW_EXPORT(
    0x02c89ebc,
    (&initializeActorEnums<Defaults::TaggedColors, 0x10517b04u, 0x02c8aab0u,
                           ActorEnumNames{{0x101ce07cu, 0x101ce0a8u, 0x101ce124u, 0x101ce0b4u,
                                           0x101cdfe4u, 0x101ce00cu, 0x101ce0c0u, 0x101cdfb4u,
                                           0x101ce01cu, 0x101ce044u, 0x101ce050u, 0x101cdfd8u}}>));
BOTW_EXPORT(0x02c8c040, (&initializeActorEnums<Defaults::TaggedColors, 0x10517ef4u, 0x02c8cc28u,
                                               enumNames(0x101ce6dcu)>));
BOTW_EXPORT(0x02c9876c, (&initializeActorEnums<Defaults::TaggedColors, 0x10519694u, 0x02c99354u,
                                               enumNames(0x101d0914u)>));
BOTW_EXPORT(0x02c9f3b4, (&initializeActorEnums<Defaults::TaggedColors, 0x10519e74u, 0x02c9ffa8u,
                                               enumNames(0x101d1524u)>));
BOTW_EXPORT(0x02cabba0, (&initializeActorEnums<Defaults::TaggedColors, 0x1051b374u, 0x02cac784u,
                                               enumNames(0x101d32acu)>));
BOTW_EXPORT(0x02cae1fc, (&initializeActorEnums<Defaults::TaggedColors, 0x1051b614u, 0x02caefb8u,
                                               enumNames(0x101d3ad8u)>));
BOTW_EXPORT(0x02cb24b4, (&initializeActorEnums<Defaults::TaggedColors, 0x1051bca4u, 0x02cb309cu,
                                               enumNames(0x101d4558u)>));
BOTW_EXPORT(0x02cbf214, (&initializeActorEnums<Defaults::TaggedColors, 0x1051c5ecu, 0x02cbfe4cu,
                                               enumNames(0x101d59fcu)>));
BOTW_EXPORT(0x02ceea0c, (&initializeActorEnums<Defaults::TaggedColors, 0x105208b8u, 0x02cef5a0u,
                                               enumNames(0x101dbe54u)>));
BOTW_EXPORT(0x02d04960, (&initializeActorEnums<Defaults::TaggedColors, 0x105229b8u, 0x02d054a0u,
                                               enumNames(0x101deeb8u)>));
BOTW_EXPORT(
    0x02d2a9b4,
    (&initializeActorEnums<Defaults::TaggedColors, 0x105230bcu, 0x02d2b89cu,
                           ActorEnumNames{{0x101e1460u, 0x101e148cu, 0x101e1574u, 0x101e1498u,
                                           0x101e13c8u, 0x101e13f0u, 0x101e1510u, 0x101e13b0u,
                                           0x101e1400u, 0x101e1428u, 0x101e1434u, 0x101e13bcu}}>));
BOTW_EXPORT(0x02d48528, (&initializeActorEnums<Defaults::TaggedColors, 0x10523fb8u, 0x02d49228u,
                                               enumNames(0x101e44e8u)>));
BOTW_EXPORT(0x02d922f4, (&initializeActorEnums<Defaults::TaggedColors, 0x10524e88u, 0x02d92e70u,
                                               enumNames(0x101e7740u)>));
BOTW_EXPORT(
    0x02d94be0,
    (&initializeActorEnums<Defaults::TaggedColors, 0x10525138u, 0x02d9558cu,
                           ActorEnumNames{{0x101e7b94u, 0x101e7bc0u, 0x101e7c3cu, 0x101e7bccu,
                                           0x101e7ae4u, 0x101e7b0cu, 0x101e7bd8u, 0x101e7ac0u,
                                           0x101e7b1cu, 0x101e7b44u, 0x101e7b50u, 0x101e7accu}}>));
BOTW_EXPORT(
    0x03108c54,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b054u, 0x0310b04cu, enumNames(0x1027eeecu)>));
BOTW_EXPORT(
    0x031115f8,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b0a8u, 0x03112390u,
                           ActorEnumNames{{0x10280b00u, 0x10280b2cu, 0x10280c30u, 0x10280b38u,
                                           0x10280b44u, 0x10280b6cu, 0x10280cc4u, 0x10280ae8u,
                                           0x10280b7cu, 0x10280ba4u, 0x10280bb0u, 0x10280af4u}}>));
BOTW_EXPORT(
    0x03157cbc,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b4f0u, 0x03158978u,
                           ActorEnumNames{{0x102874b4u, 0x102874e0u, 0x10287590u, 0x102874ecu,
                                           0x102874f8u, 0x10287520u, 0x10287624u, 0x1028749cu,
                                           0x10287530u, 0x10287558u, 0x10287564u, 0x102874a8u}}>));
BOTW_EXPORT(
    0x03158cd4,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b500u, 0x031593ecu,
                           ActorEnumNames{{0x10287890u, 0x102878bcu, 0x10287938u, 0x102878c8u,
                                           0x102877f8u, 0x10287820u, 0x102878d4u, 0x102877e0u,
                                           0x10287830u, 0x102877ecu, 0x1028785cu, 0x10287884u}},
                           0x0420cbd8u, true>));
BOTW_EXPORT(
    0x0315ee1c,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b600u, 0x0315f558u, enumNames(0x10288758u)>));
BOTW_EXPORT(
    0x0315f664,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b610u, 0x0315fda0u, enumNames(0x102889c4u)>));
BOTW_EXPORT(
    0x0315feac,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b620u, 0x031605e8u, enumNames(0x10288c30u)>));
BOTW_EXPORT(
    0x03175664,
    (&initializeActorEnums<Defaults::Bounds, 0x1054b70cu, 0x03176240u, enumNames(0x1028ac30u)>));
BOTW_EXPORT(
    0x03272528,
    (&initializeActorEnums<Defaults::Bounds, 0x1054ca30u, 0x03272d90u, enumNames(0x1029c9bcu)>));
BOTW_EXPORT(
    0x03273624,
    (&initializeActorEnums<Defaults::Bounds, 0x1054ca40u, 0x032741b0u, enumNames(0x1029cd9cu)>));
BOTW_EXPORT(
    0x03279860,
    (&initializeActorEnums<Defaults::Bounds, 0x1054ca80u, 0x0327a5d4u,
                           ActorEnumNames{{0x1029db20u, 0x1029db4cu, 0x1029dbc8u, 0x1029db58u,
                                           0x1029da88u, 0x1029dab0u, 0x1029db64u, 0x1029da40u,
                                           0x1029dac0u, 0x1029dae8u, 0x1029daf4u, 0x1029da7cu}}>));
BOTW_EXPORT(
    0x032bcae8,
    (&initializeActorEnums<Defaults::Bounds, 0x1054d1c0u, 0x032bd214u,
                           ActorEnumNames{{0x102a6af4u, 0x102a6b20u, 0x102a6bd0u, 0x102a6b2cu,
                                           0x102a6b38u, 0x102a6b60u, 0x102a6c64u, 0x102a6adcu,
                                           0x102a6b70u, 0x102a6b98u, 0x102a6ba4u, 0x102a6ae8u}}>));
BOTW_EXPORT(
    0x0332c078,
    (&initializeActorEnums<Defaults::Bounds, 0x1054dfc8u, 0x0332c994u,
                           ActorEnumNames{{0x102b1858u, 0x102b1884u, 0x102b1934u, 0x102b1890u,
                                           0x102b189cu, 0x102b18c4u, 0x102b19c8u, 0x102b1840u,
                                           0x102b18d4u, 0x102b18fcu, 0x102b1908u, 0x102b184cu}}>));
BOTW_EXPORT(
    0x03c5ace4,
    (&initializeActorEnums<Defaults::Enums, 0x00000000u, 0x03c5b3c8u,
                           ActorEnumNames{{0x103dfbb8u, 0x103dfbe4u, 0x103dfc94u, 0x103dfbf0u,
                                           0x103dfbfcu, 0x103dfc24u, 0x103dfd28u, 0x103dfba0u,
                                           0x103dfc34u, 0x103dfc5cu, 0x103dfc68u, 0x103dfbacu}}>));

BOTW_EXPORT(0x02523728, (&initializeActorEnums<Defaults::TaggedBounds, 0x104cf18cu, 0x02523e54u,
                                               enumNames(0x100d63d4u)>));
BOTW_EXPORT(0x0262b5c8, (&initializeActorEnums<Defaults::TaggedBounds, 0x104d78c4u, 0x0262bd80u,
                                               enumNames(0x100faf18u)>));
BOTW_EXPORT(
    0x026aa8ac,
    (&initializeActorEnums<Defaults::TaggedBounds, 0x104ddce8u, 0x026ab604u,
                           ActorEnumNames{{0x1010dfecu, 0x1010e018u, 0x1010e0c8u, 0x1010e024u,
                                           0x1010e030u, 0x1010e058u, 0x1010e15cu, 0x1010dfd4u,
                                           0x1010e068u, 0x1010e090u, 0x1010e09cu, 0x1010dfe0u}}>));
BOTW_EXPORT(0x027c68a0, (&initializeActorEnums<Defaults::TaggedBounds, 0x104e522cu, 0x027c77a4u,
                                               enumNames(0x10131b2cu)>));
BOTW_EXPORT(0x02a4dd70, (&initializeActorEnums<Defaults::TaggedBounds, 0x10503f50u, 0x02a4e780u,
                                               enumNames(0x1018bb50u)>));
BOTW_EXPORT(0x02d2ed44, (&initializeActorEnums<Defaults::ExtendedColors, 0x1052335cu, 0x02d2f798u,
                                               enumNames(0x101e1e48u)>));
BOTW_EXPORT(0x0314cd60, (&initializeActorEnums<Defaults::BoundsWithOffset, 0x1054b3fcu, 0x0314d488u,
                                               enumNames(0x10286728u)>));
BOTW_EXPORT(0x033089fc, (&initializeActorEnums<Defaults::TaggedBounds, 0x1054dde0u, 0x033092e0u,
                                               enumNames(0x102ada00u)>));
} // namespace uking::actor_init
