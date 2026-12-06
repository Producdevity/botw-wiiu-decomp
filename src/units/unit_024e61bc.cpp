#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02550514(void* object, unsigned flags);

extern "C" void fn_024e5b4c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02550514, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104cc724;

extern "C" float data_104cc728;

extern "C" float data_104cc72c;

extern "C" unsigned data_104cc730;

extern "C" const float data_100ccbdc;

extern "C" const float data_100ccbe0;

extern "C" void fn_024e61bc() {
    data_104cc724 = 0;
    data_104cc728 = data_100ccbdc;
    data_104cc72c = data_100ccbe0;
    data_104cc730 = 0x8004efu;
}

extern "C" bool fn_024e61fc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024e6240(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_024e6390(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024e639c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024e63a8(void* p) { return false; }

extern "C" bool fn_024e63b0(void* p) { return false; }

extern "C" bool fn_024e63b8(void* p) { return true; }

extern "C" bool fn_024e63c0(void* p) { return false; }

extern "C" bool fn_024e63c8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024e68b0(const void* object) {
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

extern "C" void* fn_024e68b8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024e68d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e68e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_024e68ec(void* p) { return (char*)p + 40; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b3c0, data_1048b3c4, data_100ccb5c, Pointer,
                            data_1048b3b8, data_1048b3bc, data_100ccb4c, Pointer, data_10485ed8,
                            data_10486e88, data_100ccb3c, Pointer, data_10485ed0, data_10486d38,
                            data_100ccb2c);

extern "C" bool fn_024e68f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
