
#include "dwt.h"
#include <stdio.h>
#include <ap_cint.h>


void dwt_2d(dwt_data in_block[ROW][COLUMN],
    dwt_data LL_block[ROW/2][COLUMN/2], dwt_data LH_block[ROW/2][COLUMN/2],
	dwt_data HL_block[ROW/2][COLUMN/2], dwt_data HH_block[ROW/2][COLUMN/2])
{
				/// Counter Variables ///
	uint8 i,j;

				/// LEVEL 1 VARIABLES //////
	uint8 l1_row[COLUMN];
	uint8 H[ROW][COLUMN/2];
	uint8 L[ROW][COLUMN/2];
	uint8 HH[ROW/2][COLUMN/2];
	uint8 HL[ROW/2][COLUMN/2];
	uint8 LH[ROW/2][COLUMN/2];
	uint8 LL[ROW/2][COLUMN/2];

	
							/// 2D Discrete Wavelet Transform Level One ///
	

	Row_Filtering_Outer_Loop_1:
	for(i = 0; i < ROW; i++) {
		

		Get_Row_1:
		for(j = 0;j < COLUMN; j++)
		{
			l1_row[j] = (uint8)in_block[i][j];
		}
		

		Row_Filtering_Inner_Loop_1:
		for(j = 0;j < COLUMN; j=j+2) {
			int32 Htmp,Ltmp;
			if (j==0) {
				Htmp = l1_row[j+1] - (l1_row[j] + l1_row[j+2])/2;
				Ltmp = l1_row[j] - (l1_row[j+1] + l1_row[j+1] + 2)/4;
			}
			else if (j==COLUMN-2) {
				Htmp = l1_row[j+1] - (l1_row[j] + l1_row[j])/2;
				Ltmp = l1_row[j] - (l1_row[j-1] + l1_row[j+1] + 2)/4;
			}
			else {
				Htmp = l1_row[j+1] - (l1_row[j] + l1_row[j+2])/2;
				Ltmp = l1_row[j] - (l1_row[j-1] + l1_row[j+1] + 2)/4;
			}
			
			if (Htmp > 255) Htmp = 255;
			else if (Htmp <0) Htmp = 0;
			
			if (Ltmp > 255) Ltmp = 255;
			else if (Ltmp <0) Ltmp = 0;
			
			H[i][j/2] = (uint8)Htmp;
			L[i][j/2] = (uint8)Ltmp;
		}
	}
	
	

	Column_Filtering_Outter_Loop_1:
	for(j = 0;j < COLUMN/2; j++) {
		Column_Filtering_Inner_Loop_1:
		for(i = 0; i < ROW; i=i+2) {
			int32 HHtmp,LLtmp,HLtmp,LHtmp;
			if (j==0) {
				HHtmp = H[i+1][j] - (H[i][j] + H[i+2][j])/2;
				HLtmp = H[i][j] - (H[i+1][j] + H[i+1][j] + 2)/4;
				LHtmp = L[i+1][j] - (L[i][j] + L[i+2][j])/2;
				LLtmp = L[i][j] - (L[i+1][j] + L[i+1][j] + 2)/4;  
			}
			else if (j==ROW-2) {
				HHtmp = H[i+1][j] - (H[i][j] + H[i][j])/2;
				HLtmp = H[i][j] - (H[i-1][j] + H[i+1][j] + 2)/4;
				LHtmp = L[i+1][j] - (L[i][j] + L[i][j])/2;
				LLtmp = L[i][j] - (L[i-1][j] + L[i+1][j] + 2)/4;  				
			}
			else {
				HHtmp = H[i+1][j] - (H[i][j] + H[i+2][j])/2;
				HLtmp = H[i][j] - (H[i-1][j] + H[i+1][j] + 2)/4;
				LHtmp = L[i+1][j] - (L[i][j] + L[i+2][j])/2;
				LLtmp = L[i][j] - (L[i-1][j] + L[i+1][j] + 2)/4;  					
			}
			
			if (HHtmp > 255) HHtmp = 255;
			else if (HHtmp <0) HHtmp = 0;
			
			if (HLtmp > 255) HLtmp = 255;
			else if (HLtmp <0) HLtmp = 0;
			
			if (LHtmp > 255) LHtmp = 255;
			else if (LHtmp <0) LHtmp = 0;
			
			if (LLtmp > 255) LLtmp = 255;
			else if (LLtmp <0) LLtmp = 0;
			
			HH[i/2][j] = (uint8)HHtmp;
			HL[i/2][j] = (uint8)HLtmp;
			LH[i/2][j] = (uint8)LHtmp;
			LL[i/2][j] = (uint8)LLtmp;			
		}
	}
	
	
								/// DWT Write LL, LH, HL, HH ///
	Write_Outer_Loop:
	for(i = 0; i < ROW/2; i++) {
		dwt_2d_label0:for(j = 0;j < COLUMN/2; j++) {
			LL_block[i][j] = LL[i][j];
			LH_block[i][j] = LH[i][j];
			HL_block[i][j] = HL[i][j];
			HH_block[i][j] = HH[i][j];
		}
	}
}




void read_data(dwt_data input[INPUT], dwt_data buf[ROW][COLUMN])
{
	uint8 i,j;

	RD_Loop_Row:
	for (i = 0; i < ROW; i++) {
		RD_Loop_Col:
		for (j = 0; j < COLUMN; j++)
			buf[i][j] = input[i * COLUMN + j];
	}
}

void write_data(dwt_data buf[ROW/2][COLUMN/2], dwt_data output[OUTPUT])
{
	uint8 i,j;

	WR_Loop_Row:
	for (i = 0; i < ROW/2; i++) {
		WR_Loop_Col:
		for (j = 0; j < COLUMN/2; j++)
			output[i * COLUMN/2 + j] = buf[i][j];
	}
}

void dwt(dwt_data input[INPUT], dwt_data LL[OUTPUT], dwt_data LH[OUTPUT], dwt_data HL[OUTPUT], dwt_data HH[OUTPUT])
{

	dwt_data buf_2d_in[ROW][COLUMN];

	dwt_data buf_2d_LL[ROW/2][COLUMN/2];
	dwt_data buf_2d_LH[ROW/2][COLUMN/2];
	dwt_data buf_2d_HL[ROW/2][COLUMN/2];
	dwt_data buf_2d_HH[ROW/2][COLUMN/2];


	read_data(input, buf_2d_in);

	dwt_2d(buf_2d_in, buf_2d_LL, buf_2d_LH, buf_2d_HL, buf_2d_HH);


	write_data(buf_2d_LL, LL);
	write_data(buf_2d_LH, LH);
	write_data(buf_2d_HL, HL);
	write_data(buf_2d_HH, HH);
}

