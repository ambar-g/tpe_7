#include <stdio.h>
#include <string.h>
#include "htmlTable.h"
#include "statsADT.h"

#include "common.h"
#include "htmlExporter.h"

#define DIGITS 20
#define HOUR_ARRAY_DIM 3
#define HOURS_COUNT 24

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
            Query1Row row;

            if (getQuery1Row(stats, i, j, &row) == OK)
            {
                sprintf(tripsStr, "%zu", row.totalTrips);

                addHTMLRow(
                    table,
                    row.pickUpZone,
                    row.dropOffZone,
                    tripsStr
                );
            }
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
        Query2Row row;
        getQuery2Row(stats, i, &row);

        // Armo la fecha: DD/MM/YYYY HH:MM:SS
        sprintf(
            dateStr,
            "%02d/%02d/%04d %02d:%02d:%02d",
            row.day,
            row.month,
            row.year,
            row.hour,
            row.minute,
            row.second
        );

        sprintf(
            milesStr,
            "%.2f",
            row.miles
        );

        addHTMLRow(
            table,
            row.pickUpZone,
            row.dropOffZone,
            dateStr,
            milesStr
        );
    }

    closeHTMLTable(table);

    return OK;
}

int exportQuery3(statsADT stats, char *fileName)
{
    if (stats == NULL || fileName == NULL)
        return ERROR;

    htmlTable table = newTable(
        fileName,
        5,
        "pickUpBorough",
        "pickUpHour",
        "avgTotalWithTips",
        "avgTotalWithTolls",
        "avgTotalWithExtraCharges"
    );

    if (table == NULL)
        return ERROR;

    char hourStr[HOUR_ARRAY_DIM];
    char tipsStr[DIGITS];
    char tollsStr[DIGITS];
    char extraStr[DIGITS];

    size_t dim = getBoroughCount(stats);

    for (size_t i = 0; i < dim; i++)
    {
        for (int hour = 0; hour < HOURS_COUNT; hour++)
        {
            Query3Row row;

            if (getQuery3Row(stats, i, hour, &row) == ERROR)
                return ERROR;

            sprintf(hourStr, "%d", row.hour);

            if (row.tips.hasData)
                sprintf(tipsStr, "%.2f", row.tips.average);
            else
                strcpy(tipsStr, "N/A");

            if (row.tolls.hasData)
                sprintf(tollsStr, "%.2f", row.tolls.average);
            else
                strcpy(tollsStr, "N/A");

            if (row.extra.hasData)
                sprintf(extraStr, "%.2f", row.extra.average);
            else
                strcpy(extraStr, "N/A");

            addHTMLRow(
                table,
                row.pickUpBorough,
                hourStr,
                tipsStr,
                tollsStr,
                extraStr
            );
        }
    }

    closeHTMLTable(table);

    return OK;
}