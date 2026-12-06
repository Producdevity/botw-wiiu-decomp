#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_024ec328(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_024ec3fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_028a2de4(void* object, unsigned flags);

extern "C" void fn_024ec4c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_028a2de4, 0, 0>(object, release_flags);
}

extern "C" void fn_024ec518(void* object);

extern "C" void fn_028a30d8(void* object, int flags);

extern "C" void fn_024ec6e4(void* object, int flags) {
    fn_024ec518(object);
    fn_028a30d8(object, flags);
}

extern "C" unsigned char data_100cda98[];

extern "C" unsigned char data_100cda8c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028a340c(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_024ec928(void* self) {
    SafeString key;
    if (true) {
        fn_028a340c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cda98;
        fn_030e9aa8(self, (char*)self + 64, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cda8c;
    }
    fn_030e9be0(self, (char*)self + 60, &key);
}

extern "C" void fn_024eca74(void* context);

extern "C" int fn_024ecb1c(void* context) {
    fn_024eca74(context);
    return true;
}

extern "C" bool fn_024ed4c0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_024ed634(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024ed640(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024ed64c(void* p) { return false; }

extern "C" bool fn_024ed654(void* p) { return false; }

extern "C" bool fn_024ed65c(void* p) { return true; }

extern "C" bool fn_024ed664(void* p) { return false; }

extern "C" bool fn_024ed66c(void* p) { return false; }

extern "C" bool fn_024ed674(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024ed7d8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_024ed7e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024ed800(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024ed808(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b41c, data_1048b418, data_100cda54, Pointer,
                            data_1048b414, data_1048b410, data_100cda44, Pointer, data_10485ed8,
                            data_10486e88, data_100cda34, Pointer, data_10485ed0, data_10486d38,
                            data_100cda24);

extern "C" bool fn_024ed814(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
