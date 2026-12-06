#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0315aeb8(void* object) { return (*(unsigned short*)((char*)object + 16)) == 0; }

extern "C" void fn_030ffc20(void*, void*, void*);

extern "C" int fn_0315bea4(void*, void*);

namespace {
struct Object {
    char unknown_0[0xA4];
    char field_a4;
};
} // namespace

extern "C" void fn_0315bf3c(void* object, void* context) {
    fn_030ffc20(context, (void*)fn_0315bea4(object, context), &((Object*)object)->field_a4);
}

extern "C" void fn_030ffc88(void*, void*, void*);

extern "C" void fn_0315bf84(void* object, void* context) {
    fn_030ffc88(context, (void*)fn_0315bea4(object, context), &((Object*)object)->field_a4);
}

extern "C" bool fn_0315d570(void* p) { return false; }

extern "C" void fn_0315e014(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0315e03c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0315e048(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0315e054(void* p) { return false; }

extern "C" bool fn_0315e05c(void* p) { return false; }

extern "C" bool fn_0315e064(void* p) { return true; }

extern "C" bool fn_0315e070(void* p) { return false; }

extern "C" bool fn_0315e078(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0315e090(const void* object) {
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

extern "C" void* fn_0315e098(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0315e0b8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485ee4, data_10492520, data_10288240, Token,
                            data_10485ed8, data_10486e88, data_10288230, Token, data_10485ed0,
                            data_10486d38, data_10288210);

extern "C" bool fn_0315e0cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_0315e188(const unsigned char*) { return true; }

extern "C" unsigned char data_10288205[];

extern "C" void* fn_0315e190() { return data_10288205; }
