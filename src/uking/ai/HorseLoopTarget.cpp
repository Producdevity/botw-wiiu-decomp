#include "botw/ksys/act/Actor.h"
#include "botw/uking/ai/HorseLoopTarget.h"

using uking::ai::HorseLoopTarget;

extern "C" const int* fn_0313834c(void* handle);

extern "C" int fn_03894e68(HorseLoopTarget* ai) {
    void* handle = ai->mActor->mHandle_4fc;
    if (handle && fn_0313834c(handle))
        return *fn_0313834c(handle);
    return 0;
}
