#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02aa48d4(void* p) { return false; }

extern "C" bool fn_02aa48dc(void* p) { return false; }

extern "C" bool fn_02aa48e4(void* p) { return true; }

extern "C" bool fn_02aa48ec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02aa48f8(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02aa49ac(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_0314b24c(void*, void*, void*);

extern "C" unsigned char data_101a0620[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02aa4c14(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101a0620;
    }
    fn_0314b24c(self, (char*)self + 16, &key);
}
