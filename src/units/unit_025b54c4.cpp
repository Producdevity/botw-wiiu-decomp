#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025b513c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025b5190(void* p) { return true; }

extern "C" unsigned char data_100ebd38[];

extern "C" unsigned char data_100ebd44[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_025b5450(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ebd38;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ebd44;
    }
    fn_030e9be0(self, (char*)self + 36, &key);
}

extern "C" unsigned data_104d3d94;

extern "C" float data_104d3d98;

extern "C" float data_104d3d9c;

extern "C" unsigned data_104d3da0;

extern "C" const float data_100ebd54;

extern "C" const float data_100ebd58;

extern "C" void fn_025b54c4() {
    data_104d3d94 = 0;
    data_104d3d98 = data_100ebd54;
    data_104d3d9c = data_100ebd58;
    data_104d3da0 = 0x8004efu;
}

extern "C" bool fn_025b5504(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025b5510(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025b551c(void* p) { return false; }

extern "C" bool fn_025b5524(void* p) { return false; }

extern "C" bool fn_025b552c(void* p) { return true; }

extern "C" bool fn_025b5534(void* p) { return false; }

extern "C" bool fn_025b553c(void* p) { return false; }

extern "C" bool fn_025b5544(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025b555c(const void* object) {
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

extern "C" void* fn_025b5564(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025b5584(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b558c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd08, data_1048bd0c, data_100ebd18, Token,
                            data_10485ed8, data_10486e88, data_100ebd08, Token, data_10485ed0,
                            data_10486d38, data_100ebcf8);

extern "C" bool fn_025b5598(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
