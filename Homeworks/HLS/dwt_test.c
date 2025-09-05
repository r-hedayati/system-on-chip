// Copyright (C) 2008 AutoESL Design Techonologies, Inc.
// All rights reserved.

#include <stdio.h>
#include "dwt.h"


// ********************************************************
int main() {
	dwt_data image[INPUT];
	dwt_data LL[OUTPUT],LH[OUTPUT],HL[OUTPUT],HH[OUTPUT];
	int i;
	FILE *fp;


	//Read Image
	printf("Reading Image\n");

	fp=fopen("SOC_image2.dat","r");
	for (i=0; i<INPUT; i++){
		int tmp;
		fscanf(fp, "%d", &tmp);
		image[i] = tmp;
	}
	fclose(fp);

	printf("DONE!\n");

	//Run DWT Module
	printf("Running DWT Module\n");
	dwt(image, LL,LH,HL,HH);
	printf("DONE!\n");

	//Write LL, LH, HL, HH
	printf("Writing LL\n");
	fp=fopen("LL.dat","w");
	for (i=0; i<OUTPUT; i++){
		fprintf(fp, "%d\n", LL[i]);
	}
	fclose(fp);
	printf("DONE!\n");


	printf("Writing LH\n");
	fp=fopen("LH.dat","w");
	for (i=0; i<OUTPUT; i++){
		fprintf(fp, "%d\n", LH[i]);
	}
	fclose(fp);
	printf("DONE!\n");


	printf("Writing HL\n");
	fp=fopen("HL.dat","w");
	for (i=0; i<OUTPUT; i++){
		fprintf(fp, "%d\n", HL[i]);
	}
	fclose(fp);
	printf("DONE!\n");


	printf("Writing HH\n");
	fp=fopen("HH.dat","w");
	for (i=0; i<OUTPUT; i++){
		fprintf(fp, "%d\n", HH[i]);
	}
	fclose(fp);
	printf("DONE!\n");

	return 0;
}
