#include "../include/parking.h"
#include <stdbool.h>
#include <stdio.h>

#define N 5
#define CAR_ART                                                                \
  "   ___\n"                                                                   \
  " _/___\\_\n"                                                                \
  "(o)---(o)"

void draw();

int main() {
  License l;
  bool ok = NewLicensePlate("XXX", "123", &l);
  if (!ok) {
    printf("bad license plate!");
    return 0;
  }

  printf("license check %s, %s", l.region, l.numeric);

  Vehicle vehicle_arr = {{}};
  draw();

  printf("%s", "test");
}

void draw() {
  for (int i = 0; i < N; i++) {
    drawParkingSpot(v)
  }

  // TODO: implement
  void drawParkingSpot(Vehicle v) {
    for (int i = 0; i < N; i++) {
      printf("------------------------------\n");
      printf("\tSPOT ID #%d\t\n", i);
      printf("%s", CAR_ART);
      printf("\t%s\n", v.brand);
      printf("------------------------------\n");
    }
  }
