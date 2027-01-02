#include <lllibx/lllibx.h>

const char *llx_status_string(llx_status status) {
    switch (status) {
    case LLX_OK:
        return "Success";
    case LLX_INVALID_ARGUMENT:
        return "Invalid argument";
    case LLX_OUT_OF_MEMORY:
        return "Out of memory";
    case LLX_OUT_OF_RANGE:
        return "Index out of range";
    case LLX_EMPTY:
        return "List is empty";
    case LLX_NOT_FOUND:
        return "Value not found";
    case LLX_OVERFLOW:
        return "Overflow";
    case LLX_COPY_FAILED:
        return "Copy failed";
    default:
        return "Unknown status";
    }
}
