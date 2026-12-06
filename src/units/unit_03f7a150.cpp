// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03f787e0(const unsigned* value) { return *value; }

extern "C" unsigned fn_03f78854(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_03f7885c(void* p) { return *(unsigned*)((char*)p + 4); }

namespace {
struct Node {
    unsigned unknown_0;
    const Node* next;
    unsigned unknown_8;
    int value;
};
} // namespace

extern "C" int fn_03f788f4(const void* context) {
    const Node* node = static_cast<const Node*>(context);
    unsigned total = static_cast<unsigned>(node->value);
    for (node = node->next; node; node = node->next)
        total += static_cast<unsigned>(node->value);
    return static_cast<int>(total);
}

extern "C" unsigned fn_03f7891c(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" void* fn_03f78bf8(void* p, int i) { return *(char**)((char*)p + 24) + i * 24; }

extern "C" unsigned fn_03f78c08(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" unsigned fn_03f78c10(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" void fn_03f78c18(void* p, unsigned v) { *(unsigned*)((char*)p + 8) = v; }

extern "C" short fn_03f79c34(void* p) { return *(short*)((char*)p + 14); }

extern "C" unsigned fn_03f79c3c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_03f7a03c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" unsigned fn_03f7a044(void* p) { return *(unsigned*)((char*)p + 8); }

extern "C" unsigned char data_1047fd94[];

extern "C" void* fn_03f7a13c(int value) { return (char*)data_1047fd94 + (value * 12); }
