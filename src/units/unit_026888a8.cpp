#include "botw/safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10109614[];

extern "C" unsigned char data_10109624[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_026887cc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10109614;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10109624;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" int fn_02b333e8(void*);

extern "C" void fn_030ea2cc(void*);

namespace {
struct Object {
    char unknown_0[44];
    char member[1];
    char unknown_2d[0x33];
    unsigned char flag_60;
};
} // namespace

extern "C" int fn_02688840(void* object) {
    if (fn_02b333e8(((Object*)object)->member) != 0 && ((Object*)object)->flag_60 != 0) {
        fn_030ea2cc(object);
        return 1;
    }
    return 0;
}

extern "C" bool fn_0268891c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02688928(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02688934(void* p) { return false; }

extern "C" bool fn_0268893c(void* p) { return false; }

extern "C" bool fn_02688944(void* p) { return true; }

extern "C" bool fn_0268894c(void* p) { return false; }

extern "C" bool fn_02688954(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0268896c(const void* object) {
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

extern "C" void* fn_02688974(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02688994(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0268899c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_026889ac(void* p) { return (char*)p + 16; }

extern "C" void fn_026889b4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c498, data_1048c494, data_10109590, Token,
                            data_10485ed8, data_10486e88, data_10109580, Token, data_10485ed0,
                            data_10486d38, data_10109570);

extern "C" bool fn_026889c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
