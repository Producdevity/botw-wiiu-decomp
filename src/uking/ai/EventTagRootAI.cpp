#include "botw/uking/ai/EventTagRootAI.h"

using uking::ai::EventTagRootAI;

extern "C" int fn_0339a0d0(void* actor);

extern "C" void fn_03271c88(EventTagRootAI* ai) { ai->mFlag_48 = fn_0339a0d0(ai->mActor); }
