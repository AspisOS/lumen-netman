#define _GNU_SOURCE
#include <assert.h>
#include <stdarg.h>

#define main netman_main
#define syscall mock_syscall
#define system mock_system
#include "../src/main.c"
#undef main
#undef syscall
#undef system

static wifi_connect_t request;

long mock_syscall(long number, ...)
{
    va_list args;
    va_start(args, number);
    int op = va_arg(args, int);
    long data = va_arg(args, long);
    va_end(args);
    if (number == SYS_NETCFG && op == 3) {
        memcpy(&request, (void *)data, sizeof(request));
        return 0;
    }
    return -1;
}

int mock_system(const char *command)
{
    assert(strcmp(command, "/bin/vigictl restart dhcp") == 0);
    return 0;
}

int main(void)
{
    strcpy(g_st.wifi[0].ssid, "selected");
    g_st.wifi[0].sec = 1;
    select_wifi(0);
    strcpy(g_st.wifi[0].ssid, "different after refresh");
    strcpy(g_st.pass, "password");
    g_st.pass_len = 8;
    connect_wifi(g_st.prompt_ssid);
    assert(strcmp(request.ssid, "selected") == 0);
    assert(strcmp(request.pass, "password") == 0);
    assert(g_st.pass_len == 0 && g_st.pass[0] == 0);
    puts("Wi-Fi selection survives a scan refresh: PASS");
    return 0;
}
