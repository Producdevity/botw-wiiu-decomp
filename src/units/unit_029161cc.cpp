#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02915e4c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02915ea0(void*, void*) { return true; }

extern "C" void fn_02915ea8(void*);

extern "C" void fn_02915ec4(void*);

extern "C" int fn_0339a0d0(void*);

extern "C" int fn_0339a0d8(void*);

extern "C" int fn_0339a0e0(void*);

extern "C" void fn_02915ee0(void** object_slot) {
    void* target = *object_slot;
    if ((fn_0339a0d8(target) != 0) || ((fn_0339a0e0(target) != 0) && (fn_0339a0d0(target) != 0))) {
        fn_02915ea8(object_slot);
        return;
    }
    fn_02915ec4(object_slot);
}

extern "C" void fn_02916188(void*) {}

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" unsigned char data_10163c44[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0291618c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10163c44;
    }
    fn_030ea03c(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104f0f38;

extern "C" float data_104f0f3c;

extern "C" float data_104f0f40;

extern "C" unsigned data_104f0f44;

extern "C" const float data_10163c50;

extern "C" const float data_10163c54;

extern "C" void fn_029161cc() {
    data_104f0f38 = 0;
    data_104f0f3c = data_10163c50;
    data_104f0f40 = data_10163c54;
    data_104f0f44 = 0x8004efu;
}

extern "C" bool fn_0291620c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02916218(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02916224(void*) { return false; }

extern "C" bool fn_0291622c(void*) { return false; }

extern "C" bool fn_02916234(void* p) { return true; }

extern "C" bool fn_0291623c(void* p) { return false; }

extern "C" bool fn_02916244(void* p) { return false; }

extern "C" bool fn_0291624c(void*) { return true; }

extern "C" void fn_02916254(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02916264(const void* object) {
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

extern "C" void* fn_0291626c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291628c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02916294(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ddc4, data_1048ddc8, data_10163bd0, Token,
                            data_10485ed8, data_10486e88, data_10163bc0, Token, data_10485ed0,
                            data_10486d38, data_10163bb0);

extern "C" bool fn_029162a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
