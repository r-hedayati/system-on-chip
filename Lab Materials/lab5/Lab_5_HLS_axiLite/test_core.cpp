#include <stdio.h>
#include <math.h>
#include "test_core.h"

unsigned int float_to_u32(float val)
{
	unsigned int result;
	union float_bytes {
		float v;
		unsigned char bytes[4];
	} data;
	data.v = val;
	for (int i = 0; i < 4; i++)
		printf("Byte %d: %.2x\n", i, data.bytes[i]);

	result = (data.bytes[3] << 24) + (data.bytes[2] << 16) + (data.bytes[1] << 8) + (data.bytes[0]);
	return result;
}

int main()
{
	printf("Testing gravity for mass m1=10 m2=20\n");
	float errorAcc = 0;
	for (int idx = 0; idx < 10; idx++)
	{
		// Call top function
		float force = gravity(10,20,idx);

		// Calculate difference between results and reference
		float errorCalc = fabsf(force - goldRef[idx]);
		errorAcc += errorCalc;

		// Don't put a printf with the String "Error", because vivado HLS will think that an error occured
		printf("%d) Force: %f Ref:%f Diff: %f\n",(idx+1),force,goldRef[idx],errorCalc);

		// Abort if erro is bigger than 1
		if (errorCalc > 1)
		{
			printf("Error to big abort\n");

			// Xilinx recomends error return to be between 1..255
			return 1;
		}
	}
	printf("No errors occured average error: %f\n",errorAcc/10.0f);

	// Show how the float value of 1 is represented in memory
	float_to_u32(1);
	return 0;
}
