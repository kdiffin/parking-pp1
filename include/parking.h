#include <time.h>

// the car brands in this hypothetical universe are named after based computer
// stuff.
typedef enum {
  GNU,
  LINUX,
  GOLANG,
  SEALLANG,
  NEOVIM,
  EMACS,
  VIM,
  BUNIX,
  PLAN9,
  RAFT,
  PAXOS,
  BACKPROP,
  OSTEP,
  APOSD,
  CODEBERG
} Brand;

// every vehicle needs an engine right
typedef enum {
  COMPILER,
  INTERPRETER,
} Engine;

typedef struct {
  int id;
  char *name;
} Driver;

// in our hypothetical universe, all car license plates follow the same format.
// that format being XXX-123
// where the first 3 characters are always characters and the last 3 are always
// digits.
// the first part is a region code (think a country in real life)
// while the second part is the numeric code. Yes a region can only have a
// maximum of 1000 cars (000-999) in this universe!
typedef struct {
  char *region;
  unsigned short numeric;
} License;

typedef struct {
  License license_plate;
  Brand brand;
  Engine engine;
  Driver driver;
  union {

  } as;
} Vehicle;

typedef struct {
  int id;
  Vehicle currentVehicle;
} ParkingSpot;

typedef struct {
  // initial intuition: unix time like go?
  // intuition was correct! nanosecond time/unix epochs are awesome.
  time_t startTime;
  time_t endTime;
  int id;
} Ticket;
