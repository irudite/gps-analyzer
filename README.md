# GPS Telemetry Validator

A command-line tool, written in C11, for checking recorded GPS telemetry. The
goal is to read samples from a CSV file, validate them, detect timing gaps and
suspicious position jumps, and eventually export the track as GeoJSON.

This is an educational desktop tool. It is **not suitable for operational
navigation or flight control**.

## Status

Implemented:

- `GpsSample` struct representing one GPS sample
- Printing a single hard-coded sample

In progress:

- NMEA 0183 GGA parser (`nmea.h`, `nmea.c`): the interface and tests exist, but
  the functions are stubs, so `make test` currently fails. The parser is not
  yet connected to `gps-validator`.

Planned (not yet implemented):

- Reading samples from a CSV file
- Validating sample values
- Detecting timing gaps
- Detecting suspicious position jumps
- Exporting GeoJSON

## CSV format

The planned input format is a header row followed by one sample per line:

```csv
timestamp_s,latitude_deg,longitude_deg,altitude_m
0,38.8500,-94.8000,300.0
1,38.8501,-94.8000,301.0
```

| Column | Unit |
| --- | --- |
| `timestamp_s` | Whole seconds since the recording began |
| `latitude_deg` | Decimal degrees |
| `longitude_deg` | Decimal degrees |
| `altitude_m` | Meters |

## Usage

Requires `make` and a C11 compiler (`clang` by default). There are no other
dependencies.

```sh
make          # build gps-validator
make run      # build if needed, then run
make test     # build and run the NMEA tests with ASan and UBSan
make clean    # remove build output
```

To use a different compiler:

```sh
make CC=gcc
```
