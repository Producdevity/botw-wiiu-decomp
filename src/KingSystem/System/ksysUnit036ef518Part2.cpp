#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/mem.h"

#include <array>
#include <cstdint>

namespace ksys {

#if BOTW_GUEST_LAYOUT
namespace detail_ksysUnit036ef518Part2 {

constexpr u32 kFnHeapAlloc = 0x0308e5a0u;
constexpr u32 kFnFormatSafeString1024 = 0x036ef770u;
constexpr u32 kFnGetShaderExt = 0x03a4e578u;
constexpr u32 kFnAllocUniformBlocks = 0x03a7b08cu;
constexpr u32 kFnSetUniformBlockName = 0x03a7b260u;
constexpr u32 kFnAllocSamplers = 0x03a7b300u;
constexpr u32 kFnSetSamplerName = 0x03a7b4d4u;
constexpr u32 kFnAllocUniformVars = 0x03a7b7e8u;
constexpr u32 kFnSetUniformVarName = 0x03a7b9bcu;
constexpr u32 kFnCtorShaderArchive = 0x03a7c1dcu;
constexpr u32 kFnInitShaderArchive = 0x03a7d3dcu;
constexpr u32 kFnFinalizeShaderArchive = 0x03a7dbecu;
constexpr u32 kFnFindShaderProgramIdx = 0x03a7dc28u;

constexpr u32 kSafeStringVtableAddr = 0x10263910u;
constexpr u32 kArchiveFmtAddr = 0x10307928u;
constexpr u32 kProgramTableAddr = 0x10307544u;

constexpr std::array<u32, 4> kArchiveNameGlobals = {
    0x1047bee4u,
    0x1047bee8u,
    0x1047beecu,
    0x1047bef0u,
};

inline u8* offsetPtr(u8* base, s32 offset) {
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + static_cast<u32>(offset));
}

inline u32 readU32(const u8* ptr) {
    return static_cast<u32>(*reinterpret_cast<const botw::be<u32>*>(ptr));
}

inline void writeU32(u8* ptr, u32 value) { *reinterpret_cast<botw::be<u32>*>(ptr) = value; }

inline u32 readGlobalU32(u32 addr) { return readU32(botw::guest_to_host<const u8>(addr)); }

inline u8* readGuestPtr(const u8* ptr) { return botw::guest_to_host<u8>(readU32(ptr)); }

inline void writeGuestPtr(u8* ptr, const u8* target) { writeU32(ptr, botw::host_to_guest(target)); }

enum class BindKind : u8 {
    UniformBlock,
    UniformVar,
    Sampler,
};

struct ShaderBindEntry {
    BindKind kind;
    u8 slot;
    u32 nameAddr;
};

struct ShaderProgramSpec {
    u8 uboCount;
    u8 uvarCount;
    u8 samplerCount;
    u16 bindOffset;
    u8 bindCount;
};

constexpr std::array<u8, 55> kProgramSpecIndex = {
    0u,  0u,  0u,  1u,  2u,  2u,  3u,  4u,  5u,  5u,  6u,  7u,  8u,  9u,  10u, 11u, 11u, 11u, 11u,
    11u, 11u, 11u, 11u, 11u, 12u, 13u, 14u, 15u, 16u, 16u, 17u, 17u, 17u, 18u, 19u, 20u, 20u, 21u,
    22u, 23u, 24u, 25u, 26u, 27u, 28u, 29u, 30u, 31u, 32u, 33u, 34u, 34u, 35u, 36u, 37u,
};

constexpr std::array<ShaderProgramSpec, 38> kProgramSpecs = {{
    {8u, 0u, 2u, 0u, 10u},    {5u, 0u, 1u, 10u, 6u},    {4u, 0u, 2u, 16u, 6u},
    {10u, 0u, 3u, 22u, 13u},  {9u, 0u, 2u, 35u, 11u},   {6u, 0u, 2u, 46u, 8u},
    {4u, 0u, 1u, 54u, 5u},    {4u, 0u, 1u, 59u, 5u},    {5u, 0u, 1u, 64u, 6u},
    {4u, 0u, 0u, 70u, 4u},    {4u, 0u, 1u, 74u, 5u},    {23u, 0u, 10u, 79u, 33u},
    {7u, 0u, 4u, 112u, 11u},  {8u, 0u, 8u, 123u, 16u},  {8u, 0u, 2u, 139u, 10u},
    {7u, 0u, 4u, 149u, 11u},  {10u, 0u, 7u, 160u, 17u}, {3u, 0u, 1u, 177u, 4u},
    {4u, 0u, 0u, 181u, 4u},   {1u, 0u, 0u, 185u, 1u},   {5u, 0u, 4u, 186u, 9u},
    {0u, 0u, 1u, 195u, 1u},   {4u, 0u, 0u, 196u, 4u},   {5u, 0u, 2u, 200u, 7u},
    {0u, 7u, 10u, 207u, 17u}, {0u, 7u, 8u, 224u, 15u},  {0u, 7u, 5u, 239u, 12u},
    {0u, 8u, 13u, 251u, 21u}, {5u, 0u, 1u, 272u, 6u},   {6u, 0u, 1u, 278u, 7u},
    {6u, 0u, 0u, 285u, 6u},   {0u, 1u, 0u, 291u, 1u},   {0u, 1u, 0u, 292u, 1u},
    {0u, 2u, 0u, 293u, 2u},   {0u, 1u, 1u, 295u, 2u},   {0u, 0u, 1u, 297u, 1u},
    {0u, 4u, 3u, 298u, 7u},   {0u, 0u, 1u, 305u, 1u},
}};

constexpr std::array<ShaderBindEntry, 306> kShaderBindings = {{
    {BindKind::UniformBlock, 0u, 0x103078c4u},  {BindKind::UniformBlock, 1u, 0x103078ccu},
    {BindKind::UniformBlock, 2u, 0x10307f2cu},  {BindKind::UniformBlock, 3u, 0x10307a40u},
    {BindKind::UniformBlock, 4u, 0x10307f3cu},  {BindKind::UniformBlock, 5u, 0x10307c68u},
    {BindKind::UniformBlock, 6u, 0x10307f4cu},  {BindKind::UniformBlock, 7u, 0x10307f64u},
    {BindKind::Sampler, 0u, 0x10307c7cu},       {BindKind::Sampler, 1u, 0x10307c88u},
    {BindKind::UniformBlock, 0u, 0x103078c4u},  {BindKind::UniformBlock, 1u, 0x103078ccu},
    {BindKind::UniformBlock, 2u, 0x10307a40u},  {BindKind::UniformBlock, 3u, 0x10307f3cu},
    {BindKind::UniformBlock, 4u, 0x10307970u},  {BindKind::Sampler, 0u, 0x10307e7cu},
    {BindKind::UniformBlock, 0u, 0x103078c4u},  {BindKind::UniformBlock, 1u, 0x103078ccu},
    {BindKind::UniformBlock, 2u, 0x10307a40u},  {BindKind::UniformBlock, 3u, 0x10307f3cu},
    {BindKind::Sampler, 0u, 0x10307c98u},       {BindKind::Sampler, 1u, 0x10307fa4u},
    {BindKind::UniformBlock, 0u, 0x103078c4u},  {BindKind::UniformBlock, 1u, 0x103078ccu},
    {BindKind::UniformBlock, 2u, 0x10307a40u},  {BindKind::UniformBlock, 3u, 0x10307f3cu},
    {BindKind::UniformBlock, 4u, 0x10307c68u},  {BindKind::UniformBlock, 5u, 0x10307f4cu},
    {BindKind::UniformBlock, 6u, 0x10307f64u},  {BindKind::UniformBlock, 7u, 0x10307a4cu},
    {BindKind::UniformBlock, 8u, 0x10307f7cu},  {BindKind::UniformBlock, 9u, 0x10307f90u},
    {BindKind::Sampler, 0u, 0x10307e7cu},       {BindKind::Sampler, 1u, 0x10307e94u},
    {BindKind::Sampler, 2u, 0x10307c88u},       {BindKind::UniformBlock, 0u, 0x103078c4u},
    {BindKind::UniformBlock, 1u, 0x103078ccu},  {BindKind::UniformBlock, 2u, 0x10307a40u},
    {BindKind::UniformBlock, 3u, 0x10307f3cu},  {BindKind::UniformBlock, 4u, 0x10307fb0u},
    {BindKind::UniformBlock, 5u, 0x10307fc4u},  {BindKind::UniformBlock, 6u, 0x10307ca4u},
    {BindKind::UniformBlock, 7u, 0x10307fd8u},  {BindKind::UniformBlock, 8u, 0x10307a4cu},
    {BindKind::Sampler, 0u, 0x10307c20u},       {BindKind::Sampler, 1u, 0x10307fe8u},
    {BindKind::UniformBlock, 0u, 0x103078c4u},  {BindKind::UniformBlock, 1u, 0x103078ccu},
    {BindKind::UniformBlock, 2u, 0x103078d4u},  {BindKind::UniformBlock, 3u, 0x10307a40u},
    {BindKind::UniformBlock, 4u, 0x10307f3cu},  {BindKind::UniformBlock, 5u, 0x10308000u},
    {BindKind::Sampler, 0u, 0x10307e7cu},       {BindKind::Sampler, 1u, 0x10307e94u},
    {BindKind::UniformBlock, 0u, 0x103078c4u},  {BindKind::UniformBlock, 1u, 0x103078ccu},
    {BindKind::UniformBlock, 2u, 0x10307a40u},  {BindKind::UniformBlock, 3u, 0x10307ff4u},
    {BindKind::Sampler, 0u, 0x10307e7cu},       {BindKind::UniformBlock, 0u, 0x103078c4u},
    {BindKind::UniformBlock, 1u, 0x103078ccu},  {BindKind::UniformBlock, 2u, 0x10307a40u},
    {BindKind::UniformBlock, 3u, 0x10307ff4u},  {BindKind::Sampler, 0u, 0x10307e94u},
    {BindKind::UniformBlock, 0u, 0x1030800cu},  {BindKind::UniformBlock, 1u, 0x10308018u},
    {BindKind::UniformBlock, 2u, 0x10307a40u},  {BindKind::UniformBlock, 3u, 0x10307cb8u},
    {BindKind::UniformBlock, 4u, 0x10307cc4u},  {BindKind::Sampler, 0u, 0x10307cd0u},
    {BindKind::UniformBlock, 0u, 0x10308024u},  {BindKind::UniformBlock, 1u, 0x10308030u},
    {BindKind::UniformBlock, 2u, 0x10307930u},  {BindKind::UniformBlock, 3u, 0x10307938u},
    {BindKind::UniformBlock, 0u, 0x10307f3cu},  {BindKind::UniformBlock, 1u, 0x1030803cu},
    {BindKind::UniformBlock, 2u, 0x10307cdcu},  {BindKind::UniformBlock, 3u, 0x103078dcu},
    {BindKind::Sampler, 0u, 0x10307cecu},       {BindKind::UniformBlock, 0u, 0x10307cf8u},
    {BindKind::UniformBlock, 1u, 0x10308048u},  {BindKind::UniformBlock, 2u, 0x10308054u},
    {BindKind::UniformBlock, 3u, 0x10308060u},  {BindKind::UniformBlock, 4u, 0x10307d04u},
    {BindKind::UniformBlock, 5u, 0x10307a58u},  {BindKind::UniformBlock, 6u, 0x10307a74u},
    {BindKind::UniformBlock, 7u, 0x10308070u},  {BindKind::UniformBlock, 8u, 0x10307a90u},
    {BindKind::UniformBlock, 9u, 0x10307a40u},  {BindKind::UniformBlock, 10u, 0x1030803cu},
    {BindKind::UniformBlock, 11u, 0x10307a9cu}, {BindKind::UniformBlock, 12u, 0x10308088u},
    {BindKind::UniformBlock, 13u, 0x10307d1cu}, {BindKind::UniformBlock, 14u, 0x1030809cu},
    {BindKind::UniformBlock, 15u, 0x10307980u}, {BindKind::UniformBlock, 16u, 0x103080b0u},
    {BindKind::UniformBlock, 17u, 0x10307d30u}, {BindKind::UniformBlock, 18u, 0x10307d40u},
    {BindKind::UniformBlock, 19u, 0x10307aa8u}, {BindKind::UniformBlock, 20u, 0x103080c4u},
    {BindKind::UniformBlock, 21u, 0x103080d0u}, {BindKind::UniformBlock, 22u, 0x10307d54u},
    {BindKind::Sampler, 0u, 0x10307cecu},       {BindKind::Sampler, 1u, 0x10307c38u},
    {BindKind::Sampler, 2u, 0x10307d68u},       {BindKind::Sampler, 3u, 0x10307abcu},
    {BindKind::Sampler, 4u, 0x10307ad0u},       {BindKind::Sampler, 5u, 0x10307d78u},
    {BindKind::Sampler, 6u, 0x10307d88u},       {BindKind::Sampler, 7u, 0x10307d98u},
    {BindKind::Sampler, 8u, 0x10307eb8u},       {BindKind::Sampler, 9u, 0x103080e4u},
    {BindKind::UniformBlock, 0u, 0x1030803cu},  {BindKind::UniformBlock, 1u, 0x103080f8u},
    {BindKind::UniformBlock, 2u, 0x10307cf8u},  {BindKind::UniformBlock, 3u, 0x10308048u},
    {BindKind::UniformBlock, 4u, 0x10307da8u},  {BindKind::UniformBlock, 5u, 0x10307db8u},
    {BindKind::UniformBlock, 6u, 0x103080d0u},  {BindKind::Sampler, 0u, 0x10307cecu},
    {BindKind::Sampler, 1u, 0x1030810cu},       {BindKind::Sampler, 2u, 0x10307c38u},
    {BindKind::Sampler, 3u, 0x10307dd0u},       {BindKind::UniformBlock, 0u, 0x10307ae4u},
    {BindKind::UniformBlock, 1u, 0x10307cf8u},  {BindKind::UniformBlock, 2u, 0x10308048u},
    {BindKind::UniformBlock, 3u, 0x10307da8u},  {BindKind::UniformBlock, 4u, 0x1030803cu},
    {BindKind::UniformBlock, 5u, 0x10307cdcu},  {BindKind::UniformBlock, 6u, 0x10308118u},
    {BindKind::UniformBlock, 7u, 0x10307998u},  {BindKind::Sampler, 0u, 0x10307cecu},
    {BindKind::Sampler, 1u, 0x103079a8u},       {BindKind::Sampler, 2u, 0x10308128u},
    {BindKind::Sampler, 3u, 0x103079b8u},       {BindKind::Sampler, 4u, 0x103079c8u},
    {BindKind::Sampler, 5u, 0x10307de0u},       {BindKind::Sampler, 6u, 0x1030813cu},
    {BindKind::Sampler, 7u, 0x10307c38u},       {BindKind::UniformBlock, 0u, 0x1030803cu},
    {BindKind::UniformBlock, 1u, 0x10308000u},  {BindKind::UniformBlock, 2u, 0x1030814cu},
    {BindKind::UniformBlock, 3u, 0x10308160u},  {BindKind::UniformBlock, 4u, 0x10307af0u},
    {BindKind::UniformBlock, 5u, 0x10308170u},  {BindKind::UniformBlock, 6u, 0x10307df0u},
    {BindKind::UniformBlock, 7u, 0x10307e00u},  {BindKind::Sampler, 0u, 0x10307c08u},
    {BindKind::Sampler, 1u, 0x10307c14u},       {BindKind::UniformBlock, 0u, 0x10307a90u},
    {BindKind::UniformBlock, 1u, 0x103078c4u},  {BindKind::UniformBlock, 2u, 0x1030817cu},
    {BindKind::UniformBlock, 3u, 0x10307b04u},  {BindKind::UniformBlock, 4u, 0x10308194u},
    {BindKind::UniformBlock, 5u, 0x103081a4u},  {BindKind::UniformBlock, 6u, 0x103081b0u},
    {BindKind::Sampler, 0u, 0x103081c4u},       {BindKind::Sampler, 1u, 0x10307b18u},
    {BindKind::Sampler, 2u, 0x10307c38u},       {BindKind::Sampler, 3u, 0x103081d4u},
    {BindKind::UniformBlock, 0u, 0x10308000u},  {BindKind::UniformBlock, 1u, 0x10307a90u},
    {BindKind::UniformBlock, 2u, 0x10307f3cu},  {BindKind::UniformBlock, 3u, 0x103079d8u},
    {BindKind::UniformBlock, 4u, 0x103081e0u},  {BindKind::UniformBlock, 5u, 0x10307cf8u},
    {BindKind::UniformBlock, 6u, 0x10308048u},  {BindKind::UniformBlock, 7u, 0x10307da8u},
    {BindKind::UniformBlock, 8u, 0x1030803cu},  {BindKind::UniformBlock, 9u, 0x10307a9cu},
    {BindKind::Sampler, 0u, 0x103081f4u},       {BindKind::Sampler, 1u, 0x10308210u},
    {BindKind::Sampler, 2u, 0x103079e8u},       {BindKind::Sampler, 3u, 0x10307e14u},
    {BindKind::Sampler, 4u, 0x10308224u},       {BindKind::Sampler, 5u, 0x10307c38u},
    {BindKind::Sampler, 6u, 0x10307d98u},       {BindKind::UniformBlock, 0u, 0x10307b24u},
    {BindKind::UniformBlock, 1u, 0x10307940u},  {BindKind::UniformBlock, 2u, 0x103079f8u},
    {BindKind::Sampler, 0u, 0x10307b30u},       {BindKind::UniformBlock, 0u, 0x10307ae4u},
    {BindKind::UniformBlock, 1u, 0x10307e28u},  {BindKind::UniformBlock, 2u, 0x10307b3cu},
    {BindKind::UniformBlock, 3u, 0x10307b48u},  {BindKind::UniformBlock, 0u, 0x1030803cu},
    {BindKind::UniformBlock, 0u, 0x103078ccu},  {BindKind::UniformBlock, 1u, 0x10307b54u},
    {BindKind::UniformBlock, 2u, 0x10307b60u},  {BindKind::UniformBlock, 3u, 0x10307b6cu},
    {BindKind::UniformBlock, 4u, 0x10308230u},  {BindKind::Sampler, 0u, 0x10307e7cu},
    {BindKind::Sampler, 1u, 0x10307e94u},       {BindKind::Sampler, 2u, 0x10307e88u},
    {BindKind::Sampler, 3u, 0x10308244u},       {BindKind::Sampler, 0u, 0x10308250u},
    {BindKind::UniformBlock, 0u, 0x10307a08u},  {BindKind::UniformBlock, 1u, 0x1030825cu},
    {BindKind::UniformBlock, 2u, 0x10307cb8u},  {BindKind::UniformBlock, 3u, 0x10307cc4u},
    {BindKind::UniformBlock, 0u, 0x10307a08u},  {BindKind::UniformBlock, 1u, 0x1030826cu},
    {BindKind::UniformBlock, 2u, 0x10307ae4u},  {BindKind::UniformBlock, 3u, 0x103078e4u},
    {BindKind::UniformBlock, 4u, 0x10307948u},  {BindKind::Sampler, 0u, 0x10307e7cu},
    {BindKind::Sampler, 1u, 0x103081d4u},       {BindKind::UniformVar, 0u, 0x10307a28u},
    {BindKind::UniformVar, 1u, 0x10307a34u},    {BindKind::UniformVar, 2u, 0x10307ba8u},
    {BindKind::UniformVar, 3u, 0x10307e64u},    {BindKind::UniformVar, 4u, 0x10307bb4u},
    {BindKind::UniformVar, 5u, 0x10307bc0u},    {BindKind::UniformVar, 6u, 0x10307e70u},
    {BindKind::Sampler, 0u, 0x10307e7cu},       {BindKind::Sampler, 1u, 0x10307e88u},
    {BindKind::Sampler, 2u, 0x10307e94u},       {BindKind::Sampler, 3u, 0x10307ea4u},
    {BindKind::Sampler, 4u, 0x10307eb8u},       {BindKind::Sampler, 5u, 0x10307bccu},
    {BindKind::Sampler, 6u, 0x10307bdcu},       {BindKind::Sampler, 7u, 0x10307960u},
    {BindKind::Sampler, 8u, 0x10307becu},       {BindKind::Sampler, 9u, 0x10307ec8u},
    {BindKind::UniformVar, 0u, 0x10307a28u},    {BindKind::UniformVar, 1u, 0x10307a34u},
    {BindKind::UniformVar, 2u, 0x10307ba8u},    {BindKind::UniformVar, 3u, 0x10307e64u},
    {BindKind::UniformVar, 4u, 0x10307bb4u},    {BindKind::UniformVar, 5u, 0x10307bfcu},
    {BindKind::UniformVar, 6u, 0x10307e70u},    {BindKind::Sampler, 0u, 0x10307e7cu},
    {BindKind::Sampler, 1u, 0x10307c08u},       {BindKind::Sampler, 2u, 0x10307c14u},
    {BindKind::Sampler, 3u, 0x10307bccu},       {BindKind::Sampler, 4u, 0x10307bdcu},
    {BindKind::Sampler, 5u, 0x10307960u},       {BindKind::Sampler, 6u, 0x10307becu},
    {BindKind::Sampler, 7u, 0x10307ec8u},       {BindKind::UniformVar, 3u, 0x10307a28u},
    {BindKind::UniformVar, 0u, 0x10307a34u},    {BindKind::UniformVar, 1u, 0x10307ba8u},
    {BindKind::UniformVar, 4u, 0x10307e64u},    {BindKind::UniformVar, 2u, 0x10307bb4u},
    {BindKind::UniformVar, 5u, 0x10307bc0u},    {BindKind::UniformVar, 6u, 0x10307e70u},
    {BindKind::Sampler, 0u, 0x10307c20u},       {BindKind::Sampler, 1u, 0x10307bdcu},
    {BindKind::Sampler, 2u, 0x10307becu},       {BindKind::Sampler, 3u, 0x10307ec8u},
    {BindKind::Sampler, 4u, 0x10307c2cu},       {BindKind::UniformVar, 0u, 0x10307a28u},
    {BindKind::UniformVar, 1u, 0x10307a34u},    {BindKind::UniformVar, 2u, 0x10307ba8u},
    {BindKind::UniformVar, 3u, 0x10307e64u},    {BindKind::UniformVar, 4u, 0x10307bb4u},
    {BindKind::UniformVar, 5u, 0x10307ed8u},    {BindKind::UniformVar, 6u, 0x10307ee4u},
    {BindKind::UniformVar, 7u, 0x10307e70u},    {BindKind::Sampler, 0u, 0x10307e7cu},
    {BindKind::Sampler, 1u, 0x10307e88u},       {BindKind::Sampler, 3u, 0x10307e94u},
    {BindKind::Sampler, 2u, 0x10307c20u},       {BindKind::Sampler, 4u, 0x10307eb8u},
    {BindKind::Sampler, 5u, 0x10307c38u},       {BindKind::Sampler, 6u, 0x10307ef0u},
    {BindKind::Sampler, 7u, 0x10307c44u},       {BindKind::Sampler, 8u, 0x10307efcu},
    {BindKind::Sampler, 9u, 0x10307f08u},       {BindKind::Sampler, 10u, 0x10307c50u},
    {BindKind::Sampler, 11u, 0x10307c5cu},      {BindKind::Sampler, 12u, 0x10307f1cu},
    {BindKind::UniformBlock, 0u, 0x10307b78u},  {BindKind::UniformBlock, 1u, 0x10307b84u},
    {BindKind::UniformBlock, 2u, 0x10307ae4u},  {BindKind::UniformBlock, 3u, 0x10307b90u},
    {BindKind::UniformBlock, 4u, 0x103078e4u},  {BindKind::Sampler, 0u, 0x103078ecu},
    {BindKind::UniformBlock, 0u, 0x1030827cu},  {BindKind::UniformBlock, 1u, 0x10307b78u},
    {BindKind::UniformBlock, 2u, 0x10307b84u},  {BindKind::UniformBlock, 3u, 0x1030825cu},
    {BindKind::UniformBlock, 4u, 0x10308288u},  {BindKind::UniformBlock, 5u, 0x10307b9cu},
    {BindKind::Sampler, 0u, 0x10307e7cu},       {BindKind::UniformBlock, 0u, 0x10307950u},
    {BindKind::UniformBlock, 1u, 0x10307948u},  {BindKind::UniformBlock, 2u, 0x103078f4u},
    {BindKind::UniformBlock, 3u, 0x103078fcu},  {BindKind::UniformBlock, 4u, 0x10307904u},
    {BindKind::UniformBlock, 5u, 0x1030790cu},  {BindKind::UniformVar, 0u, 0x10307958u},
    {BindKind::UniformVar, 0u, 0x10307924u},    {BindKind::UniformVar, 0u, 0x10307914u},
    {BindKind::UniformVar, 1u, 0x10307924u},    {BindKind::UniformVar, 0u, 0x10307914u},
    {BindKind::Sampler, 0u, 0x1030791cu},       {BindKind::Sampler, 0u, 0x1030791cu},
    {BindKind::UniformVar, 0u, 0x10308294u},    {BindKind::UniformVar, 1u, 0x10307a18u},
    {BindKind::UniformVar, 2u, 0x10307e34u},    {BindKind::UniformVar, 3u, 0x10307e44u},
    {BindKind::Sampler, 0u, 0x103082a4u},       {BindKind::Sampler, 1u, 0x103082b4u},
    {BindKind::Sampler, 2u, 0x10307e54u},       {BindKind::Sampler, 0u, 0x10307c7cu},
}};

} // namespace detail_ksysUnit036ef518Part2
#endif

void loadTerrainShaderPrograms(u8* self, u8* heap, u32 loadFlags) {
#if BOTW_GUEST_LAYOUT
    using namespace detail_ksysUnit036ef518Part2;

    const u32 archiveFlags = (loadFlags ^ 1u) | 4u;
    botw::GuestLocal<std::array<u8, 1036>> formatBuf;
    botw::GuestLocal<std::array<botw::be<u32>, 2>> archiveInitPair;

    for (u32 k = 0u; k < 4u; ++k) {
        u8* resLoader = readGuestPtr(offsetPtr(self, 0x4a40));
        const u32 extPtr = botw::abi::call<u32>(kFnGetShaderExt);
        const u32 namePtr = readGlobalU32(kArchiveNameGlobals[k]);
        u8* fmtStr =
            botw::abi::call<u8*>(kFnFormatSafeString1024, formatBuf.ptr()->data(),
                                 botw::guest_to_host<const u8>(kArchiveFmtAddr), namePtr, extPtr);
        u8* loaderVtbl = readGuestPtr(resLoader);
        u8* binData =
            botw::abi::call<u8*>(readU32(offsetPtr(loaderVtbl, 0x34)), resLoader, fmtStr, 0u);
        if (binData != nullptr) {
            u8* archive = botw::abi::call<u8*>(kFnHeapAlloc, 96u, heap, 4u);
            if (archive != nullptr)
                archive = botw::abi::call<u8*>(kFnCtorShaderArchive, archive);
            writeGuestPtr(offsetPtr(self, 0x4a30 + static_cast<s32>(k * 4u)), archive);
            (*archiveInitPair)[0] = botw::host_to_guest(binData);
            (*archiveInitPair)[1] = 0u;
            botw::abi::call<void>(kFnInitShaderArchive, archive, &(*archiveInitPair)[0],
                                  &(*archiveInitPair)[1], archiveFlags, heap);
        }
    }

    std::array<u8*, 4> archives = {
        readGuestPtr(offsetPtr(self, 0x4a30)),
        readGuestPtr(offsetPtr(self, 0x4a34)),
        readGuestPtr(offsetPtr(self, 0x4a38)),
        readGuestPtr(offsetPtr(self, 0x4a3c)),
    };

    for (u32 i = 0u; i < 55u; ++i)
        writeU32(offsetPtr(self, 0x238 + static_cast<s32>(i * 4u)), 0u);

    botw::GuestLocal<std::array<botw::be<u32>, 2>> nameStr;

    for (u32 i = 0u; i < 55u; ++i) {
        const u32 archiveIdx = readGlobalU32(kProgramTableAddr + i * 8u);
        u8* archive = archives[archiveIdx];
        if (archive == nullptr ||
            (readU32(offsetPtr(archive, 0x14)) == 0u && readU32(offsetPtr(archive, 0x18)) == 0u)) {
            continue;
        }

        (*nameStr)[0] = readGlobalU32(kProgramTableAddr + i * 8u + 4u);
        (*nameStr)[1] = kSafeStringVtableAddr;
        const u32 progIdx = botw::abi::call<u32>(kFnFindShaderProgramIdx, archive, nameStr.ptr());

        u8* prog = nullptr;
        if (progIdx < readU32(offsetPtr(archive, 0x1c))) {
            prog = offsetPtr(readGuestPtr(offsetPtr(archive, 0x20)),
                             static_cast<s32>(progIdx * 0xacu));
        }

        const ShaderProgramSpec& spec = kProgramSpecs[kProgramSpecIndex[i]];
        if (spec.uboCount != 0u)
            botw::abi::call<void>(kFnAllocUniformBlocks, prog, static_cast<u32>(spec.uboCount),
                                  heap);
        if (spec.uvarCount != 0u)
            botw::abi::call<void>(kFnAllocUniformVars, prog, static_cast<u32>(spec.uvarCount),
                                  heap);
        if (spec.samplerCount != 0u)
            botw::abi::call<void>(kFnAllocSamplers, prog, static_cast<u32>(spec.samplerCount),
                                  heap);

        for (u32 b = 0u; b < static_cast<u32>(spec.bindCount); ++b) {
            const ShaderBindEntry& entry = kShaderBindings[static_cast<u32>(spec.bindOffset) + b];
            (*nameStr)[0] = entry.nameAddr;
            (*nameStr)[1] = kSafeStringVtableAddr;
            u32 bindFn = kFnSetSamplerName;
            if (entry.kind == BindKind::UniformBlock)
                bindFn = kFnSetUniformBlockName;
            else if (entry.kind == BindKind::UniformVar)
                bindFn = kFnSetUniformVarName;
            botw::abi::call<void>(bindFn, prog, static_cast<u32>(entry.slot), nameStr.ptr());
        }

        writeGuestPtr(offsetPtr(self, 0x238 + static_cast<s32>(i * 4u)), prog);
    }

    for (u32 k = 0u; k < 4u; ++k) {
        u8* archive = archives[k];
        if (archive != nullptr &&
            (readU32(offsetPtr(archive, 0x14)) != 0u || readU32(offsetPtr(archive, 0x18)) != 0u)) {
            botw::abi::call<u32>(kFnFinalizeShaderArchive, archive);
        }
    }
#else
    (void)self;
    (void)heap;
    (void)loadFlags;
#endif
}

BOTW_EXPORT(0x036e22c8, &loadTerrainShaderPrograms);

} // namespace ksys
