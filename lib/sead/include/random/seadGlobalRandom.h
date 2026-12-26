// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "heap/seadDisposer.h"
#include "random/seadRandom.h"

namespace sead {

class GlobalRandom : public Random {
  public:
    // Clears the instance when the heap that contains it is destroyed.
    class SingletonDisposer : public IDisposer {
      public:
        explicit SingletonDisposer(Heap* heap);
        ~SingletonDisposer();
    };
    BOTW_CHECK_SIZE(SingletonDisposer, 0x10);

    static GlobalRandom* instance();
    static GlobalRandom* createInstance(Heap* heap);

  private:
    // createInstance constructs the disposer, not the constructor.
    alignas(SingletonDisposer) u8 mSingletonDisposerBuf[sizeof(SingletonDisposer)];
};
BOTW_CHECK_SIZE(GlobalRandom, 0x20);

} // namespace sead
