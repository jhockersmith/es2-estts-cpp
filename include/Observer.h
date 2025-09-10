#ifndef OBSERVER_H
#define OBSERVER_H

struct Observer {
    double lat;
    double lon;
    double alt;

    Observer();
    Observer(double latitude, double longitude, double altitude_km);
};

#endif
