#include <stdio.h>
#include <stdint.h>
#include <sys/stat.h>

extern long scan_file(const char *path, const uint8_t *sig, long siglen);
extern long scan_dir(const char *dir, const uint8_t *sig, long siglen);

#ifndef SIG_VARIANT
#define SIG_VARIANT 1
#endif

#if SIG_VARIANT == 1
static const uint8_t SIGNATURE[] = {0xCA, 0xFE, 0xBA, 0xBE, 0x00, 0x01};
#elif SIG_VARIANT == 2
static const uint8_t SIGNATURE[] = {0x4D, 0x5A, 0x90, 0x00, 0xDE, 0xC0, 0xDE};
#elif SIG_VARIANT == 3
static const uint8_t SIGNATURE[] = {0x13, 0x37, 0xC0, 0xDE, 0x13, 0x37};
#elif SIG_VARIANT == 4
static const uint8_t SIGNATURE[] = {0xBA, 0xAD, 0xF0, 0x0D, 0x56, 0x31, 0x52};
#elif SIG_VARIANT == 5
static const uint8_t SIGNATURE[] = {0x0B, 0xAD, 0xC0, 0xFF, 0xEE};
#elif SIG_VARIANT == 6
static const uint8_t SIGNATURE[] = {0xFE, 0xED, 0xFA, 0xCE, 0x47, 0x52, 0x50, 0x34};
#elif SIG_VARIANT == 7
static const uint8_t SIGNATURE[] = {0x55, 0x89, 0xE5, 0xEB, 0xFE, 0x90, 0x90};
#elif SIG_VARIANT == 8
static const uint8_t SIGNATURE[] = {0xAB, 0xAB, 0xAB, 0xAC};
#endif

void report_result(const char *path, long result)
{
    if (result >= 0)
        printf("[DETECTED] %s (offset 0x%lx)\n", path, result);
    else if (result == -1)
        printf("[clean]    %s\n", path);
    else
        printf("[error]    %s\n", path);
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file|directory>\n", argv[0]);
        return 1;
    }

    struct stat st;
    if (stat(argv[1], &st) != 0) {
        perror("stat");
        return 1;
    }

    long siglen = (long)sizeof(SIGNATURE);
    if (S_ISDIR(st.st_mode)) {
        long count = scan_dir(argv[1], SIGNATURE, siglen);
        if (count < 0) {
            fprintf(stderr, "Cannot scan directory\n");
            return 1;
        }
        printf("Infected files: %ld\n", count);
    } else {
        report_result(argv[1], scan_file(argv[1], SIGNATURE, siglen));
    }
    return 0;
}
