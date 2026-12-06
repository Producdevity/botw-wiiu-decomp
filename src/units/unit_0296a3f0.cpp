#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02969e54(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" int fn_02969ea8(void* object) {
    *(unsigned char*)((char*)object + 60) = 0;
    return 1;
}

extern "C" bool fn_0296a618(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0296a624(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0296a630(void* p) { return false; }

extern "C" bool fn_0296a638(void* p) { return false; }

extern "C" bool fn_0296a640(void* p) { return true; }

extern "C" bool fn_0296a648(void* p) { return false; }

extern "C" bool fn_0296a650(void* p) { return false; }

extern "C" bool fn_0296a658(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0296a670(const void* object) {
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

extern "C" void* fn_0296a678(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0296a698(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0296a6a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1e0, data_1048e1e4, data_1016fe6c, Token,
                            data_10485ed8, data_10486e88, data_1016fe5c, Token, data_10485ed0,
                            data_10486d38, data_1016fe4c);

extern "C" bool fn_0296a6ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
