#include "botw/runtime_type_chain.h"

namespace {
struct VTable {
    char unknown_0[0x4C];
    void (*method_4c)(void*);
};

struct Object {
    char unknown_0[0xC];
    VTable* vtable;
};
} // namespace

extern "C" int fn_02534224(void* object) {
    Object* self = (Object*)object;
    self->vtable->method_4c(object);
    return 1;
}

extern "C" void fn_02534b38(int a0) {}

extern "C" bool fn_0253607c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02536088(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02536094(void* p) { return false; }

extern "C" bool fn_0253609c(void* p) { return false; }

extern "C" bool fn_025360a4(void* p) { return true; }

extern "C" bool fn_025360ac(void* p) { return false; }

extern "C" bool fn_025360b4(void* p) { return false; }

extern "C" bool fn_025360bc(void* p) { return true; }

extern "C" unsigned fn_025360d4(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_025360dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025360fc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b5c8, data_1048b5cc, data_100d8104, Token,
                            data_10485ed8, data_10486e88, data_100d808c, Token, data_10485ed0,
                            data_10486d38, data_100d807c);

extern "C" bool fn_02536110(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
