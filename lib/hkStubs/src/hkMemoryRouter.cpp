// Verified against Wii U v208.
#include "hkMemory.h"

#include <new>

namespace hk {

void* allocateObject(s32 bytes) {
#if BOTW_GUEST_LAYOUT
    return (*threadRouter())->heap->blockAlloc(bytes);
#else
    return ::operator new(static_cast<std::size_t>(bytes), std::nothrow);
#endif
}

gptr<const char>* finishString(gptr<const char>* self, const be<u32>*) {
    if (self)
        return self;
    return static_cast<gptr<const char>*>(allocateObject(sizeof(gptr<const char>)));
}

} // namespace hk

BOTW_EXPORT(0x03f922f0, &hk::allocateObject);
BOTW_EXPORT(0x03f9c1c4, &hk::finishString);
