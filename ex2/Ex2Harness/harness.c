/* * INPUT FORMAT:
 * The fuzzer provides a stream of bytes.
 * [1-byte OpCode] [Data]
 * 0x00: treetable_add. Data: 4-byte key, 4-byte value. 
 * 0x01: treetable_get. Data: 4-byte key.
 * 0x02: treetable_get_first_key.
 * 0x03: treetable_get_greater_than. Data: 4-byte key.
 */
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <assert.h>
#include "treetable.h"

int main() {
    while (__AFL_LOOP(1000)) {
        TreeTable *t = NULL;
        if (treetable_new(&t) != CC_OK) continue;

        uint8_t buf[1024];
        ssize_t size = read(0, buf, sizeof(buf));
        int pos = 0;

        while (pos < size) {
            uint8_t opcode = buf[pos++] % 4;
            void *out;

            if (opcode == 0 && pos + 8 <= size) {
                int *k = malloc(sizeof(int));
                int *v = malloc(sizeof(int));
                *k = *(int*)(buf + pos);
                *v = *(int*)(buf + pos + 4);
                treetable_add(t, k, v);
                pos += 8;
                assert(balanced(t) && sorted(t)); 
            } 
            
        }
        treetable_destroy(t); 
    }
    return 0;
}