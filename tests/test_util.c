#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "../src/util.h"

static void test_random_hex(void)
{
    char buf[33];
    assert(random_hex(buf, 32) == 0);
    assert(strlen(buf) == 32);
    for (size_t i = 0; i < 32; i++) {
        assert((buf[i] >= '0' && buf[i] <= '9') ||
               (buf[i] >= 'a' && buf[i] <= 'f'));
    }
}

static void test_random_guid_shape(void)
{
    char buf[40];
    assert(random_guid(buf, sizeof(buf)) == 0);
    assert(strlen(buf) == 38);
    assert(buf[0] == '{' && buf[37] == '}');
    assert(buf[9] == '-' && buf[14] == '-' && buf[19] == '-' && buf[24] == '-');
    assert(buf[15] == '4');            /* version 4 */
    assert(strchr("89ab", buf[20]) != NULL); /* variant */
}

static void test_volume_serial_nonzero(void)
{
    for (int i = 0; i < 1000; i++) {
        assert(random_volume_serial() != 0);
    }
}

int main(void)
{
    test_random_hex();
    test_random_guid_shape();
    test_volume_serial_nonzero();
    printf("all tests passed\n");
    return 0;
}
