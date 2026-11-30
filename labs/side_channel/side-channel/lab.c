#include "lab.h"

#include <string.h>     // for memset
#include <stdio.h>      // for printf
#include <stdlib.h>     // for qsort

/*int compare_ints(const void *a, const void *b) {
    int arg1 = *(const int *)a;
    int arg2 = *(const int *)b;
    return (arg1 > arg2) - (arg1 < arg2); // Safe comparison without overflow
}*/

int compare_ints(const void *a, const void *b) {
    int arg1 = *(const int *)a;
    int arg2 = *(const int *)b;

    if(arg1 > arg2) {
        return 1;
    }
    else if (arg1 < arg2) {
        return -1;
    }
    return 0;
}

/* When complete, this function should fill in "buffer"
 * with a length-character \0-termianted string such that
 * check_passphrase(buffer) is true.
 *
 * The implementation we supplied tries the guesses of
 * 'a', 'b', and 'c' and prints out how long it takes
 * to check each of them.
 *
 * To do so, your implementation should rely on timing
 * how long check_passphrase takes, most likely by using
 * "measure_once" wrapper function.
 *
 * (Your implementation may not examine the memory in which
 *  the passphrase is stored in another way.)
 */
void find_passphrase(char *buffer, int length) {
    memset(buffer, 0, length);
    char chars_to_test[26] = "abcdefghijklmnopqrstuvwxyz";
    int times[26];
    int result;
    int median_buffer[9];

    //run until password found
    while(1) {
        // a chooses which character of the password to iterate
        // previous characters are locked in on each cycle of the a loop
        for(int a = 0; a < length; a += 1) {
            //test the password, iterating the last letter
            for(int i = 0; i < 26; i += 1) {
                buffer[a] = chars_to_test[i];

                //measure 9x then take the median
                for (int j = 0; j < 9; j += 1) {
                    median_buffer[j] = measure_once(&result, buffer, check_passphrase);
                }

                if(result == 1) {
                    return;
                }

                qsort(median_buffer, 9, sizeof(int), compare_ints);

                times[i] = median_buffer[4];
            }

            int max_val = 0;
            int max_index = -1;
            for(int i = 0; i < 26; i += 1) {
                if(times[i] > max_val)  {
                    max_val = times[i];
                    max_index = i;
                } 
            }
            buffer[a] = chars_to_test[max_index];
        }
    }
}
