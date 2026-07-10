#include <stdio.h>
#include "htmlTable.h"
#include "query1.h"
#include "common.h"

#define DIGITS 10

int exportQuery1(TQuery1 q1, char *fileName)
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

    for (size_t i = 0; i < q1->puDim; i++)
    {
        for (size_t j = 0; j < q1->puVec[i].doDim; j++)
        {
            sprintf(tripsStr, "%zu", q1->puVec[i].doVec[j].trips);

            addHTMLRow(
                table,
                q1->puVec[i].puName,
                q1->puVec[i].doVec[j].doName,
                tripsStr
            );
        }
    }

    closeHTMLTable(table);

    return OK;
}