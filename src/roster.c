/* Read the first field in each active selectHD.def entry, preserving slot order.
   The caller supplies a stream and receives one transient name at a time. */
#include <stdio.h>
#include <string.h>
#include <strings.h>

static char *trim(char *s) {
    s += strspn(s, " \t\r\n");
    size_t n = strlen(s);
    while (n && strchr(" \t\r\n", s[n-1])) s[--n] = 0;
    return s;
}

int read_roster(FILE *file, int (*emit)(int stage, const char *name)) {
    char buf[1024];
    int section = 0;
    while (fgets(buf, sizeof buf, file)) {
        if (!strchr(buf, '\n') && !feof(file)) return -1;
        buf[strcspn(buf, ";")] = 0;
        char *s = trim(buf);
        if (*s == '[') {
            section = !strcasecmp(s, "[Characters]") ? 1 :
                      !strcasecmp(s, "[ExtraStages]") ? 2 : 0;
        } else if (section && *s) {
            s[strcspn(s, ",")] = 0;
            for (char *p = s; *p; ++p) if (*p == '\\') *p = '/';
            if (!*trim(s) || emit(section == 2, s)) return -1;
        }
    }
    return ferror(file) ? -1 : 0;
}

#ifdef ROSTER_CLI
static int output(int stage, const char *name) {
    return printf("%c\t%s\n", stage ? 'S' : 'C', name) < 0;
}
int main(void) { return read_roster(stdin, output) != 0; }
#endif
