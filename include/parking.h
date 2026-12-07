#include <stdbool.h>
#include <time.h>

// STRUCT DEF
// cant lie the stuff below is just complete buzzword slop it makes
// absolutely no sense at first i tried to put the brands as programming
// languages and set the engine as compiler int,erpreter JIT etc. but then
// that was kind of lame idk why
//
// clangd is such a good lsp lol i love how it formats these comments i just
// wanna keep writing comments all day at this rate ill never finish my term
// project! `30-11-2026 01:16`

// the vehicle brands in this hypothetical universe are named after
// tech organizations and projects.
typedef enum {
  ZIG_SOFTWARE_FOUNDATION,
  GNU,
  SEALLANG,
  RUST_FOUNDATION,
  IANA,
  ICANN,
  BELL_LABS,
  BUNIX,
  PLAN9,
  HTMX,
  DOCKER,
  K8S,
  LINUX_FOUNDATION,
  CNCF
} Brand;

// every vehicle needs an engine right
typedef enum { GCC, GC, V8, KERNEL } Engine;

// in our hypothetical universe, all car license plates follow the same format.
// that format being XXX-123
// where the first 3 characters are always characters and the last 3 are always
// digits.
// the first part is a region code (think a country in real life)
// while the second part is the numeric code. Yes a region can only have a
// maximum of 1000 cars (000-999) in this universe!
typedef struct {
  char region[4];
  char numeric[4];
} License;

// types of vehicles are typed of software / hardware
typedef enum {
  SHELL,
  INTERPRETER,
  COMPILER,
  CACHE,
  QUEUE,
  COMMITLOG,
  SERVICE_MESH,
  CONTROL_PLANE,
  DATA_PLANE,
  MMU,
  TLB,
  CONTAINER,
  PIPELINE,
} Type;

typedef enum { STRING, NUMBER } Representation;
typedef struct {
  Representation representation;
  union {
    char *string;
    int number;
  } as;
} Oilprice;

typedef struct {
  License license_plate;
  Brand brand;
  Engine engine;
  Type type;
  Oilprice oil_price;
  int wheels;
} Vehicle;

typedef struct {
  // initial intuition: unix time like go?
  // intuition was correct! nanosecond time/unix epochs are awesome.
  time_t start_time;
  time_t end_time;
  int spot_id;
  License vehicle_license;
  int id;
} Ticket;

// FUNCTION DEF
bool NewLicensePlate(char region[4], char numeric[4], License *out);
