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

int exportQuery2(Query2Row *q2, char *fileName)
{
    if (q2 == NULL || fileName == NULL)
        return ERROR;

    htmlTable table = newTable(
        fileName,
        4,
        "pickUpZone",
        "dropOffZone",
        "longestTripDate",
        "longestTripMiles"
    );

    if (table == NULL)
        return ERROR;

    char milesStr[DIGITS];

    size_t dim = getLongestTripsCount(q2);

    for (size_t i = 0; i < dim; i++)
    {
        Query2Row row = getQuery2Row(q2, i);

        sprintf(milesStr, "%.2f", row.miles);

        addHTMLRow(
            table,
            row.pickUpZone,
            row.dropOffZone,
            row.date,
            milesStr
        );
    }

    closeHTMLTable(table);

    return OK;
}

int exportQuery3(Query3Row *q3, char *fileName)
{
    if (q3 == NULL || fileName == NULL)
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

    char hourStr[HOUR_LENGTH];
    char tipsStr[DIGITS];
    char tollsStr[DIGITS];
    char extraStr[DIGITS];

    size_t dim = getBoroughCount(q3);

    for (size_t i = 0; i < dim; i++)
    {
        Query3Row row = getQuery3Row(q3, i);

        sprintf(hourStr, "%d", row.hour);

        if (row.avgWithTips >= 0)
            sprintf(tipsStr, "%.2f", row.avgWithTips);
        else
            strcpy(tipsStr, "N/A");

        if (row.avgWithTolls >= 0)
            sprintf(tollsStr, "%.2f", row.avgWithTolls);
        else
            strcpy(tollsStr, "N/A");

        if (row.avgWithExtra >= 0)
            sprintf(extraStr, "%.2f", row.avgWithExtra);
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

    closeHTMLTable(table);

    return OK;
}