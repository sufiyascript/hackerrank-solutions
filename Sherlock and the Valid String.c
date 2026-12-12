#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* isValid(char* s) {
    int count[26] = {0};
    for (int i = 0; s[i] != '\0'; i++) {
        count[s[i] - 'a']++;
    }

    // Collect frequencies of characters that appear at least once
    int freqs[26];
    int n = 0;
    for (int i = 0; i < 26; i++) {
        if (count[i] > 0) {
            freqs[n++] = count[i];
        }
    }

    if (n <= 1) {
        return "YES";
    }

    // Sort frequencies in ascending order
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (freqs[j] < freqs[i]) {
                int tmp = freqs[i];
                freqs[i] = freqs[j];
                freqs[j] = tmp;
            }
        }
    }

    int min_f = freqs[0];
    int max_f = freqs[n - 1];

    // All frequencies are equal
    if (min_f == max_f) {
        return "YES";
    }

    // Count how many characters have min_f and how many have max_f
    int min_cnt = 0;
    int max_cnt = 0;
    for (int i = 0; i < n; i++) {
        if (freqs[i] == min_f) min_cnt++;
        if (freqs[i] == max_f) max_cnt++;
    }

    // Only one character appears once (removing it removes the char) and all others match
    if (min_f == 1 && min_cnt == 1 && freqs[1] == max_f) {
        return "YES";
    }

    // One character is 1 above the common frequency, and all others equal min_f
    if (max_f - min_f == 1 && max_cnt == 1 && freqs[n - 2] == min_f) {
        return "YES";
    }

    return "NO";
}
