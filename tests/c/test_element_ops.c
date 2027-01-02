#include <stddef.h>
#include <lllibx/lllibx.h>

#include <stdio.h>
#include <stdlib.h>


typedef struct {
    size_t copy_calls;
    size_t destroy_calls;
    size_t compare_calls;
} CallbackCounts;

static llx_status copy_int(void *destination, const void *source, void *context) {
    if (destination == NULL || source == NULL) {
        return LLX_INVALID_ARGUMENT;
    }

    *(int *)destination = *(const int *)source;

    if (context != NULL) {
        ((CallbackCounts *)context)->copy_calls++;
    }

    return LLX_OK;
}

static void destroy_int(void *data, void *context) {
    (void)data;
    if (context != NULL) {
        ((CallbackCounts *)context)->destroy_calls++;
    }
}

static int compare_int(const void *lhs, const void *rhs, void *context) {
    const int val1 = *(const int *)lhs;
    const int val2 = *(const int *)rhs;

    if (context != NULL) {
        ((CallbackCounts *)context)->compare_calls++;
    }
    
    if (val1 < val2) {
        return -1;
    } else if (val1 > val2) {
        return 1;
    } else {
        return 0;
    }
}


int main(void) {
    CallbackCounts counts = {0};

    llx_element_ops ops = {
        .element_size = sizeof(int),
        .copy = copy_int,
        .destroy = destroy_int,
        .compare = compare_int,
        .context = &counts
    };

    // ========================================
    // COPY CALLBACK
    // ========================================

    int source = 42;
    int destination = 0;

    llx_status status = ops.copy(&destination, &source, ops.context);

    if (status != LLX_OK || destination != 42) {
        fprintf(stderr, "Copy callback test failed.\n");
        return EXIT_FAILURE;
    }

    destination = 100;

    if (source != 42) {
        fprintf(stderr, "Copy independence test failed.\n");
        return EXIT_FAILURE;
    }

    printf("Copy callback: PASSED\n");
    printf("Copy independence: PASSED\n");

    // ========================================
    // COMPARISON CALLBACK
    // ========================================

    int first = 10;
    int second = 20;
    int third = 30;

    int result = ops.compare(&first, &second, ops.context);

    if (result != -1) {
        fprintf(stderr, "Less than comparison failed.\n");
        return EXIT_FAILURE;
    }

    int result2 = ops.compare(&second, &second, ops.context);

    if (result2 != 0) {
        fprintf(stderr, "Equality comparison failed.\n");
        return EXIT_FAILURE;
    }

    int result3 = ops.compare(&third, &second, ops.context);

    if (result3 != 1) {
        fprintf(stderr, "Greater than comparison failed.\n");
        return EXIT_FAILURE;
    }

    printf("Comparison callback: PASSED\n");

    // ========================================
    // DESTROY CALLBACK
    // ========================================

    ops.destroy(&destination, ops.context);

    // ========================================
    // CONTEXT VERIFICATION
    // ========================================

    if (counts.copy_calls != 1 ||
        counts.compare_calls != 3 ||
        counts.destroy_calls != 1) {
        fprintf(stderr, "Callback counter verification failed.\n");
        return EXIT_FAILURE;
    }

    printf("Destroy callback: PASSED\n");

    printf("\nCallback counters:\n");
    printf("Copy calls: %zu\n", counts.copy_calls);
    printf("Compare calls: %zu\n", counts.compare_calls);
    printf("Destroy calls: %zu\n", counts.destroy_calls);

    printf("\nCallback invocation tests: PASSED\n");

    return EXIT_SUCCESS;
}
