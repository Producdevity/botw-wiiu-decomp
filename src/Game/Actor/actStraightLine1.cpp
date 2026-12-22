#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"

#include <array>
#include <cstdint>
#include <utility>

namespace {

constexpr u32 kSafeStringVtable = 0x10263910u;

[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}

[[maybe_unused]] inline void writeGuestU32(u32 addr, u32 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u32>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

[[maybe_unused]] inline void writeGuestU8(u32 addr, u8 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<u8>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}

template <typename... Args> [[maybe_unused]] inline u64 callU64(u32 target, Args&&... args) {
#if BOTW_GUEST_LAYOUT
    return botw::abi::call<u64>(target, std::forward<Args>(args)...);
#else
    (void)target;
    ((void)args, ...);
    return 0ull;
#endif
}

template <std::size_t N>
[[maybe_unused]] inline void fillGuestU32(const std::array<u32, N>& addrs, u32 val) {
    for (u32 addr : addrs) {
        writeGuestU32(addr, val);
    }
}

} // namespace

namespace uking {

void initActorStatic_0216df64() {
    const u32 val44e0 = readGuestU32(0x100344e0u);
    const u32 val44e8 = readGuestU32(0x100344e8u);
    const u32 val44ec = readGuestU32(0x100344ecu);
    const u32 val4684 = readGuestU32(0x10034684u);
    const u32 val4688 = readGuestU32(0x10034688u);

    writeGuestU32(0x104a4664u, val4684);
    writeGuestU32(0x104a4660u, 0u);
    writeGuestU32(0x104a466cu, 0x008004efu);
    writeGuestU32(0x104a4668u, val4688);
    writeGuestU8(0x104a4671u, 0xfeu);
    writeGuestU8(0x104a4670u, 0u);

    static constexpr std::array<u32, 15> kAddrs44e0 = {
        0x104a4690u, 0x104a4694u, 0x104a4698u, 0x104a469cu, 0x104a46a4u,
        0x104a46a8u, 0x104a46acu, 0x104a46b0u, 0x104a46d0u, 0x104a46f0u,
        0x104a4710u, 0x104a4730u, 0x104a4750u, 0x104a4770u, 0x104a4790u,
    };
    static constexpr std::array<u32, 33> kAddrs44e8 = {
        0x104a4680u, 0x104a46a0u, 0x104a46b4u, 0x104a46b8u, 0x104a46bcu, 0x104a46c0u, 0x104a46c4u,
        0x104a46c8u, 0x104a46ccu, 0x104a46d4u, 0x104a46e0u, 0x104a46e4u, 0x104a46f8u, 0x104a4700u,
        0x104a4708u, 0x104a471cu, 0x104a4720u, 0x104a472cu, 0x104a4734u, 0x104a4738u, 0x104a4740u,
        0x104a4744u, 0x104a4748u, 0x104a4754u, 0x104a475cu, 0x104a4760u, 0x104a4764u, 0x104a476cu,
        0x104a4778u, 0x104a477cu, 0x104a4780u, 0x104a4788u, 0x104a478cu,
    };
    static constexpr std::array<u32, 28> kAddrs44ec = {
        0x104a4674u, 0x104a4678u, 0x104a467cu, 0x104a4684u, 0x104a4688u, 0x104a468cu, 0x104a46d8u,
        0x104a46dcu, 0x104a46e8u, 0x104a46ecu, 0x104a46f4u, 0x104a46fcu, 0x104a4704u, 0x104a470cu,
        0x104a4714u, 0x104a4718u, 0x104a4724u, 0x104a4728u, 0x104a473cu, 0x104a474cu, 0x104a4758u,
        0x104a4768u, 0x104a4774u, 0x104a4784u, 0x104a4794u, 0x104a4798u, 0x104a479cu, 0x104a47a0u,
    };
    static constexpr std::array<u32, 3> kAddrs4688 = {
        0x104a47a4u,
        0x104a47a8u,
        0x104a47acu,
    };

    fillGuestU32(kAddrs44e0, val44e0);
    fillGuestU32(kAddrs44e8, val44e8);
    fillGuestU32(kAddrs44ec, val44ec);
    fillGuestU32(kAddrs4688, val4688);

    const u64 pairVal = callU64(0x0201762cu);
    writeGuestU32(0x104a4650u, static_cast<u32>(pairVal >> 32));
    writeGuestU32(0x104a4654u, static_cast<u32>(pairVal & 0xffffffffu));
    writeGuestU32(0x104a465cu, 0u);
    writeGuestU32(0x104a4658u, 0u);

    static constexpr std::array<u32, 18> kStrPtrs = {
        0x100346acu, 0x1003468cu, 0x10034694u, 0x1003469cu, 0x100346a4u, 0x100346b4u,
        0x100346c0u, 0x100346ccu, 0x100346d8u, 0x100346e4u, 0x100346f0u, 0x100346fcu,
        0x10034708u, 0x10034714u, 0x10034720u, 0x1003472cu, 0x10034738u, 0x10034744u,
    };
    for (u32 i = 0u; i < kStrPtrs.size(); ++i) {
        const u32 base = 0x104a47b0u + i * 8u;
        writeGuestU32(base, kStrPtrs[i]);
        writeGuestU32(base + 4u, kSafeStringVtable);
    }
}

void initActorStatic_028d780c() {
    const u64 pairVal = callU64(0x040050a8u);
    writeGuestU32(0x104ee760u, static_cast<u32>(pairVal >> 32));
    writeGuestU32(0x104ee764u, static_cast<u32>(pairVal & 0xffffffffu));

    const u32 val998c = readGuestU32(0x1015998cu);
    const u32 val9b44 = readGuestU32(0x10159b44u);
    const u32 val9b84 = readGuestU32(0x10159b84u);
    const u32 val9cb0 = readGuestU32(0x10159cb0u);
    const u32 val9cb4 = readGuestU32(0x10159cb4u);
    const u32 val9cb8 = readGuestU32(0x10159cb8u);
    const u32 val9cbc = readGuestU32(0x10159cbcu);
    const u32 val9cc0 = readGuestU32(0x10159cc0u);
    const u32 val9cc4 = readGuestU32(0x10159cc4u);
    const u32 val9dd0 = readGuestU32(0x10549dd0u);
    const u32 val9dd4 = readGuestU32(0x10549dd4u);
    const u32 val9dd8 = readGuestU32(0x10549dd8u);

    static constexpr std::array<u32, 7> kZeroAddrs = {
        0x104ee768u, 0x104ee76cu, 0x104ee770u, 0x104ee774u, 0x104ee778u, 0x104ee77cu, 0x104ee780u,
    };
    fillGuestU32(kZeroAddrs, 0u);
    writeGuestU32(0x104ee784u, val9cb0);
    writeGuestU32(0x104ee788u, val9cb4);
    writeGuestU32(0x104ee78cu, 0x008004efu);
    writeGuestU8(0x104ee790u, 0u);
    writeGuestU8(0x104ee791u, 0xfeu);

    static constexpr std::array<u32, 28> kAddrs9b44 = {
        0x104ee794u, 0x104ee798u, 0x104ee79cu, 0x104ee7a4u, 0x104ee7a8u, 0x104ee7acu, 0x104ee7f8u,
        0x104ee7fcu, 0x104ee808u, 0x104ee80cu, 0x104ee814u, 0x104ee81cu, 0x104ee824u, 0x104ee82cu,
        0x104ee834u, 0x104ee838u, 0x104ee844u, 0x104ee848u, 0x104ee85cu, 0x104ee86cu, 0x104ee878u,
        0x104ee888u, 0x104ee894u, 0x104ee8a4u, 0x104ee8b4u, 0x104ee8b8u, 0x104ee8bcu, 0x104ee8c0u,
    };
    static constexpr std::array<u32, 15> kAddrs9b84 = {
        0x104ee7b0u, 0x104ee7b4u, 0x104ee7b8u, 0x104ee7bcu, 0x104ee7c4u,
        0x104ee7c8u, 0x104ee7ccu, 0x104ee7d0u, 0x104ee7f0u, 0x104ee810u,
        0x104ee830u, 0x104ee850u, 0x104ee870u, 0x104ee890u, 0x104ee8b0u,
    };
    static constexpr std::array<u32, 33> kAddrs998c = {
        0x104ee7a0u, 0x104ee7c0u, 0x104ee7d4u, 0x104ee7d8u, 0x104ee7dcu, 0x104ee7e0u, 0x104ee7e4u,
        0x104ee7e8u, 0x104ee7ecu, 0x104ee7f4u, 0x104ee800u, 0x104ee804u, 0x104ee818u, 0x104ee820u,
        0x104ee828u, 0x104ee83cu, 0x104ee840u, 0x104ee84cu, 0x104ee854u, 0x104ee858u, 0x104ee860u,
        0x104ee864u, 0x104ee868u, 0x104ee874u, 0x104ee87cu, 0x104ee880u, 0x104ee884u, 0x104ee88cu,
        0x104ee898u, 0x104ee89cu, 0x104ee8a0u, 0x104ee8a8u, 0x104ee8acu,
    };
    static constexpr std::array<u32, 3> kAddrs9cb4 = {
        0x104ee8c4u,
        0x104ee8c8u,
        0x104ee8ccu,
    };
    static constexpr std::array<u32, 6> kAddrs9cc4 = {
        0x104ee8dcu, 0x104ee8e0u, 0x104ee8e4u, 0x104ee8e8u, 0x104ee8ecu, 0x104ee8f0u,
    };

    fillGuestU32(kAddrs9b44, val9b44);
    fillGuestU32(kAddrs9b84, val9b84);
    fillGuestU32(kAddrs998c, val998c);
    fillGuestU32(kAddrs9cb4, val9cb4);
    writeGuestU32(0x104ee8d0u, val9cb8);
    writeGuestU32(0x104ee8d4u, val9cbc);
    writeGuestU32(0x104ee8d8u, val9cc0);
    fillGuestU32(kAddrs9cc4, val9cc4);
    writeGuestU32(0x104ee8f4u, val9dd0);
    writeGuestU32(0x104ee8f8u, val9dd4);
    writeGuestU32(0x104ee8fcu, val9dd8);
}

void initActorStatic_02053c9c() {
    const u32 val9208 = readGuestU32(0x10009208u);
    const u32 val922c = readGuestU32(0x1000922cu);
    const u32 val9234 = readGuestU32(0x10009234u);
    const u32 val92a0 = readGuestU32(0x100092a0u);
    const u32 val930c = readGuestU32(0x1000930cu);
    const u32 val9310 = readGuestU32(0x10009310u);
    const u32 val9314 = readGuestU32(0x10009314u);
    const u32 val9318 = readGuestU32(0x10009318u);
    const u32 val931c = readGuestU32(0x1000931cu);
    const u32 val9320 = readGuestU32(0x10009320u);
    const u32 val9324 = readGuestU32(0x10009324u);

    writeGuestU32(0x1049a390u, 0u);
    writeGuestU32(0x1049a394u, val9310);
    writeGuestU32(0x1049a398u, val9314);
    writeGuestU32(0x1049a39cu, 0x008004efu);
    writeGuestU8(0x1049a3a0u, 0u);
    writeGuestU8(0x1049a3a1u, 0xfeu);

    static constexpr std::array<u32, 32> kAddrs9208 = {
        0x1049a3a4u, 0x1049a3a8u, 0x1049a3acu, 0x1049a3b4u, 0x1049a3b8u, 0x1049a3bcu, 0x1049a408u,
        0x1049a40cu, 0x1049a418u, 0x1049a41cu, 0x1049a424u, 0x1049a42cu, 0x1049a434u, 0x1049a43cu,
        0x1049a444u, 0x1049a448u, 0x1049a454u, 0x1049a458u, 0x1049a46cu, 0x1049a47cu, 0x1049a488u,
        0x1049a498u, 0x1049a4a4u, 0x1049a4b4u, 0x1049a4c4u, 0x1049a4c8u, 0x1049a4ccu, 0x1049a4d0u,
        0x1049a4e4u, 0x1049a504u, 0x1049a50cu, 0x1049a514u,
    };
    static constexpr std::array<u32, 33> kAddrs922c = {
        0x1049a3b0u, 0x1049a3d0u, 0x1049a3e4u, 0x1049a3e8u, 0x1049a3ecu, 0x1049a3f0u, 0x1049a3f4u,
        0x1049a3f8u, 0x1049a3fcu, 0x1049a404u, 0x1049a410u, 0x1049a414u, 0x1049a428u, 0x1049a430u,
        0x1049a438u, 0x1049a44cu, 0x1049a450u, 0x1049a45cu, 0x1049a464u, 0x1049a468u, 0x1049a470u,
        0x1049a474u, 0x1049a478u, 0x1049a484u, 0x1049a48cu, 0x1049a490u, 0x1049a494u, 0x1049a49cu,
        0x1049a4a8u, 0x1049a4acu, 0x1049a4b0u, 0x1049a4b8u, 0x1049a4bcu,
    };
    static constexpr std::array<u32, 15> kAddrs9234 = {
        0x1049a3c0u, 0x1049a3c4u, 0x1049a3c8u, 0x1049a3ccu, 0x1049a3d4u,
        0x1049a3d8u, 0x1049a3dcu, 0x1049a3e0u, 0x1049a400u, 0x1049a420u,
        0x1049a440u, 0x1049a460u, 0x1049a480u, 0x1049a4a0u, 0x1049a4c0u,
    };
    static constexpr std::array<u32, 3> kAddrs9314 = {
        0x1049a4d4u,
        0x1049a4d8u,
        0x1049a4dcu,
    };
    static constexpr std::array<u32, 2> kAddrsZero = {
        0x1049a4e0u,
        0x1049a540u,
    };
    static constexpr std::array<u32, 3> kAddrsOne = {
        0x1049a4e8u,
        0x1049a4f0u,
        0x1049a4f8u,
    };
    static constexpr std::array<u32, 3> kAddrsTwo = {
        0x1049a500u,
        0x1049a508u,
        0x1049a510u,
    };
    static constexpr std::array<u32, 2> kAddrs9318 = {
        0x1049a4ecu,
        0x1049a4fcu,
    };
    static constexpr std::array<u32, 3> kAddrs92a0 = {
        0x1049a518u,
        0x1049a524u,
        0x1049a534u,
    };
    static constexpr std::array<u32, 2> kAddrs9320 = {
        0x1049a51cu,
        0x1049a53cu,
    };
    static constexpr std::array<u32, 4> kAddrs9324 = {
        0x1049a528u,
        0x1049a52cu,
        0x1049a530u,
        0x1049a538u,
    };

    fillGuestU32(kAddrs9208, val9208);
    fillGuestU32(kAddrs922c, val922c);
    fillGuestU32(kAddrs9234, val9234);
    fillGuestU32(kAddrs9314, val9314);
    fillGuestU32(kAddrsZero, 0u);
    fillGuestU32(kAddrsOne, 1u);
    fillGuestU32(kAddrsTwo, 2u);
    fillGuestU32(kAddrs9318, val9318);
    writeGuestU32(0x1049a4f4u, val931c);
    fillGuestU32(kAddrs92a0, val92a0);
    fillGuestU32(kAddrs9320, val9320);
    writeGuestU32(0x1049a520u, val930c);
    fillGuestU32(kAddrs9324, val9324);
}

void initActorStatic_02021190() {
    const u32 val40f4 = readGuestU32(0x100040f4u);
    const u32 val40f8 = readGuestU32(0x100040f8u);
    const u32 val40fc = readGuestU32(0x100040fcu);
    const u32 val4100 = readGuestU32(0x10004100u);
    const u32 val4354 = readGuestU32(0x10004354u);
    const u32 val4358 = readGuestU32(0x10004358u);
    const u32 val435c = readGuestU32(0x1000435cu);
    const u32 val4360 = readGuestU32(0x10004360u);

    writeGuestU32(0x104997ccu, 0u);
    writeGuestU32(0x104997d0u, val435c);
    writeGuestU32(0x104997d4u, val4360);
    writeGuestU32(0x104997d8u, val4354);
    writeGuestU32(0x104997dcu, val4358);
    writeGuestU32(0x104997e0u, 0x008004efu);
    writeGuestU32(0x104997e4u, 0u);
    writeGuestU32(0x104997e8u, 0u);
    writeGuestU32(0x104997ecu, 0u);
    writeGuestU32(0x104997f0u, 0u);
    writeGuestU8(0x104997f4u, 0u);
    writeGuestU8(0x104997f5u, 0xfeu);

    static constexpr std::array<u32, 40> kAddrs40f4 = {
        0x104997f8u, 0x104997fcu, 0x10499800u, 0x10499808u, 0x1049980cu, 0x10499810u, 0x1049985cu,
        0x10499860u, 0x1049986cu, 0x10499870u, 0x10499878u, 0x10499880u, 0x10499888u, 0x10499890u,
        0x10499898u, 0x1049989cu, 0x104998a8u, 0x104998acu, 0x104998c0u, 0x104998d0u, 0x104998dcu,
        0x104998ecu, 0x104998f8u, 0x10499908u, 0x10499918u, 0x1049991cu, 0x10499920u, 0x10499924u,
        0x10499938u, 0x1049993cu, 0x10499940u, 0x10499948u, 0x1049994cu, 0x10499950u, 0x1049995cu,
        0x10499960u, 0x10499964u, 0x1049996cu, 0x10499970u, 0x10499974u,
    };
    static constexpr std::array<u32, 3> kAddrs40f8 = {
        0x10499958u,
        0x10499968u,
        0x10499978u,
    };
    static constexpr std::array<u32, 36> kAddrs40fc = {
        0x10499804u, 0x10499824u, 0x10499838u, 0x1049983cu, 0x10499840u, 0x10499844u,
        0x10499848u, 0x1049984cu, 0x10499850u, 0x10499858u, 0x10499864u, 0x10499868u,
        0x1049987cu, 0x10499884u, 0x1049988cu, 0x104998a0u, 0x104998a4u, 0x104998b0u,
        0x104998b8u, 0x104998bcu, 0x104998c4u, 0x104998c8u, 0x104998ccu, 0x104998d8u,
        0x104998e0u, 0x104998e4u, 0x104998e8u, 0x104998f0u, 0x104998fcu, 0x10499900u,
        0x10499904u, 0x1049990cu, 0x10499910u, 0x10499934u, 0x10499944u, 0x10499954u,
    };
    static constexpr std::array<u32, 15> kAddrs4100 = {
        0x10499814u, 0x10499818u, 0x1049981cu, 0x10499820u, 0x10499828u,
        0x1049982cu, 0x10499830u, 0x10499834u, 0x10499854u, 0x10499874u,
        0x10499894u, 0x104998b4u, 0x104998d4u, 0x104998f4u, 0x10499914u,
    };
    static constexpr std::array<u32, 3> kAddrs4358 = {
        0x10499928u,
        0x1049992cu,
        0x10499930u,
    };

    fillGuestU32(kAddrs40f4, val40f4);
    fillGuestU32(kAddrs40f8, val40f8);
    fillGuestU32(kAddrs40fc, val40fc);
    fillGuestU32(kAddrs4100, val4100);
    fillGuestU32(kAddrs4358, val4358);
}

void initActorStatic_024bc068() {
    const u32 val600c = readGuestU32(0x100c600cu);
    const u32 val6020 = readGuestU32(0x100c6020u);
    const u32 val602c = readGuestU32(0x100c602cu);
    const u32 val60ec = readGuestU32(0x100c60ecu);
    const u32 val60f0 = readGuestU32(0x100c60f0u);
    const u32 val60f4 = readGuestU32(0x100c60f4u);
    const u32 val60f8 = readGuestU32(0x100c60f8u);
    const u32 val60fc = readGuestU32(0x100c60fcu);

    writeGuestU32(0x104caf40u, 0x100c6100u);
    writeGuestU32(0x104caf44u, kSafeStringVtable);
    writeGuestU32(0x104caf48u, 0u);
    writeGuestU32(0x104caf4cu, val60f8);
    writeGuestU32(0x104caf50u, val60fc);
    writeGuestU32(0x104caf54u, val60ec);
    writeGuestU32(0x104caf58u, val60f0);
    writeGuestU32(0x104caf5cu, 0x008004efu);
    writeGuestU8(0x104caf60u, 0u);
    writeGuestU8(0x104caf61u, 0xfeu);

    static constexpr std::array<u32, 40> kAddrs600c = {
        0x104caf64u, 0x104caf68u, 0x104caf6cu, 0x104caf74u, 0x104caf78u, 0x104caf7cu, 0x104cafc8u,
        0x104cafccu, 0x104cafd8u, 0x104cafdcu, 0x104cafe4u, 0x104cafecu, 0x104caff4u, 0x104caffcu,
        0x104cb004u, 0x104cb008u, 0x104cb014u, 0x104cb018u, 0x104cb02cu, 0x104cb03cu, 0x104cb048u,
        0x104cb058u, 0x104cb064u, 0x104cb074u, 0x104cb084u, 0x104cb088u, 0x104cb08cu, 0x104cb090u,
        0x104cb0a4u, 0x104cb0a8u, 0x104cb0acu, 0x104cb0b4u, 0x104cb0b8u, 0x104cb0bcu, 0x104cb0c8u,
        0x104cb0ccu, 0x104cb0d0u, 0x104cb0d8u, 0x104cb0dcu, 0x104cb0e0u,
    };
    static constexpr std::array<u32, 36> kAddrs6020 = {
        0x104caf70u, 0x104caf90u, 0x104cafa4u, 0x104cafa8u, 0x104cafacu, 0x104cafb0u,
        0x104cafb4u, 0x104cafb8u, 0x104cafbcu, 0x104cafc4u, 0x104cafd0u, 0x104cafd4u,
        0x104cafe8u, 0x104caff0u, 0x104caff8u, 0x104cb00cu, 0x104cb010u, 0x104cb01cu,
        0x104cb024u, 0x104cb028u, 0x104cb030u, 0x104cb034u, 0x104cb038u, 0x104cb044u,
        0x104cb04cu, 0x104cb050u, 0x104cb054u, 0x104cb05cu, 0x104cb068u, 0x104cb06cu,
        0x104cb070u, 0x104cb078u, 0x104cb07cu, 0x104cb0a0u, 0x104cb0b0u, 0x104cb0c0u,
    };
    static constexpr std::array<u32, 3> kAddrs602c = {
        0x104cb0c4u,
        0x104cb0d4u,
        0x104cb0e4u,
    };
    static constexpr std::array<u32, 3> kAddrs60f0 = {
        0x104cb094u,
        0x104cb098u,
        0x104cb09cu,
    };
    static constexpr std::array<u32, 15> kAddrs60f4 = {
        0x104caf80u, 0x104caf84u, 0x104caf88u, 0x104caf8cu, 0x104caf94u,
        0x104caf98u, 0x104caf9cu, 0x104cafa0u, 0x104cafc0u, 0x104cafe0u,
        0x104cb000u, 0x104cb020u, 0x104cb040u, 0x104cb060u, 0x104cb080u,
    };

    fillGuestU32(kAddrs600c, val600c);
    fillGuestU32(kAddrs6020, val6020);
    fillGuestU32(kAddrs602c, val602c);
    fillGuestU32(kAddrs60f0, val60f0);
    fillGuestU32(kAddrs60f4, val60f4);
}

void initActorStatic_024832a0() {
    const u32 val12cc = readGuestU32(0x100c12ccu);
    const u32 val12e4 = readGuestU32(0x100c12e4u);
    const u32 val1300 = readGuestU32(0x100c1300u);
    const u32 val1354 = readGuestU32(0x100c1354u);
    const u32 val1408 = readGuestU32(0x100c1408u);
    const u32 val140c = readGuestU32(0x100c140cu);
    const u32 val1410 = readGuestU32(0x100c1410u);

    writeGuestU32(0x104c9a38u, 0x100c1414u);
    writeGuestU32(0x104c9a3cu, kSafeStringVtable);
    writeGuestU32(0x104c9a40u, val140c);
    writeGuestU32(0x104c9a44u, val1410);
    writeGuestU32(0x104c9a48u, 0u);
    writeGuestU32(0x104c9a4cu, val1408);
    writeGuestU32(0x104c9a50u, val1354);
    writeGuestU32(0x104c9a54u, 0x008004efu);
    writeGuestU32(0x104c9a58u, 0u);
    writeGuestU32(0x104c9a5cu, 0u);
    writeGuestU32(0x104c9a60u, 0u);
    writeGuestU32(0x104c9a64u, 0u);
    writeGuestU8(0x104c9a68u, 0u);
    writeGuestU8(0x104c9a69u, 0xfeu);
    writeGuestU32(0x104c9a6cu, 0x100c1428u);
    writeGuestU32(0x104c9a70u, kSafeStringVtable);
    writeGuestU32(0x104c9a74u, 0x100c143cu);
    writeGuestU32(0x104c9a78u, kSafeStringVtable);

    static constexpr std::array<u32, 28> kAddrs12cc = {
        0x104c9a7cu, 0x104c9a80u, 0x104c9a84u, 0x104c9a8cu, 0x104c9a90u, 0x104c9a94u, 0x104c9ae0u,
        0x104c9ae4u, 0x104c9af0u, 0x104c9af4u, 0x104c9afcu, 0x104c9b04u, 0x104c9b0cu, 0x104c9b14u,
        0x104c9b1cu, 0x104c9b20u, 0x104c9b2cu, 0x104c9b30u, 0x104c9b44u, 0x104c9b54u, 0x104c9b60u,
        0x104c9b70u, 0x104c9b7cu, 0x104c9b8cu, 0x104c9b9cu, 0x104c9ba0u, 0x104c9ba4u, 0x104c9ba8u,
    };
    static constexpr std::array<u32, 15> kAddrs12e4 = {
        0x104c9a98u, 0x104c9a9cu, 0x104c9aa0u, 0x104c9aa4u, 0x104c9aacu,
        0x104c9ab0u, 0x104c9ab4u, 0x104c9ab8u, 0x104c9ad8u, 0x104c9af8u,
        0x104c9b18u, 0x104c9b38u, 0x104c9b58u, 0x104c9b78u, 0x104c9b98u,
    };
    static constexpr std::array<u32, 33> kAddrs1300 = {
        0x104c9a88u, 0x104c9aa8u, 0x104c9abcu, 0x104c9ac0u, 0x104c9ac4u, 0x104c9ac8u, 0x104c9accu,
        0x104c9ad0u, 0x104c9ad4u, 0x104c9adcu, 0x104c9ae8u, 0x104c9aecu, 0x104c9b00u, 0x104c9b08u,
        0x104c9b10u, 0x104c9b24u, 0x104c9b28u, 0x104c9b34u, 0x104c9b3cu, 0x104c9b40u, 0x104c9b48u,
        0x104c9b4cu, 0x104c9b50u, 0x104c9b5cu, 0x104c9b64u, 0x104c9b68u, 0x104c9b6cu, 0x104c9b74u,
        0x104c9b80u, 0x104c9b84u, 0x104c9b88u, 0x104c9b90u, 0x104c9b94u,
    };
    static constexpr std::array<u32, 3> kAddrs1354 = {
        0x104c9bacu,
        0x104c9bb0u,
        0x104c9bb4u,
    };

    fillGuestU32(kAddrs12cc, val12cc);
    fillGuestU32(kAddrs12e4, val12e4);
    fillGuestU32(kAddrs1300, val1300);
    fillGuestU32(kAddrs1354, val1354);
}

} // namespace uking

BOTW_EXPORT(0x0216df64, &uking::initActorStatic_0216df64);
BOTW_EXPORT(0x028d780c, &uking::initActorStatic_028d780c);
BOTW_EXPORT(0x02053c9c, &uking::initActorStatic_02053c9c);
BOTW_EXPORT(0x02021190, &uking::initActorStatic_02021190);
BOTW_EXPORT(0x024bc068, &uking::initActorStatic_024bc068);
BOTW_EXPORT(0x024832a0, &uking::initActorStatic_024832a0);
