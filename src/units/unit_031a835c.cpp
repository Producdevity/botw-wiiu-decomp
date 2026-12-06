#include "botw/runtime_type_chain.h"

extern "C" void fn_0308ed3c(void*);

extern "C" void fn_031a77c4(int value) { fn_0308ed3c((void*)(value + 388)); }

namespace {
struct Node {
    char unknown_0[8];
    Node* next;
};
struct ListHeadWalkTarget {
    char unknown_0[0x188];
    Node* head;
};
} // namespace

extern "C" void fn_031a77cc(void* object) {
    Node* node;

    node = static_cast<ListHeadWalkTarget*>(object)->head;
    if (node != 0) {
        do {
            fn_0308ed3c(node);
            node = node->next;
        } while (node != 0);
    }
}

namespace {
struct InferredObject {
    unsigned char unknown_0[356];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_031a78cc(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 5) & 0x1u);
}

extern "C" unsigned int fn_031a78d8(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 4) & 0x1u);
}

extern "C" void fn_031a7f98(void* p, unsigned v) { *(unsigned*)((char*)p + 364) = v; }

namespace {
struct State {
    unsigned char unknown_0[372];
    unsigned flags;
};
} // namespace

extern "C" void* fn_031a7bf0(void* context);

extern "C" void fn_031a79c8(void* context, unsigned flags);

extern "C" void fn_031a7fa0(void* context) {
    void* state = fn_031a7bf0(context);
    fn_031a79c8(state, static_cast<const State*>(state)->flags);
}

extern "C" void fn_031a7fc8(void* p, unsigned v) { *(unsigned*)((char*)p + 368) = v; }

extern "C" void fn_031a7fd0(InferredObject* object) {
    object->value = (static_cast<unsigned int>(object->value) & 0xfffffffeu);
}

extern "C" void fn_031a7fe0(InferredObject* object) {
    object->value = (static_cast<unsigned int>(object->value) & 0xfffffffdu);
}

extern "C" void fn_0308eee4(int, int);

extern "C" void fn_031a7ff0(int value, int index) { fn_0308eee4(value + 388, index + 388); }

extern "C" void fn_031a81a0(InferredObject* object) {
    object->value = (static_cast<unsigned int>(object->value) & 0xffffffdfu);
}

extern "C" bool fn_031a81b0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486418, data_1048b628, data_1028d4a0, Token,
                            data_10486218, data_1048b624, data_1028d490, Token, data_10486204,
                            data_1048b620, data_1028d480);

extern "C" bool fn_031a81cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
