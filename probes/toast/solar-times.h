/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef ADHAN_SOLAR_TIMES_H
#define ADHAN_SOLAR_TIMES_H
#include <math.h>

/* USNO approximate solar coordinates, matching the development preview. */
static const double degrees_to_radians = 0.017453292519943295;

static double wrap_degrees(double value) {
    double wrapped = fmod(value, 360.0);
    return wrapped < 0 ? wrapped + 360.0 : wrapped;
}

static void solar_position(double utc, double *declination, double *equation) {
    double days = (utc - 946728000.0) / SECONDS_PER_DAY;
    double anomaly = wrap_degrees(357.529 + 0.98560028 * days) * degrees_to_radians;
    double mean = wrap_degrees(280.459 + 0.98564736 * days);
    double sun = wrap_degrees(mean + 1.915 * sin(anomaly) + 0.020 * sin(2 * anomaly))
        * degrees_to_radians;
    double tilt = (23.439 - 0.00000036 * days) * degrees_to_radians;
    double ascension = wrap_degrees(atan2(cos(tilt) * sin(sun), cos(sun)) / degrees_to_radians);
    *equation = (wrap_degrees(mean - ascension + 180) - 180) * 4;
    *declination = asin(sin(tilt) * sin(sun));
}

static double solar_event(const struct prayer_zone *zone, long long day, const struct settings *settings,
                          double altitude, int direction, bool asr) {
    double latitude = settings->latitude * degrees_to_radians;
    long long local_noon = day * SECONDS_PER_DAY + 43200;
    double estimate = local_noon - offset_at(zone, local_noon);
    estimate = local_noon - offset_at(zone, (long long)estimate);
    double approx = local_noon - 240 * settings->longitude;
    approx += round((estimate - approx) / SECONDS_PER_DAY) * SECONDS_PER_DAY;
    for (int i = 0; i < 4; ++i) {
        double declination, equation;
        solar_position(estimate, &declination, &equation);
        double noon = approx - 60 * equation;
        if (direction == 0) {
            estimate = noon;
            continue;
        }
        double zenith_difference = fabs(latitude - declination);
        if (asr && zenith_difference >= 90 * degrees_to_radians)
            return 0;
        double target = asr ? atan(1 / (settings->asr + tan(zenith_difference)))
                            : altitude * degrees_to_radians;
        double denominator = cos(latitude) * cos(declination);
        if (fabs(denominator) < 1e-12)
            return 0;
        double angle = (sin(target) - sin(latitude) * sin(declination)) / denominator;
        if (!(angle >= -1 && angle <= 1))
            return 0;
        estimate = noon + direction * 240 * acos(angle) / degrees_to_radians;
    }
    return estimate;
}

static void prayer_day(const struct prayer_zone *zone, long long day, const struct settings *settings,
                       long long times[PRAYERS]) {
    if (!settings->automatic) {
        for (size_t i = 0; i < PRAYERS; ++i)
            times[i] = settings->times[i][0] ? due_at(zone, day, settings->times[i]) : 0;
        return;
    }
    static const double angles[][2] = {{18, 17}, {15, 15}, {18, 18}};
    double fajr = angles[settings->method][0], isha = angles[settings->method][1];
    double events[] = {
        solar_event(zone, day, settings, -fajr, -1, false),
        solar_event(zone, day, settings, 0, 0, false),
        solar_event(zone, day, settings, 0, 1, true),
        solar_event(zone, day, settings, -0.833, 1, false),
        solar_event(zone, day, settings, -isha, 1, false),
    };
    if (settings->angle_adjustment) {
        double sunrise = solar_event(zone, day, settings, -0.833, -1, false);
        double previous_sunset = solar_event(zone, day - 1, settings, -0.833, 1, false);
        double sunset = events[3];
        double next_sunrise = solar_event(zone, day + 1, settings, -0.833, -1, false);
        if (previous_sunset > 0 && sunrise > previous_sunset) {
            double earliest = sunrise - (sunrise - previous_sunset) * fajr / 60;
            if (events[0] < earliest)
                events[0] = earliest;
        }
        if (sunset > 0 && next_sunrise > sunset) {
            double latest = sunset + (next_sunrise - sunset) * isha / 60;
            if (events[4] == 0 || events[4] > latest)
                events[4] = latest;
        }
    }
    for (size_t i = 0; i < PRAYERS; ++i) {
        long long rounded = (long long)floor((events[i] + 30) / 60) * 60;
        times[i] = scheduler_clock_ok(rounded) ? rounded : 0;
    }
}
#endif
