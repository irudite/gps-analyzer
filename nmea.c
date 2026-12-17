#include "nmea.h"

NmeaStatus nmea_validate_checksum(const char *sentence)
{
    (void)sentence;
    return NMEA_ERR_NOT_IMPLEMENTED;
}

NmeaStatus nmea_split_fields(char *body, char *fields[], size_t max_fields,
                             size_t *field_count)
{
    (void)body;
    (void)fields;
    (void)max_fields;
    (void)field_count;
    return NMEA_ERR_NOT_IMPLEMENTED;
}

NmeaStatus nmea_parse_gga(const char *sentence, NmeaGga *out)
{
    (void)sentence;
    (void)out;
    return NMEA_ERR_NOT_IMPLEMENTED;
}
