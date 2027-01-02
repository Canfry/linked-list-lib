#include <lllibx/lllibx.h>
#include <stdlib.h>


static void *llx_default_allocate(size_t size, void *context) {
    (void)context;

    if (size == 0) {
        return NULL;
    }

    return malloc(size);
}

static void llx_default_deallocate(void *pointer, void *context) {
    (void)context;

    free(pointer);
}

llx_allocator llx_allocator_default(void) {
    llx_allocator allocator;

    allocator.allocate = llx_default_allocate;
    allocator.deallocate = llx_default_deallocate;
    allocator.context = NULL;

    return allocator;
}
