// #include <stdio.h>
// #include <stdlib.h>

// #include "zonesADT.h"
// #include "statsADT.h"
// #include "common.h"

// int writeQuery1(statsADT stats, char * fileName)
// {
//     FILE* file=fopen(fileName,"w");
//     if (file == NULL)
//     {
//         return ERROR; // error al escribir el file
//     }

//     fputs("pickUpZone;dropOffZone;totalTrips\n",file); //el nombre de las columnas

//     for (size_t i = 0; i < q1->puDim; i++)
//     {
//         for (size_t j = 0; j < q1->puVec[i].doDim; j++)
//         {
//             fprintf(file, "%s;%s;%zu\n", q1->puVec[i].puName, q1->puVec[i].doVec[j].doName, q1->puVec[i].doVec[j].trips);
//         }
//     }
//     fclose(file);
//     return OK;
// }

// int writeQuery2(statsADT stats, char * fileName)  //de vuelta, es casi un calco de la de la de visualiza
// {
//     FILE* file = fopen(fileName,"w");
//     if (file == NULL)
//     {
//         return ERROR;
//     }
//     fputs("pickUpZone;dropOffZone;longestTripDate;longestTripMiles\n",file);  //los encabezados
//     for (int i = 0; i < q2->longTripDim; i++)
//     {
//         longTrip* temp = &(q2->longTripVec[i]);
//         fprintf(file, "%s;%s;%02d/%02d/%04d %02d:%02d:%02d;%.2f\n", temp->pickUpZone, temp->data.dropOffZone, temp->data.day, temp->data.month, temp->data.year, temp->data.hour, temp->data.minute, temp->data.second, floor(temp->maxMiles * 100) / 100);
//     }

//     fclose(file);

//     return OK;
// }

// int writeQuery3(statsADT stats, char * fileName)
// {
//     FILE* file = fopen(fileName,"w");
//     if (file == NULL)
//     {
//         return ERROR;
//     }
//     fputs("pickUpBorough;pickUpHour;avgTotalWithTips;avgTotalWithTolls;avgTotalWithExtraCharges\n",file);  //el encabezado

//     for (size_t i = 0; i < q3->boroughDim; i++)  //copiado del visualizador
//     {   //para iterar por la principal,  

//         for (size_t j=0; j < CANT_HOURS; j++)  //una por cada hora
//         {
//             HourStats* temp = &( q3->boroughVec[i].hours[j]);  //la dirección de memoria de la celda actual a inspeccionar
//             if (temp->tips.totalTrips != 0 || temp->tolls.totalTrips != 0 || temp->extra.totalTrips != 0)   //no está vacío así que hay que escribir aunque sea un campo
//             {  //me rompia la cabeza con como hacerlo limpio (dado que uno es %d y el otro %s) pero me acordé que printf (y fprintf) solo graban 
//                //el final de linea cuando yo lo digo asó que puedo correr tres condicionales y recién al final poner el salto de linea
//                fprintf(file, "%s;%d;", q3->boroughVec[i].boroughName, j);
//                (temp->tips.totalTrips) ? (fprintf(file, "%.2f;", floor(100 * temp->tips.totalSum / temp->tips.totalTrips) / 100)) : (fprintf(file, "N/A;"));  //hay propina
//                (temp->tolls.totalTrips) ? (fprintf(file, "%.2f;", floor(100 * temp->tolls.totalSum / temp->tolls.totalTrips) / 100)) : (fprintf(file, "N/A;"));  //hay aduana 
//                (temp->extra.totalTrips) ? (fprintf(file, "%.2f\n", floor(100 * temp->extra.totalSum / temp->extra.totalTrips) / 100)) : (fprintf(file, "N/A\n"));  //hay extra y el espacio final
//             }
//             //else, hay que saltear la linea
//         }
//     }
//     fclose(file);
//     return OK;
// }