#ifndef __DWT_H__
#define __DWT_H__

#include <ap_cint.h>
typedef uint8 dwt_data;

#define ROW 200
#define COLUMN 200

#define INPUT  COLUMN*ROW /* [200x200 1] Array */
#define OUTPUT (COLUMN/2)*(ROW/2) /* [100x100 1] Array */

void dwt(dwt_data input[INPUT], dwt_data LL[OUTPUT], dwt_data LH[OUTPUT], dwt_data HL[OUTPUT], dwt_data HH[OUTPUT]);
#endif // __DWT_H__ not defined
