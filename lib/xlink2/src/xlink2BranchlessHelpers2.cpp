// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace {

[[maybe_unused]] inline u32 readU32(const u8* p) { return *reinterpret_cast<const be<u32>*>(p); }
[[maybe_unused]] inline u32 readU16(const u8* p) { return *reinterpret_cast<const be<u16>*>(p); }
[[maybe_unused]] inline u32 readU8(const u8* p) { return *p; }
[[maybe_unused]] inline u64 readU64(const u8* p) { return *reinterpret_cast<const be<u64>*>(p); }
[[maybe_unused]] inline void writeU32(u8* p, u32 v) { *reinterpret_cast<be<u32>*>(p) = v; }
[[maybe_unused]] inline void writeU16(u8* p, u16 v) { *reinterpret_cast<be<u16>*>(p) = v; }
[[maybe_unused]] inline void writeU8(u8* p, u8 v) { *p = v; }
[[maybe_unused]] inline void writeU64(u8* p, u64 v) { *reinterpret_cast<be<u64>*>(p) = v; }
[[maybe_unused]] inline u32 readGuestU32(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u32>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU16(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u16>>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u32 readGuestU8(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<u8>(addr);
#else
    (void)addr;
    return 0u;
#endif
}
[[maybe_unused]] inline u64 readGuestU64(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<be<u64>>(addr);
#else
    (void)addr;
    return 0ull;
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
[[maybe_unused]] inline void writeGuestU16(u32 addr, u16 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u16>>(addr) = val;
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
[[maybe_unused]] inline void writeGuestU64(u32 addr, u64 val) {
#if BOTW_GUEST_LAYOUT
    *botw::guest_to_host<be<u64>>(addr) = val;
#else
    (void)addr;
    (void)val;
#endif
}
[[maybe_unused]] void branchlessFn2_03b844b8() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c53dcu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c53e0u);
    writeGuestU32(0x10597d24u, 0x008004efu);
    writeGuestU32(0x10597d20u, v1);
    writeGuestU32(0x10597d1cu, v0);
}

[[maybe_unused]] void branchlessFn2_03b848d4() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c545cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c5460u);
    writeGuestU32(0x10597d30u, 0x008004efu);
    writeGuestU32(0x10597d2cu, v1);
    writeGuestU32(0x10597d28u, v0);
}

[[maybe_unused]] void branchlessFn2_03b84d98() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c54acu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c54b0u);
    writeGuestU32(0x10597d3cu, 0x008004efu);
    writeGuestU32(0x10597d38u, v1);
    writeGuestU32(0x10597d34u, v0);
}

[[maybe_unused]] void branchlessFn2_03b86760() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c564cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c5650u);
    writeGuestU32(0x10597d48u, 0x008004efu);
    writeGuestU32(0x10597d44u, v1);
    writeGuestU32(0x10597d40u, v0);
}

[[maybe_unused]] void branchlessFn2_03b87204() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c5744u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c5748u);
    writeGuestU32(0x10597d54u, 0x008004efu);
    writeGuestU32(0x10597d50u, v1);
    writeGuestU32(0x10597d4cu, v0);
}

[[maybe_unused]] void branchlessFn2_03b87c4c() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c5978u);
    writeGuestU32(0x10597d70u, 0x008004efu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c597cu);
    writeGuestU32(0x10597d60u, 0x103c5980u);
    writeGuestU32(0x10597d68u, v0);
    writeGuestU32(0x10597d6cu, v1);
    writeGuestU32(0x10597d64u, 0x10263910u);
    writeGuestU32(0x10597d58u, 0x103c5988u);
    writeGuestU32(0x10597d5cu, 0x10263910u);
}

[[maybe_unused]] void branchlessFn2_03b88a58() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c5bccu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c5bd0u);
    writeGuestU32(0x10597d7cu, 0x008004efu);
    writeGuestU32(0x10597d78u, v1);
    writeGuestU32(0x10597d74u, v0);
}

[[maybe_unused]] void branchlessFn2_03b8f104() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c5d7cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c5d80u);
    writeGuestU32(0x10597d88u, 0x008004efu);
    writeGuestU32(0x10597d84u, v1);
    writeGuestU32(0x10597d80u, v0);
}

[[maybe_unused]] void branchlessFn2_03b8f340() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c5e40u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c5e44u);
    writeGuestU32(0x10597d94u, 0x008004efu);
    writeGuestU32(0x10597d90u, v1);
    writeGuestU32(0x10597d8cu, v0);
}

[[maybe_unused]] void branchlessFn2_03b90624() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c5f6cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c5f70u);
    writeGuestU32(0x10597da0u, 0x008004efu);
    writeGuestU32(0x10597d9cu, v1);
    writeGuestU32(0x10597d98u, v0);
}

[[maybe_unused]] void branchlessFn2_03b90e48() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c60f4u);
    writeGuestU32(0x10597dbcu, 0x008004efu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c60f8u);
    writeGuestU32(0x10597dacu, 0x103c60fcu);
    writeGuestU32(0x10597db4u, v0);
    writeGuestU32(0x10597db8u, v1);
    writeGuestU32(0x10597db0u, 0x10263910u);
    writeGuestU32(0x10597da4u, 0x103c6104u);
    writeGuestU32(0x10597da8u, 0x10263910u);
}

[[maybe_unused]] void branchlessFn2_03b9326c() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6328u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c632cu);
    writeGuestU32(0x10597dc8u, 0x008004efu);
    writeGuestU32(0x10597dc4u, v1);
    writeGuestU32(0x10597dc0u, v0);
}

[[maybe_unused]] void branchlessFn2_03b9464c() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6430u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6434u);
    writeGuestU32(0x10597dd4u, 0x008004efu);
    writeGuestU32(0x10597dd0u, v1);
    writeGuestU32(0x10597dccu, v0);
}

[[maybe_unused]] void branchlessFn2_03b94a28() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c64b8u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c64bcu);
    writeGuestU32(0x10597de0u, 0x008004efu);
    writeGuestU32(0x10597ddcu, v1);
    writeGuestU32(0x10597dd8u, v0);
}

[[maybe_unused]] void branchlessFn2_03b95068() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6538u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c653cu);
    writeGuestU32(0x10597de4u, v0);
    writeGuestU32(0x10597de8u, v1);
}

[[maybe_unused]] void branchlessFn2_03b95d30() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c658cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6590u);
    writeGuestU32(0x10597df4u, 0x008004efu);
    writeGuestU32(0x10597df0u, v1);
    writeGuestU32(0x10597decu, v0);
}

[[maybe_unused]] void branchlessFn2_03b96324() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c65f8u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c65fcu);
    writeGuestU32(0x10597e00u, 0x008004efu);
    writeGuestU32(0x10597dfcu, v1);
    writeGuestU32(0x10597df8u, v0);
}

[[maybe_unused]] void branchlessFn2_03b96424() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6618u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c661cu);
    writeGuestU32(0x10597e04u, v0);
    writeGuestU32(0x10597e08u, v1);
}

[[maybe_unused]] void branchlessFn2_03b9645c() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6620u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6624u);
    writeGuestU32(0x10597e0cu, v0);
    writeGuestU32(0x10597e10u, v1);
}

[[maybe_unused]] void branchlessFn2_03b96d28() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6650u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6654u);
    writeGuestU32(0x10597e1cu, 0x008004efu);
    writeGuestU32(0x10597e18u, v1);
    writeGuestU32(0x10597e14u, v0);
}

[[maybe_unused]] void branchlessFn2_03b97100() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c66b0u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c66b4u);
    writeGuestU32(0x10597e28u, 0x008004efu);
    writeGuestU32(0x10597e24u, v1);
    writeGuestU32(0x10597e20u, v0);
}

[[maybe_unused]] void branchlessFn2_03b976ec() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c66e8u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c66ecu);
    writeGuestU32(0x10597e34u, 0x008004efu);
    writeGuestU32(0x10597e30u, v1);
    writeGuestU32(0x10597e2cu, v0);
}

[[maybe_unused]] void branchlessFn2_03b99a20() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6a64u);
    writeGuestU32(0x10597e3cu, v0);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6974u);
    writeGuestU32(0x10597e48u, 0x10263910u);
    writeGuestU32(0x10597e38u, v1);
    writeGuestU32(0x10597e44u, 0x103c6a80u);
    writeGuestU32(0x10597e50u, 0x10263910u);
    writeGuestU32(0x10597e4cu, 0x103c6a88u);
    writeGuestU32(0x10597e58u, 0x10263910u);
    writeGuestU32(0x10597e54u, 0x103c6a68u);
    writeGuestU32(0x10597e60u, 0x10263910u);
    writeGuestU32(0x10597e5cu, 0x103c6a70u);
    writeGuestU32(0x10597e68u, 0x10263910u);
    writeGuestU32(0x10597e64u, 0x103c6a90u);
    writeGuestU32(0x10597e40u, 0x008004efu);
    writeGuestU32(0x10597e70u, 0x10263910u);
    writeGuestU32(0x10597e6cu, 0x103c6a78u);
}

[[maybe_unused]] void branchlessFn2_03b99d20() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6a9cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6aa0u);
    writeGuestU32(0x10597e7cu, 0x008004efu);
    writeGuestU32(0x10597e78u, v1);
    writeGuestU32(0x10597e74u, v0);
}

[[maybe_unused]] void branchlessFn2_03b9a038() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6accu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6ad0u);
    writeGuestU32(0x10597e88u, 0x008004efu);
    writeGuestU32(0x10597e84u, v1);
    writeGuestU32(0x10597e80u, v0);
}

[[maybe_unused]] void branchlessFn2_03b9a328() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6af0u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6af4u);
    writeGuestU32(0x10597e94u, 0x008004efu);
    writeGuestU32(0x10597e90u, v1);
    writeGuestU32(0x10597e8cu, v0);
}

[[maybe_unused]] void branchlessFn2_03b9a884() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6b74u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6b78u);
    writeGuestU32(0x10597ea0u, 0x008004efu);
    writeGuestU32(0x10597e9cu, v1);
    writeGuestU32(0x10597e98u, v0);
}

[[maybe_unused]] void branchlessFn2_03b9bfb4() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6d30u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6d34u);
    writeGuestU32(0x10597eacu, 0x008004efu);
    writeGuestU32(0x10597ea8u, v1);
    writeGuestU32(0x10597ea4u, v0);
}

[[maybe_unused]] void branchlessFn2_03b9e520() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6df8u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6dfcu);
    writeGuestU32(0x10597eb8u, 0x008004efu);
    writeGuestU32(0x10597eb4u, v1);
    writeGuestU32(0x10597eb0u, v0);
}

[[maybe_unused]] void branchlessFn2_03b9ee88() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c6e6cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c6e70u);
    writeGuestU32(0x10597ec4u, 0x008004efu);
    writeGuestU32(0x10597ec0u, v1);
    writeGuestU32(0x10597ebcu, v0);
}

[[maybe_unused]] u32 branchlessFn2_03b9f57c(u32 a0) {
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c0 = botw::abi::call<u32>(0x03b9f4c8u, a0);
#else
    [[maybe_unused]] const u32 c0 = 0u;
#endif
    [[maybe_unused]] u32 v1 = static_cast<u32>(a0 + 60u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03b9d18cu, v1);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] void branchlessFn2_03ba0d04() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c7114u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c7118u);
    writeGuestU32(0x10597ed0u, 0x008004efu);
    writeGuestU32(0x10597eccu, v1);
    writeGuestU32(0x10597ec8u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba25a4() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c7184u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c7188u);
    writeGuestU32(0x10597edcu, 0x008004efu);
    writeGuestU32(0x10597ed8u, v1);
    writeGuestU32(0x10597ed4u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba302c() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c71dcu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c71e0u);
    writeGuestU32(0x10597ee8u, 0x008004efu);
    writeGuestU32(0x10597ee4u, v1);
    writeGuestU32(0x10597ee0u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba32bc() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c720cu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c7210u);
    writeGuestU32(0x10597ef4u, 0x008004efu);
    writeGuestU32(0x10597ef0u, v1);
    writeGuestU32(0x10597eecu, v0);
}

[[maybe_unused]] void branchlessFn2_03ba35a8() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c7248u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c724cu);
    writeGuestU32(0x10597f00u, 0x008004efu);
    writeGuestU32(0x10597efcu, v1);
    writeGuestU32(0x10597ef8u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba39d0() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c72a0u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c72a4u);
    writeGuestU32(0x10597f0cu, 0x008004efu);
    writeGuestU32(0x10597f08u, v1);
    writeGuestU32(0x10597f04u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba3b20() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c73d8u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c73dcu);
    writeGuestU32(0x10597f18u, 0x008004efu);
    writeGuestU32(0x10597f14u, v1);
    writeGuestU32(0x10597f10u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba44f4() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c73f0u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c73f4u);
    writeGuestU32(0x10597f24u, 0x008004efu);
    writeGuestU32(0x10597f20u, v1);
    writeGuestU32(0x10597f1cu, v0);
}

[[maybe_unused]] void branchlessFn2_03ba7088() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c8564u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c8568u);
    writeGuestU32(0x10597f30u, 0x008004efu);
    writeGuestU32(0x10597f2cu, v1);
    writeGuestU32(0x10597f28u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba75e8() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c85d4u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c85d8u);
    writeGuestU32(0x10597f3cu, 0x008004efu);
    writeGuestU32(0x10597f38u, v1);
    writeGuestU32(0x10597f34u, v0);
}

[[maybe_unused]] void branchlessFn2_03ba7ad4() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103c8674u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103c8678u);
    writeGuestU32(0x10597f48u, 0x008004efu);
    writeGuestU32(0x10597f44u, v1);
    writeGuestU32(0x10597f40u, v0);
}

[[maybe_unused]] void branchlessFn2_03bb55a0() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103cbaa4u);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103cbaa8u);
    writeGuestU32(0x1059805cu, v0);
    writeGuestU32(0x10598060u, v1);
}

[[maybe_unused]] u32 branchlessFn2_03bbe884(u32 a0) {
    [[maybe_unused]] u32 v0 = static_cast<u32>(a0 + 96u);
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c1 = botw::abi::call<u32>(0x03bab8ccu, v0);
#else
    [[maybe_unused]] const u32 c1 = 0u;
#endif
#if BOTW_GUEST_LAYOUT
    [[maybe_unused]] const u32 c2 = botw::abi::call<u32>(0x03bbe694u, a0);
#else
    [[maybe_unused]] const u32 c2 = 0u;
#endif
    return c2;
}

[[maybe_unused]] void branchlessFn2_03bc5618() {
    [[maybe_unused]] u32 v0 = readGuestU32(0x103cd9ecu);
    [[maybe_unused]] u32 v1 = readGuestU32(0x103cd9f0u);
    writeGuestU32(0x1059823cu, v0);
    writeGuestU32(0x10598240u, v1);
}

} // namespace

BOTW_EXPORT(0x03b844b8, &branchlessFn2_03b844b8);
BOTW_EXPORT(0x03b848d4, &branchlessFn2_03b848d4);
BOTW_EXPORT(0x03b84d98, &branchlessFn2_03b84d98);
BOTW_EXPORT(0x03b86760, &branchlessFn2_03b86760);
BOTW_EXPORT(0x03b87204, &branchlessFn2_03b87204);
BOTW_EXPORT(0x03b87c4c, &branchlessFn2_03b87c4c);
BOTW_EXPORT(0x03b88a58, &branchlessFn2_03b88a58);
BOTW_EXPORT(0x03b8f104, &branchlessFn2_03b8f104);
BOTW_EXPORT(0x03b8f340, &branchlessFn2_03b8f340);
BOTW_EXPORT(0x03b90624, &branchlessFn2_03b90624);
BOTW_EXPORT(0x03b90e48, &branchlessFn2_03b90e48);
BOTW_EXPORT(0x03b9326c, &branchlessFn2_03b9326c);
BOTW_EXPORT(0x03b9464c, &branchlessFn2_03b9464c);
BOTW_EXPORT(0x03b94a28, &branchlessFn2_03b94a28);
BOTW_EXPORT(0x03b95068, &branchlessFn2_03b95068);
BOTW_EXPORT(0x03b95d30, &branchlessFn2_03b95d30);
BOTW_EXPORT(0x03b96324, &branchlessFn2_03b96324);
BOTW_EXPORT(0x03b96424, &branchlessFn2_03b96424);
BOTW_EXPORT(0x03b9645c, &branchlessFn2_03b9645c);
BOTW_EXPORT(0x03b96d28, &branchlessFn2_03b96d28);
BOTW_EXPORT(0x03b97100, &branchlessFn2_03b97100);
BOTW_EXPORT(0x03b976ec, &branchlessFn2_03b976ec);
BOTW_EXPORT(0x03b99a20, &branchlessFn2_03b99a20);
BOTW_EXPORT(0x03b99d20, &branchlessFn2_03b99d20);
BOTW_EXPORT(0x03b9a038, &branchlessFn2_03b9a038);
BOTW_EXPORT(0x03b9a328, &branchlessFn2_03b9a328);
BOTW_EXPORT(0x03b9a884, &branchlessFn2_03b9a884);
BOTW_EXPORT(0x03b9bfb4, &branchlessFn2_03b9bfb4);
BOTW_EXPORT(0x03b9e520, &branchlessFn2_03b9e520);
BOTW_EXPORT(0x03b9ee88, &branchlessFn2_03b9ee88);
BOTW_EXPORT(0x03b9f57c, &branchlessFn2_03b9f57c);
BOTW_EXPORT(0x03ba0d04, &branchlessFn2_03ba0d04);
BOTW_EXPORT(0x03ba25a4, &branchlessFn2_03ba25a4);
BOTW_EXPORT(0x03ba302c, &branchlessFn2_03ba302c);
BOTW_EXPORT(0x03ba32bc, &branchlessFn2_03ba32bc);
BOTW_EXPORT(0x03ba35a8, &branchlessFn2_03ba35a8);
BOTW_EXPORT(0x03ba39d0, &branchlessFn2_03ba39d0);
BOTW_EXPORT(0x03ba3b20, &branchlessFn2_03ba3b20);
BOTW_EXPORT(0x03ba44f4, &branchlessFn2_03ba44f4);
BOTW_EXPORT(0x03ba7088, &branchlessFn2_03ba7088);
BOTW_EXPORT(0x03ba75e8, &branchlessFn2_03ba75e8);
BOTW_EXPORT(0x03ba7ad4, &branchlessFn2_03ba7ad4);
BOTW_EXPORT(0x03bb55a0, &branchlessFn2_03bb55a0);
BOTW_EXPORT(0x03bbe884, &branchlessFn2_03bbe884);
BOTW_EXPORT(0x03bc5618, &branchlessFn2_03bc5618);
