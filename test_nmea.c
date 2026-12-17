#undef NDEBUG
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "nmea.h"

#define VALID_GGA \
    "$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47"

static void assert_near(double actual, double expected)
{
    assert(fabs(actual - expected) < 1e-6);
}

static void assert_gga_error(const char *sentence, NmeaStatus expected)
{
    NmeaGga gga;
    NmeaGga before;
    memset(&gga, 0x5A, sizeof gga);
    memcpy(&before, &gga, sizeof gga);

    assert(nmea_parse_gga(sentence, &gga) == expected);
    assert(memcmp(&gga, &before, sizeof gga) == 0);
}

/* Minutes 0-10 */
static void test_checksum(void)
{
    assert(nmea_validate_checksum(VALID_GGA) == NMEA_OK);
    assert(nmea_validate_checksum(VALID_GGA "\r\n") == NMEA_OK);
    assert(nmea_validate_checksum(VALID_GGA "\n") == NMEA_OK);
    assert(nmea_validate_checksum("$GPGGA,123519,4807.038,N,01131.000,E,1,08,"
                                  "0.9,545.4,M,46.9,M,,*48") ==
           NMEA_ERR_CHECKSUM);
    assert(nmea_validate_checksum("$K*4b") == NMEA_OK);
    assert(nmea_validate_checksum("$K*4B") == NMEA_OK);
}

/* Minutes 10-25 */
static void test_split_fields(void)
{
    char *fields[4];
    size_t count = 0;

    char simple[] = "GPGGA,123519,N";
    assert(nmea_split_fields(simple, fields, 4, &count) == NMEA_OK);
    assert(count == 3);
    assert(strcmp(fields[0], "GPGGA") == 0);
    assert(strcmp(fields[1], "123519") == 0);
    assert(strcmp(fields[2], "N") == 0);
    assert(fields[0] == simple);

    char empties[] = ",a,,";
    assert(nmea_split_fields(empties, fields, 4, &count) == NMEA_OK);
    assert(count == 4);
    assert(strcmp(fields[0], "") == 0);
    assert(strcmp(fields[1], "a") == 0);
    assert(strcmp(fields[2], "") == 0);
    assert(strcmp(fields[3], "") == 0);

    char sentinel[] = "untouched";
    char *guarded[3] = {NULL, NULL, sentinel};
    char overflow[] = "a,b,c";
    count = 99;
    assert(nmea_split_fields(overflow, guarded, 2, &count) ==
           NMEA_ERR_TOO_MANY_FIELDS);
    assert(guarded[2] == sentinel);
    assert(count == 99);
}

/* Minutes 25-45 */
static void test_parse_gga(void)
{
    NmeaGga gga;

    assert(nmea_parse_gga(VALID_GGA "\r\n", &gga) == NMEA_OK);
    assert(gga.utc_time_s == 45319);
    assert_near(gga.latitude_deg, 48.1173);
    assert_near(gga.longitude_deg, 11.0 + 31.0 / 60.0);
    assert_near(gga.altitude_m, 545.4);
    assert(gga.fix_quality == 1);

    assert(nmea_parse_gga("$GNGGA,000000.50,3851.000,S,09448.000,W,2,12,0.8,"
                          "-12.5,M,0.0,M,,*55",
                          &gga) == NMEA_OK);
    assert(gga.utc_time_s == 0);
    assert_near(gga.latitude_deg, -38.85);
    assert_near(gga.longitude_deg, -94.8);
    assert_near(gga.altitude_m, -12.5);
    assert(gga.fix_quality == 2);
}

/* Minutes 45-60 */
static void test_bad_structure(void)
{
    assert(nmea_validate_checksum(NULL) == NMEA_ERR_NULL_ARG);
    assert(nmea_validate_checksum("") == NMEA_ERR_FORMAT);
    assert(nmea_validate_checksum("$") == NMEA_ERR_FORMAT);
    assert(nmea_validate_checksum("K*4B") == NMEA_ERR_FORMAT);
    assert(nmea_validate_checksum("$K") == NMEA_ERR_FORMAT);
    assert(nmea_validate_checksum("$K*") == NMEA_ERR_FORMAT);
    assert(nmea_validate_checksum("$K*4") == NMEA_ERR_FORMAT);
    assert(nmea_validate_checksum("$K*4G") == NMEA_ERR_FORMAT);
    assert(nmea_validate_checksum("$K*4Bx") == NMEA_ERR_FORMAT);

    char oversized[201];
    memset(oversized, 'A', sizeof oversized - 1);
    oversized[0] = '$';
    oversized[sizeof oversized - 1] = '\0';
    assert(nmea_validate_checksum(oversized) == NMEA_ERR_TOO_LONG);
    assert_gga_error(oversized, NMEA_ERR_TOO_LONG);

    char body[] = "a";
    char *fields[1];
    size_t count = 0;
    assert(nmea_split_fields(NULL, fields, 1, &count) == NMEA_ERR_NULL_ARG);
    assert(nmea_split_fields(body, NULL, 1, &count) == NMEA_ERR_NULL_ARG);
    assert(nmea_split_fields(body, fields, 1, NULL) == NMEA_ERR_NULL_ARG);
}

static void test_bad_gga(void)
{
    assert(nmea_parse_gga(VALID_GGA, NULL) == NMEA_ERR_NULL_ARG);
    assert_gga_error(NULL, NMEA_ERR_NULL_ARG);

    /* Wrong checksum */
    assert_gga_error("$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,"
                     "46.9,M,,*48",
                     NMEA_ERR_CHECKSUM);
    /* RMC, not GGA */
    assert_gga_error("$GPRMC,123519,A,4807.038,N,01131.000,E,022.4,084.4,"
                     "230394,003.1,W*6A",
                     NMEA_ERR_TYPE);
    /* Too few fields */
    assert_gga_error("$GPGGA,123519,4807.038,N*27", NMEA_ERR_FORMAT);
    /* No fix, position empty */
    assert_gga_error("$GPGGA,123519,,,,,0,00,,,M,,M,,*6B", NMEA_ERR_NO_FIX);
    /* Latitude 91 degrees */
    assert_gga_error("$GPGGA,123519,9100.000,N,01131.000,E,1,08,0.9,545.4,M,"
                     "46.9,M,,*4F",
                     NMEA_ERR_RANGE);
    /* 60 minutes of latitude */
    assert_gga_error("$GPGGA,123519,4860.000,N,01131.000,E,1,08,0.9,545.4,M,"
                     "46.9,M,,*4D",
                     NMEA_ERR_RANGE);
    /* Longitude 181 degrees */
    assert_gga_error("$GPGGA,123519,4807.038,N,18100.000,E,1,08,0.9,545.4,M,"
                     "46.9,M,,*4D",
                     NMEA_ERR_RANGE);
    /* Hour 25 */
    assert_gga_error("$GPGGA,250000,4807.038,N,01131.000,E,1,08,0.9,545.4,M,"
                     "46.9,M,,*4D",
                     NMEA_ERR_RANGE);
    /* Hemisphere X */
    assert_gga_error("$GPGGA,123519,4807.038,X,01131.000,E,1,08,0.9,545.4,M,"
                     "46.9,M,,*51",
                     NMEA_ERR_FORMAT);
    /* Letter inside latitude */
    assert_gga_error("$GPGGA,123519,48x7.038,N,01131.000,E,1,08,0.9,545.4,M,"
                     "46.9,M,,*0F",
                     NMEA_ERR_FORMAT);
    /* Fix reported but altitude empty */
    assert_gga_error("$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,,M,46.9,"
                     "M,,*69",
                     NMEA_ERR_FORMAT);
}

static void run(const char *name, void (*test)(void))
{
    printf("%s... ", name);
    fflush(stdout);
    test();
    puts("ok");
}

int main(void)
{
    run("checksum", test_checksum);
    run("split_fields", test_split_fields);
    run("parse_gga", test_parse_gga);
    run("bad_structure", test_bad_structure);
    run("bad_gga", test_bad_gga);
    return EXIT_SUCCESS;
}
