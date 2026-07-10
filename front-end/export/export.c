#include <stdio.h>
#include "htmlTable.h"
#include "statsADT.h"
#include "common.h"

#define DIGITS 20
#define HOUR_LENGTH 3

int exportQuery1(Query1Row *q1, char *fileName)
{
    if (q1 == NULL || fileName == NULL)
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

    size_t pickUpCount = getPickUpCount(q1);

    for (size_t i = 0; i < pickUpCount; i++)
    {
        size_t dropOffCount = getDropOffCount(q1, i);

        for (size_t j = 0; j < dropOffCount; j++)
        {
            Query1Row row = getQuery1Row(q1, i, j);

            sprintf(tripsStr, "%zu", row.totalTrips);

            addHTMLRow(
                table,
                row.pickUpZone,
                row.dropOffZone,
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