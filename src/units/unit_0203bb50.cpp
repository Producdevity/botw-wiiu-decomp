#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

namespace {
struct Node {
    int value;
    int* data;
    int field_8;
    int field_c;
};
} // namespace

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_10007b54;

extern "C" void fn_0203ac0c(void* self, int value) {
    Node* node = (Node*)self;
    if (node != 0 || (node = (Node*)fn_0308e578(0x10)) != 0) {
        node->value = value;
        node->data = &data_10007b54;
        node->field_8 = 0;
        node->field_c = 0;
    }
}

extern "C" void fn_0333b26c(void* object, unsigned flags);

extern "C" void fn_0203bda4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0333b26c, 0, 0>(object, release_flags);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486b68, data_10486bac, data_100079b4, Token,
                            data_10486b60, data_10486b9c, data_1000798c, Token, data_104868a4,
                            data_10486b30, data_10007954);

extern "C" bool fn_0203be34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0203bef0(void* p) { return static_cast<char*>(p) + 40; }

extern "C" void* fn_0203bef8(void* p) { return static_cast<char*>(p) + 112; }
