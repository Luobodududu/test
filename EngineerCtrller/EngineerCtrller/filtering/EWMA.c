#include "EWMA.h"




void ewma_init(EWMA *ewma, double alpha) 
{
    ewma->alpha = alpha;
    ewma->current_ewma = 0.0;
    ewma->initialized = 0;
}


double ewma_update(EWMA *ewma, double new_value)
 {

    if (!ewma->initialized) 
    {
        ewma->current_ewma = new_value;
        ewma->initialized = 1;
        return new_value;
    }
    ewma->current_ewma = ewma->alpha * new_value + (1.0 - ewma->alpha) * ewma->current_ewma;
    return ewma->current_ewma;
}


void ewma_reset(EWMA *ewma) 
{
    ewma->current_ewma = 0.0;
    ewma->initialized = 0;
}
