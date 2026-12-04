#include "native_data.h"
#include <stdlib.h>
#include <errno.h>
#include <string.h>

FILE *port_native_data_open(const char *filename)
{
    const char *override = getenv("AWDS_DATA");
    const char *roots[] = {"awds-data-v15/build/native", "build/native"};
    char path[1024];
    for (unsigned i = 0; i < sizeof(roots) / sizeof(*roots); ++i) {
        const char *root = override ? override : roots[i];
        int size = snprintf(path, sizeof(path), "%s/%s", root, filename);
        if (size > 0 && (size_t)size < sizeof(path)) {
            FILE *file = fopen(path, "rb");
            if (file) return file;
        }
        if (override) break;
    }
    fprintf(stderr, "Native data: could not open %s (AWDS_DATA=%s; tried %s): %s\n",
            filename, override ? override : "unset", override ? override : "awds-data-v15/build/native and build/native", strerror(errno));
    return NULL;
}

uint64_t port_native_checksum(const void *data, size_t bytes)
{
    const unsigned char *input = data;
    uint64_t checksum = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < bytes; ++i)
        checksum = (checksum ^ input[i]) * UINT64_C(1099511628211);
    return checksum;
}
