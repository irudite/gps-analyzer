#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int64_t timestamp_s;
    double latitude_deg;
    double longitude_deg;
    double altitude_m;
} GpsSample;

int main(void)
{
    const GpsSample sample = {
        .timestamp_s = 0,
        .latitude_deg = 38.8500,
        .longitude_deg = -94.8000,
        .altitude_m = 300.0,
    };

    printf("timestamp_s:   %" PRId64 "\n", sample.timestamp_s);
    printf("latitude_deg:  %.4f\n", sample.latitude_deg);
    printf("longitude_deg: %.4f\n", sample.longitude_deg);
    printf("altitude_m:    %.1f\n", sample.altitude_m);

    return EXIT_SUCCESS;
}
