#ifndef NMEA_H
#define NMEA_H

#include <stddef.h>
#include <stdint.h>

/* NMEA 0183 limit, counting '$' and the trailing "\r\n" but not the NUL. */
#define NMEA_MAX_SENTENCE_LEN 82
/* Includes the leading type field, e.g. "GPGGA". */
#define NMEA_GGA_FIELD_COUNT 15

typedef enum {
    NMEA_OK = 0,
    NMEA_ERR_NOT_IMPLEMENTED,
    NMEA_ERR_NULL_ARG,
    NMEA_ERR_TOO_LONG,
    NMEA_ERR_FORMAT,
    NMEA_ERR_CHECKSUM,
    NMEA_ERR_TOO_MANY_FIELDS,
    NMEA_ERR_TYPE,
    NMEA_ERR_NO_FIX,
    NMEA_ERR_RANGE,
} NmeaStatus;

typedef struct {
    uint32_t utc_time_s; /* Whole seconds since midnight; fraction dropped. */
    double latitude_deg; /* South is negative. */
    double longitude_deg; /* West is negative. */
    double altitude_m;
    uint8_t fix_quality;
} NmeaGga;

/*
 * Checks "$<body>*HH", optionally followed by "\r\n" or "\n". HH is two hex
 * digits of either case. Returns NMEA_ERR_TOO_LONG, NMEA_ERR_FORMAT (bad
 * structure or hex) or NMEA_ERR_CHECKSUM (well formed, but HH is wrong).
 */
NmeaStatus nmea_validate_checksum(const char *sentence);

/*
 * Splits body on commas in place: each comma becomes a NUL and fields[i]
 * points into body. Empty fields are kept as "". Never writes more than
 * max_fields pointers; returns NMEA_ERR_TOO_MANY_FIELDS if they do not fit.
 * *field_count is set only on success.
 */
NmeaStatus nmea_split_fields(char *body, char *fields[], size_t max_fields,
                             size_t *field_count);

/*
 * Parses a GGA sentence from any two-character talker (GP, GN, ...). Checks
 * run in this order: arguments, checksum, type, field count, fix quality,
 * values. Fix quality 0 returns NMEA_ERR_NO_FIX, malformed or missing values
 * NMEA_ERR_FORMAT, and impossible values NMEA_ERR_RANGE.
 * *out is written only on success.
 */
NmeaStatus nmea_parse_gga(const char *sentence, NmeaGga *out);

#endif
