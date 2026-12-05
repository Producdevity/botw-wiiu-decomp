#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_022ce36c(void* object, unsigned flags);

extern "C" void fn_023bda00(void* object, unsigned flags) {
    teardown::destroy<fn_022ce36c, 0, 0>(object, flags);
}

extern "C" bool fn_023be2d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023be2dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023be2e8(void* p) { return false; }

extern "C" bool fn_023be2f0(void* p) { return false; }

extern "C" bool fn_023be2f8(void* p) { return true; }

extern "C" bool fn_023be300(void* p) { return false; }

extern "C" bool fn_023be308(void* p) { return false; }

extern "C" bool fn_023be310(void* p) { return true; }

extern "C" void* fn_023be31c(void*, void*) { return 0; }

extern "C" int fn_023be324(const void*) { return 0; }

extern "C" bool fn_023be32c(void* p) { return true; }

extern "C" void* fn_023be334(const void*) { return 0; }

extern "C" bool fn_023be33c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023be350(void*) {}

extern "C" void* fn_023be354(const void*, unsigned int) { return 0; }

extern "C" bool fn_023be35c(void*, const void*) { return true; }

extern "C" bool fn_023be364(void* p) { return *(int*)((char*)p + 140) == 1; }
