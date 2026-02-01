#include "vars.h"
#include <TruckCommon.h>

extern GaugePacket gauge_render;

// Macro to generate a getter for a GaugePacket field
#define GEN_GETTER(name) int32_t get_var_##name(void) { return gauge_render.name; }

// Uncomment the getters you want for this UI implementation:

GEN_GETTER(speed)
GEN_GETTER(rpm)
// GEN_GETTER(gearPosition)
// GEN_GETTER(iaTemp)
// GEN_GETTER(oilTemp)
// GEN_GETTER(coolantTemp)
// GEN_GETTER(transTemp)
// GEN_GETTER(ambientTemp)
// GEN_GETTER(EGTemp)
// GEN_GETTER(oilPressure)
// GEN_GETTER(fuelPressure)
// GEN_GETTER(boostPressure)
// GEN_GETTER(accelerationX)
// GEN_GETTER(accelerationY)
// GEN_GETTER(accelerationZ)
// GEN_GETTER(digitalPins)

// Example: If your vars.h has a getter for fuel_level but GaugePacket does not,
// provide a fallback to avoid linker errors:
int32_t get_var_fuel_level(void) { return 0; }

void set_var_speed(int32_t value) { /* do nothing */ }
void set_var_fuel_level(int32_t value) { /* do nothing */ }
void set_var_rpm(int32_t value) { /* do nothing */ }