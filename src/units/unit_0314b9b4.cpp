#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/proc_accessor.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_030eb700(unsigned* context);

extern "C" const unsigned char data_102865b8[];

namespace {
struct Source {
    const void* first;
    unsigned second;
};
typedef char SourceSize[sizeof(Source) == 8 ? 1 : -1];

struct PairCopyRecord {
    const void* first;
    unsigned slot;
    unsigned second;
    const void* vtable;
};
typedef char StorageSize[sizeof(PairCopyRecord) == 16 ? 1 : -1];
} // namespace

extern "C" void* fn_0314b124(void* storage, const void* source) {
    if (!storage)
        storage = fn_0308e578(sizeof(PairCopyRecord));
    if (storage) {
        static_cast<PairCopyRecord*>(storage)->vtable = data_102865b8;
        static_cast<PairCopyRecord*>(storage)->first = static_cast<const Source*>(source)->first;
        fn_030eb700(&static_cast<PairCopyRecord*>(storage)->slot);
        static_cast<PairCopyRecord*>(storage)->second = static_cast<const Source*>(source)->second;
    }
    return storage;
}

extern "C" int fn_0314b7f0() { return 1; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0314c160(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0314c234(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0314c454(ProcAccessor* accessor);

extern "C" void fn_0314c5d0(ProcAccessor* accessor, unsigned flags) {
    if (accessor) {
        fn_0314c454(accessor);
        if (flags & 1)
            fn_0308e6d0(accessor);
    }
}

extern "C" int fn_0314c620(const unsigned* a, const unsigned* b) {
    if (*a < *b)
        return -1;
    return *a > *b;
}
