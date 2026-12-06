#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026dc51c(void* object, unsigned flags);

extern "C" void fn_026dc454(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_026dc51c, 0, 0>(object, release_flags);
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026dc51c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026dc570(void* p) { return true; }

extern "C" unsigned char data_1011566c[];

extern "C" unsigned char data_10115680[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_026dc8d8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011566c;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10115680;
    }
    fn_030e9ff4(self, (char*)self + 36, &key);
}

extern "C" bool fn_026dc9c0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026dc9cc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026dc9d8(void*) { return false; }

extern "C" bool fn_026dc9e0(void*) { return false; }

extern "C" bool fn_026dc9e8(void* p) { return true; }

extern "C" bool fn_026dc9f0(void* p) { return false; }

extern "C" bool fn_026dc9f8(void* p) { return false; }

extern "C" bool fn_026dca00(void*) { return true; }

extern "C" void fn_026dca08(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026dca18(const void* object) {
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

extern "C" void* fn_026dca20(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026dca40(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026dca48(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b214, data_1048b218, data_1011563c, Token,
                            data_10485ed8, data_10486e88, data_1011562c, Token, data_10485ed0,
                            data_10486d38, data_1011561c);

extern "C" bool fn_026dca54(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
