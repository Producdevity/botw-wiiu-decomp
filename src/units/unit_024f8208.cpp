#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02598758(void* object, unsigned flags);

extern "C" void fn_024f7fc4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02598758, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100cf74c[];

extern "C" unsigned char data_100cf75c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025989a4(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct AssassinCallSelect {
    unsigned char unknown_0[32];
    SafeString strings[2];
};

extern "C" void fn_024f8028(AssassinCallSelect* self) {
    SafeString key;
    fn_025989a4(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100cf74c;
    if (true) {
        fn_030e9aa8(self, &self->strings[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100cf75c;
    }
    fn_030e9aa8(self, &self->strings[1], &key);
}

extern "C" bool fn_024f8920(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024f892c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024f8938(void* p) { return false; }

extern "C" bool fn_024f8940(void* p) { return false; }

extern "C" bool fn_024f8948(void* p) { return true; }

extern "C" bool fn_024f8950(void* p) { return false; }

extern "C" bool fn_024f8958(void* p) { return false; }

extern "C" bool fn_024f8960(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024f8978(const void* object) {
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

extern "C" void* fn_024f8980(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024f89a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024f89a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b468, data_1048b46c, data_100cf550, Pointer,
                            data_1048b460, data_1048b464, data_100cf540, Pointer, data_10485ed8,
                            data_10486e88, data_100cf530, Pointer, data_10485ed0, data_10486d38,
                            data_100cf520);

extern "C" bool fn_024f89b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
