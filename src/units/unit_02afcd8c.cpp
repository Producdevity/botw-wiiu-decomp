extern "C" bool fn_02afca48(void* p) { return true; }

namespace {
struct State {
    unsigned char unknown_0[2028];
    int value;
};
} // namespace

extern "C" void* fn_02af8fd8(void* context);

extern "C" int fn_02afcb80(void* context) {
    const State* state = static_cast<const State*>(fn_02af8fd8(context));
    int value = 0;
    if (state)
        value = state->value;
    return value;
}
