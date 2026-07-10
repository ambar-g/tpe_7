#include <stdio.h>
#include "htmlTable.h"
#include "statsADT.h"
#include "common.h"

#define DIGITS 20
#define HOUR_LENGTH 3

int exportQuery1(statsADT stats, char *fileName)
{
    if (stats == NULL || fileName == NULL)
        return ERROR;

    htmlTable table = newTable(
        fileName,
        3,
        "pickUpZone",
        "dropOffZone",
        "totalTrips"
    );

    if (table == NULL)
        return ERROR;

    char tripsStr[DIGITS];

    size_t pickUpCount = getPickUpCount(stats);

    for (size_t i = 0; i < pickUpCount; i++)
    {
        size_t dropOffCount = getDropOffCount(stats, i);

        for (size_t j = 0; j < dropOffCount; j++)
        {
            Query1Row *row = getQuery1Row(stats, i, j);

            if (row == NULL)
                continue;

            sprintf(tripsStr, "%zu", row->totalTrips);

            addHTMLRow(
                table,
                row->pickUpZone,
                row->dropOffZone,
                tripsStr
            );
        }
    }

    closeHTMLTable(table);

    return OK;
}

int exportQuery2(statsADT stats, char * fileName)
{
    if (stats == NULL || fileName == NULL)
    {
        return ERROR;
    }

    htmlTable table = newTable(
        fileName,
        4,
        "pickUpZone",
        "dropOffZone",
        "longestTripDate",
        "longestTripMiles"
    );

    if (table == NULL)
    {
        return ERROR;
    }

    char milesStr[DIGITS];
    char dateStr[DIGITS];

    size_t dim = getLongestTripsCount(stats);

    for (size_t i = 0; i < dim; i++)
    {
        Query2Row *row = getQuery2Row(stats, i);

        // Armo la fecha: DD/MM/YYYY HH:MM:SS
        sprintf(
            dateStr,
            "%02d/%02d/%04d %02d:%02d:%02d",
            row->day,
            row->month,
            row->year,
            row->hour,
            row->minute,
            row->second
        );

        sprintf(
            milesStr,
            "%.2f",
            row->miles
        );

        addHTMLRow(
            table,
            row->pickUpZone,
            row->dropOffZone,
            dateStr,
            milesStr
        );
    }

    closeHTMLTable(table);

    return OK;
}

