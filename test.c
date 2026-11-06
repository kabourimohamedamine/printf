
#include <stdio.h>

int main(void)
{
    int n = 42;
    unsigned int u = 42;
    char c = 'A';
    char *s = "hello";
    void *p = &n;




    printf("===== FLAG SPACE =====\n");
    printf("[% c]\n", c);
    printf("[% s]\n", s);
    printf("[% p]\n", p);
    printf("[% d]\n", n);
    printf("[% i]\n", n);
    printf("[% u]\n", u);
    printf("[% x]\n", u);
    printf("[% X]\n", u);
    printf("[% %]\n", 0);

    // printf("===== FLAG # =====\n");
    // printf("[%#c]\n", c);
    // printf("[%#s]\n", s);
    // printf("[%#p]\n", p);
    // printf("[%#d]\n", n);
    // printf("[%#i]\n", n);
    // printf("[%#u]\n", u);
    // printf("[%#x]\n", u);
    // printf("[%#X]\n", u);
    // printf("[%#%]\n", 0);

    // printf("===== FLAG 0 =====\n");
    // printf("[%0c]\n", c);
    // printf("[%0s]\n", s);
    // printf("[%0p]\n", p);
    // printf("[%0d]\n", n);
    // printf("[%0i]\n", n);
    // printf("[%0u]\n", u);
    // printf("[%0x]\n", u);
    // printf("[%0X]\n", u);
    // printf("[%0%]\n", 0);

    return 0;
}
