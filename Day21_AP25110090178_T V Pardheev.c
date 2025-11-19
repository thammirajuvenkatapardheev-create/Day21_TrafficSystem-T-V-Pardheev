#include <stdio.h>
#include <stdlib.h>
#define LIMIT 30
int vID[LIMIT], vSpeed[LIMIT], vLane[LIMIT];
int laneCnt[4] = {0};
int total;
void takeInput() {
    int i = 0;
    printf("How many vehicles are there: ");
    scanf("%d", &total);
    if (total < 1 || total > LIMIT) exit(0);
    while (i < total) {
        printf("\nEnter ID of vehicle %d: ", i + 1);
        scanf("%d", &vID[i]);

        printf("Enter speed of vehicle %d: ", i + 1);
        scanf("%d", &vSpeed[i]);

        printf("Enter lane of vehicle %d (1-4): ", i + 1);
        scanf("%d", &vLane[i]);

        if (vSpeed[i] <= 0) exit(0);
        if (vLane[i] < 1 || vLane[i] > 4) exit(0);

        laneCnt[vLane[i] - 1]++;

        i++;
    }
}
int countSpeed() {
    int i = 0, c = 0;
    while (i < total) {
        if (vSpeed[i] > 80) c++;
        i++;
    }
    return c;
}
int countLane() {
    int i = 0, c = 0, mod;
    while (i < total) {
        mod = vID[i] % 4;
        if (mod == 0) mod = 4;
        if (mod != vLane[i]) c++;
        i++;
    }
    return c;
}
int findBusy() {
    int i = 1, mx = laneCnt[0], ln = 1;
    while (i < 4) {
        if (laneCnt[i] > mx) {
            mx = laneCnt[i];
            ln = i + 1;
        }
        i++;
    }
    return ln;
}
int findLeast() {
    int i = 1, mn = laneCnt[0], ln = 1;
    while (i < 4) {
        if (laneCnt[i] < mn) {
            mn = laneCnt[i];
            ln = i + 1;
        }
        i++;
    }
    return ln;
}
void showReport() {
    int i = 0, spV, lnV, mod, sev;
    printf("\nID SPD LN SP_VIO LN_VIO SEV\n");
    while (i < total) {
        spV = vSpeed[i] > 80 ? 1 : 0;
        mod = vID[i] % 4;
        if (mod == 0) mod = 4;
        lnV = mod != vLane[i] ? 1 : 0;
        sev = abs(mod - vLane[i]);
        printf("%d %d %d %d %d %d\n", vID[i], vSpeed[i], vLane[i], spV, lnV, sev);
        i++;
    }
}
int main() {
    int sViol, lViol, busy, least;
    printf("---- TRAFFIC CHECK SYSTEM ----\n\n");
    takeInput();
    sViol = countSpeed();
    lViol = countLane();
    busy = findBusy();
    least = findLeast();
    printf("\nCars with high speed: %d\n", sViol);
    printf("Cars with lane violation: %d\n", lViol);
    printf("Most used lane: %d\n", busy);
    printf("Least used lane: %d\n", least);
    showReport();
    return 0;
}