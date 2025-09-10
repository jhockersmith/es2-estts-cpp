#include "Observer.h"

// Constructor
Observer::Observer(double latitude, double longitude, double altitude_km)
    : lat(latitude), lon(longitude), alt(altitude_km) {}

// Default constructor
Observer::Observer() : lat(0.0), lon(0.0), alt(0.0) {}
