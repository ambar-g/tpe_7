typedef struct {

    /* fecha */

    int day;
    int month;
    int year;

    /* hora */

    int hour;
    int minute;
    int second;

    int duration;

    double miles;

    int pickup;

    int dropoff;

    char * payment;

    int hasTips;

    int hasTolls;

    int hasExtra;

    double fare;

    double total;

} Trip;