#include "botw/buffered_safe_string.h"
#include "botw/byaml_iter.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_034206e4(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03420820(void* storage) {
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

extern "C" bool fn_0396c904(const ByamlIter* iter, ByamlData* data, int index);

extern "C" void fn_0342101c(const ByamlIter* iter, ByamlData* data, int index) {
    fn_0396c904(iter, data, index);
}

struct ByamlIter;

extern "C" int fn_0396ce3c(const ByamlIter* iter);

extern "C" void fn_03421120(int value) { fn_0396ce3c((const ByamlIter*)value); }
