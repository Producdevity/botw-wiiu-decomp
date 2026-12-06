namespace {
struct OutputView {
    unsigned char unknown_0[32];
    unsigned field_20;
    unsigned field_24;
    unsigned char unknown_28[4];
    unsigned char field_2c;
};
} // namespace

extern "C" void fn_03ef7e58(OutputView* output) {
    output->field_24 = 0xffffffffu;
    output->field_20 = 0u;
    output->field_2c = 5u;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03ef9e08(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03efa138(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03efa248(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03efb430(const unsigned* value) { return *value; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03efb4dc(const unsigned* value) { return *value; }

extern "C" void* fn_03efb588(void* p, int i) { return *(char**)((char*)p + 0) + i * 12; }

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_03efb7e0(const unsigned* value) { return *value; }

extern "C" unsigned fn_03efb7e8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" int fn_03efb86c(int left, int right) { return right < left ? right : left; }
