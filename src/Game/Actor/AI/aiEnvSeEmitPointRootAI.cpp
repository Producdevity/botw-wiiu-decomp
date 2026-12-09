#include "Game/Actor/AI/aiEnvSeEmitPointRootAI.h"

namespace uking::ai {

void EnvSeEmitPointRootAI::leave_() { botw::abi::call<void>(0x0350ef90u, this); }

BOTW_EXPORT(0x0350ecb0, (&constructAiZero<EnvSeEmitPointRootAI, kAiCtor, 0x102d40d8u>));
BOTW_EXPORT(0x0350f1f8, &EnvSeEmitPointRootAI::leave_);

} // namespace uking::ai
