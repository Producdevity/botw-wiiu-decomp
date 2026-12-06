#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024da398(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024da3ec(void* p) { return true; }

extern "C" void fn_024da44c(void*) {}

extern "C" void fn_024da450() {}

extern "C" bool fn_024db29c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024db2a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024db2b4(void* p) { return false; }

extern "C" bool fn_024db2bc(void* p) { return false; }

extern "C" bool fn_024db2c4(void* p) { return true; }

extern "C" bool fn_024db2cc(void* p) { return false; }

extern "C" bool fn_024db2d4(void* p) { return false; }

extern "C" bool fn_024db2dc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024db2f4(const void* object) {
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

extern "C" void* fn_024db2fc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024db31c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024db324(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b2a0, data_1048b29c, data_100caba0, Token,
                            data_10485ed8, data_10486e88, data_100cab90, Token, data_10485ed0,
                            data_10486d38, data_100cab80);

extern "C" bool fn_024db330(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
