#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02938210(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02938264(void* p) { return true; }

extern "C" bool fn_0293aa10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0293aa1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0293aa28(void* p) { return false; }

extern "C" bool fn_0293aa30(void* p) { return false; }

extern "C" bool fn_0293aa38(void* p) { return true; }

extern "C" bool fn_0293aa40(void* p) { return false; }

extern "C" bool fn_0293aa48(void* p) { return false; }

extern "C" bool fn_0293aa50(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0293aa68(const void* object) {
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

extern "C" void* fn_0293aa70(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0293aa90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0293aa98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e09c, data_1048e098, data_1016b0b0, Token,
                            data_10485ed8, data_10486e88, data_1016b0a0, Token, data_10485ed0,
                            data_10486d38, data_1016b090);

extern "C" bool fn_0293aaa4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
