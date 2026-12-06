#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032da538(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

struct Prefix_032da688 {
    unsigned char unknown_0[40];
};
struct Range_032da688 {
    int first;
    int second;
    int begin;
    int end;
};
struct Opaque_032da688 : Prefix_032da688, Range_032da688 {
    unsigned char unknown_38[4];
};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_032da688(Opaque_032da688* object, unsigned flags) {
    if (object) {
        fn_0378da14(reinterpret_cast<unsigned char*>(object) + 56);
        Range_032da688& range = *object;
        if (&range) {
            object->first = -1;
            object->second = -1;
            object->begin = 0;
            object->end = 0;
        }
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_032da704(void* p) { return true; }

extern "C" unsigned char data_102aa788[];

extern "C" unsigned char data_102aa768[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_032db824(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102aa788;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102aa768;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" unsigned data_1054d48c;

extern "C" float data_1054d490;

extern "C" float data_1054d494;

extern "C" unsigned data_1054d498;

extern "C" const float data_102aa828;

extern "C" const float data_102aa82c;

extern "C" void fn_032dbf60() {
    data_1054d48c = 0;
    data_1054d490 = data_102aa828;
    data_1054d494 = data_102aa82c;
    data_1054d498 = 0x8004efu;
}

extern "C" bool fn_032dbfa0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_032dc114(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032dc120(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032dc12c(void* p) { return false; }

extern "C" bool fn_032dc134(void* p) { return false; }

extern "C" bool fn_032dc13c(void* p) { return true; }

extern "C" bool fn_032dc144(void* p) { return false; }

extern "C" bool fn_032dc14c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_032dc2b0(const void* object) {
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

extern "C" void* fn_032dc2b8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032dc2d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032dc2e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901d0, data_10492d88, data_102aa6c0, Token,
                            data_10485ed8, data_10486e88, data_102aa6b0, Token, data_10485ed0,
                            data_10486d38, data_102aa6a0);

extern "C" bool fn_032dc2ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
