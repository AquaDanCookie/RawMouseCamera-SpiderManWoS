/*
 * Raw Mouse Camera patcher for Spider-Man: Web of Shadows, exe 1.1.77076.
 * Patches an unmodified exe (after writing a backup), unpatches a patched one,
 * and leaves any other exe alone: every byte it would change is compared first.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EXE_NAME "Spider-Man Web of Shadows.exe"

typedef struct { long off; int len; const unsigned char *orig, *patched; } Block;

static const unsigned char o0[] = {98,122};
static const unsigned char n0[] = {0,128};
static const unsigned char o1[] = {96};
static const unsigned char n1[] = {224};
static const unsigned char o2[] = {242,15,92,193};
static const unsigned char n2[] = {144,144,144,144};
static const unsigned char o3[] = {242,15,92,193};
static const unsigned char n3[] = {144,144,144,144};
static const unsigned char o4[] = {132,192,15,149,193};
static const unsigned char n4[] = {232,5,56,27,0};
static const unsigned char o5[] = {243,15,16,77,40};
static const unsigned char n5[] = {232,188,55,27,0};
static const unsigned char o6[] = {126};
static const unsigned char n6[] = {235};
static const unsigned char o7[] = {125};
static const unsigned char n7[] = {235};
static const unsigned char o8[] = {126};
static const unsigned char n8[] = {235};
static const unsigned char o9[] = {125};
static const unsigned char n9[] = {235};
static const unsigned char o10[] = {15,47,218,118,5,15,40,211,235,8,15,47,208,118,3,15,40,208,243,15,17,147,160,1,0,0};
static const unsigned char n10[] = {235,16,144,144,144,15,40,211,235,8,15,47,208,118,3,15,40,208,232,131,214,26,0,144,144,144};
static const unsigned char o11[] = {15,47,217,118,5,15,40,203,235,8,15,47,200,118,3,15,40,200,243,15,17,139,164,1,0,0};
static const unsigned char n11[] = {235,16,144,144,144,15,40,203,235,8,15,47,200,118,3,15,40,200,232,244,214,26,0,144,144,144};
static const unsigned char o12[] = {15,47,209,118,5,15,40,202,235,8,15,47,200,118,3,15,40,200,243,15,17,139,160,1,0,0};
static const unsigned char n12[] = {235,16,144,144,144,15,40,202,235,8,15,47,200,118,3,15,40,200,232,137,214,26,0,144,144,144};
static const unsigned char o13[] = {47,209,118,5,15,40,194,235,8,15,47,200,119,3,15,40,193,243,15,17,131,164,1,0,0};
static const unsigned char n13[] = {40,193,235,13,15,40,194,235,8,15,47,200,119,3,15,40,193,232,243,214,26,0,144,144,144};
static const unsigned char o14[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
static const unsigned char n14[] = {131,236,4,243,15,17,60,36,80,161,8,143,183,0,131,248,4,114,20,199,5,0,143,183,0,0,0,0,0,199,5,4,143,183,0,0,0,0,0,255,5,8,143,183,0,243,15,42,187,24,1,0,0,243,15,89,187,120,1,0,0,243,15,89,61,16,143,183,0,243,15,88,61,0,143,183,0,243,15,17,61,0,143,183,0,243,15,42,187,28,1,0,0,243,15,89,187,120,1,0,0,243,15,89,61,20,143,183,0,243,15,88,61,4,143,183,0,243,15,17,61,4,143,183,0,88,243,15,16,250,243,15,93,61,24,143,183,0,243,15,95,61,28,143,183,0,243,15,17,187,160,1,0,0,243,15,16,60,36,131,196,4,195,46,141,116,38,0,46,141,180,38,0,0,0,0,131,236,4,243,15,17,60,36,243,15,16,249,243,15,93,61,24,143,183,0,243,15,95,61,28,143,183,0,243,15,17,187,164,1,0,0,243,15,16,60,36,131,196,4,195,141,118,0,131,236,4,243,15,17,60,36,80,161,8,143,183,0,131,248,4,114,20,199,5,0,143,183,0,0,0,0,0,199,5,4,143,183,0,0,0,0,0,255,5,8,143,183,0,243,15,42,187,24,1,0,0,243,15,89,187,120,1,0,0,243,15,89,61,16,143,183,0,243,15,88,61,0,143,183,0,243,15,17,61,0,143,183,0,243,15,42,187,28,1,0,0,243,15,89,187,120,1,0,0,243,15,89,61,20,143,183,0,243,15,88,61,4,143,183,0,243,15,17,61,4,143,183,0,88,243,15,16,249,243,15,93,61,24,143,183,0,243,15,95,61,28,143,183,0,243,15,17,187,160,1,0,0,243,15,16,60,36,131,196,4,195,46,141,116,38,0,46,141,180,38,0,0,0,0,131,236,4,243,15,17,60,36,243,15,16,248,243,15,93,61,24,143,183,0,243,15,95,61,28,143,183,0,243,15,17,187,164,1,0,0,243,15,16,60,36,131,196,4,195,141,118,0,132,192,15,149,193,80,161,0,143,183,0,11,5,4,143,183,0,37,255,255,255,127,116,2,177,1,88,195,141,116,38,0,80,161,0,143,183,0,11,5,4,143,183,0,37,255,255,255,127,88,117,6,243,15,16,77,40,195,131,196,4,243,15,16,5,152,90,184,0,243,15,92,5,0,143,183,0,128,190,116,2,0,0,0,116,15,243,15,16,13,152,90,184,0,243,15,92,200,15,40,193,139,142,244,1,0,0,139,17,139,66,48,131,236,8,243,15,17,68,36,4,139,21,24,143,183,0,137,20,36,255,208,243,15,16,5,152,90,184,0,243,15,92,5,4,143,183,0,128,190,117,2,0,0,0,116,15,243,15,16,13,152,90,184,0,243,15,92,200,15,40,193,139,142,244,1,0,0,139,17,139,66,52,131,236,8,243,15,17,68,36,4,139,21,24,143,183,0,137,20,36,255,208,199,5,0,143,183,0,0,0,0,0,199,5,4,143,183,0,0,0,0,0,199,5,8,143,183,0,0,0,0,0,233,228,202,228,255,144,144,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,154,153,153,62,154,153,153,62,0,0,128,63,0,0,128,191};

static const Block BLOCKS[] = {
    {0x210, 2, o0, n0},
    {0x22F, 1, o1, n1},
    {0x513292, 4, o2, n2},
    {0x513369, 4, o3, n3},
    {0x5C5426, 5, o4, n4},
    {0x5C548F, 5, o5, n5},
    {0x5CB340, 1, o6, n6},
    {0x5CB354, 1, o7, n7},
    {0x5CB370, 1, o8, n8},
    {0x5CB384, 1, o9, n9},
    {0x5CB3D6, 26, o10, n10},
    {0x5CB415, 26, o11, n11},
    {0x5CB4B0, 26, o12, n12},
    {0x5CB4F7, 25, o13, n13},
    {0x778A70, 1200, o14, n14}
};
#define NBLOCKS ((int)(sizeof BLOCKS / sizeof BLOCKS[0]))

static int pause_at_end = 1;

static void finish(int code)
{
    if (pause_at_end) {
        printf("\nPress Enter to close.");
        fflush(stdout);
        getchar();
    }
    exit(code);
}

static unsigned char *read_file(const char *path, long *size)
{
    FILE *f = fopen(path, "rb");
    unsigned char *buf;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    *size = ftell(f);
    fseek(f, 0, SEEK_SET);
    buf = malloc(*size ? *size : 1);
    if (!buf || fread(buf, 1, *size, f) != (size_t)*size) { fclose(f); free(buf); return NULL; }
    fclose(f);
    return buf;
}

static int write_file(const char *path, const unsigned char *buf, long size)
{
    FILE *f = fopen(path, "wb");
    if (!f) return 0;
    if (fwrite(buf, 1, size, f) != (size_t)size) { fclose(f); return 0; }
    return fclose(f) == 0;
}

static int file_exists(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return 0;
    fclose(f);
    return 1;
}

int main(int argc, char **argv)
{
    char path[4096], backup[4200];
    const char *target = NULL;
    unsigned char *exe;
    long size;
    int i, clean = 0, patched = 0;

    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--no-pause")) pause_at_end = 0;
        else target = argv[i];
    }

    printf("Raw Mouse Camera patcher for Spider-Man: Web of Shadows (exe 1.1.77076)\n\n");

    if (target) {
        snprintf(path, sizeof path, "%s", target);
    } else if (file_exists(EXE_NAME)) {
        snprintf(path, sizeof path, "%s", EXE_NAME);
    } else {
        /* fall back to the folder this patcher is in */
        const char *slash = strrchr(argv[0], '\\');
        const char *fwd = strrchr(argv[0], '/');
        if (fwd > slash) slash = fwd;
        if (slash)
            snprintf(path, sizeof path, "%.*s%s", (int)(slash - argv[0] + 1), argv[0], EXE_NAME);
        else
            snprintf(path, sizeof path, "%s", EXE_NAME);
    }

    exe = read_file(path, &size);
    if (!exe) {
        printf("Could not open \"%s\".\n"
               "Put this patcher in the game folder (next to %s) and run it again,\n"
               "or drag the game exe onto the patcher.\n", path, EXE_NAME);
        finish(1);
    }
    printf("Game exe: %s\n", path);

    if (size < 0x400 || exe[0] != 'M' || exe[1] != 'Z') {
        printf("This is not a Windows executable. Nothing was changed.\n");
        finish(1);
    }

    for (i = 0; i < NBLOCKS; i++) {
        const Block *b = &BLOCKS[i];
        if (b->off + b->len > size) continue;
        if (!memcmp(exe + b->off, b->orig, b->len)) clean++;
        else if (!memcmp(exe + b->off, b->patched, b->len)) patched++;
    }

    if (clean == NBLOCKS) {
        snprintf(backup, sizeof backup, "%s.rawmouse-backup", path);
        if (!file_exists(backup) && !write_file(backup, exe, size)) {
            printf("Could not write the backup \"%s\". Nothing was changed.\n", backup);
            finish(1);
        }
        for (i = 0; i < NBLOCKS; i++)
            memcpy(exe + BLOCKS[i].off, BLOCKS[i].patched, BLOCKS[i].len);
        if (!write_file(path, exe, size)) {
            printf("Could not write the exe. Close the game and try again.\n"
                   "(If the exe was damaged, restore it from \"%s\".)\n", backup);
            finish(1);
        }
        printf("\nInstalled. The mouse now turns the camera directly.\n"
               "Backup of the original exe: %s\n"
               "Run this patcher again to remove the patch.\n", backup);
        finish(0);
    }

    if (patched == NBLOCKS) {
        for (i = 0; i < NBLOCKS; i++)
            memcpy(exe + BLOCKS[i].off, BLOCKS[i].orig, BLOCKS[i].len);
        if (!write_file(path, exe, size)) {
            printf("Could not write the exe. Close the game and try again.\n");
            finish(1);
        }
        printf("\nRemoved. The exe is back to its original state.\n");
        finish(0);
    }

    printf("\nThis exe does not match version 1.1.77076 (%d of %d patch locations match),\n"
           "so it was not changed. This patch only works on that exact build.\n",
           clean > patched ? clean : patched, NBLOCKS);
    finish(2);
    return 2;
}
