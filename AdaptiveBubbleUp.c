
/****************************************************************************************************
* Copyright(c) 2025 Shenzhen AnniuSmart Innovation CO., LTD. All right reserved. * History Information
| Author	| 	 Date	   |   Version	|				Description						|
|-----------|--------------|------------|-----------------------------------------------|
| bin.chen  | 2025/10/16   |	V1.0	|				AdaptiveBubbleUp				|
|-----------|--------------|------------|-----------------------------------------------|
****************************************************************************************************/
#include <stdio.h>											//冒泡排序
#include <stdlib.h>
#include <string.h> 

#pragma warning(once: C4013 C4083 C4047 C4024 C4715)
#define DataSize(arr) (sizeof(arr)/sizeof(arr[0]))

#define DEFINE_CMP_FUNC(TypeName, Type)							\
		int Compave_##TypeName(const void* A, const void* B)    \
		{														\
	    	Type ValueA = *(const Type*)A;						\
		    Type ValueB = *(const Type*)B;						\
			/*return (ValueA > ValueB) - (ValueA < ValueB);*/	\
			if(ValueA < ValueB) return 0;						\
			if(ValueA > ValueB) return 1;						\
		}//##表示类型拼接


void BubbleSort(void* Base, int Size, size_t TempSize,int (*Compave)(const void*, const void*))
{
	int i = 0, j = 0;
	void* Temp1 = NULL;
	void* Temp2 = NULL;
	char* Temp = (char*)malloc(TempSize);
	char* Arr = (char*)Base;

	if(!Temp)							//没开辟成功
	{
		printf("Fale to output\n");
		return;
	}

	for(i=0; i< (Size-1) ;i++)
	{
		for(j=0; j < (Size -i-1);j++)
		{
			Temp1 = Arr + j*TempSize;
			Temp2 = Arr + (j+1)*TempSize;

			if(Compave(Temp1,Temp2) > 0)
			{
				memcpy(Temp,  Temp1, TempSize);
                memcpy(Temp1, Temp2, TempSize);
                memcpy(Temp2, Temp,	 TempSize);			
			}
		}
	}

	free(Temp);
}

/*----------------------------------test----------------------------------*/
DEFINE_CMP_FUNC(Char,char)						//传入char类型数据
DEFINE_CMP_FUNC(Int,int)						//传入int类型数据
DEFINE_CMP_FUNC(Uint8, unsigned char)			//传入十六进制数据
DEFINE_CMP_FUNC(Float, float)					//传入浮点类型数据
DEFINE_CMP_FUNC(Double, double)					//传入双精度类型数据

int main(void)
{
	int Arr1[] = {1,3,4,5,2,7,6};
	char Arr2[] = {'A','D','B','C','H','G'};
	unsigned char Arr3[] = {0x01, 0x21, 0x15, 0x0A, 0x2F, 0x11};
	float Arr4[] = {3.14f, 1.41f, 2.71f, 0.57f, 9.81f};
	double Arr5[] = {3.14345, 2.7182452, 1.42421, 0.575431, 9.810242};

	int Size1 = 0,Size2 = 0,Size3 = 0, Size4 = 0, Size5 = 0;
	int i = 0, j = 0, k = 0, l = 0, m = 0;

	Size1 = DataSize(Arr1);
	Size2 = DataSize(Arr2);
	Size3 = DataSize(Arr3);
	Size4 = DataSize(Arr4);
	Size5 = DataSize(Arr5);

	BubbleSort(Arr1,Size1,sizeof(int),Compave_Int);
	BubbleSort(Arr2,Size2,sizeof(char),Compave_Char);
	BubbleSort(Arr3,Size3,sizeof(unsigned char),Compave_Uint8);
	BubbleSort(Arr4,Size4,sizeof(float),Compave_Float);
	BubbleSort(Arr5,Size5,sizeof(double),Compave_Double);

	for(i=0; i<Size1; i++)
	{
		printf("%d ",Arr1[i]);
	}
	
	printf("\n");

	for(j=0; j<Size2; j++)
	{
		printf("%c ",Arr2[j]);
	}

	printf("\n");

	for(k=0; k<Size3; k++)
	{
		printf("0x%02X ",Arr3[k]);
	}

	printf("\n");

	for(l=0; l<Size4; l++)
	{
		printf("%.2f ",Arr4[l]);
	}

	printf("\n");

	for(m=0; m<Size5; m++)
	{
		printf("%.10f ",Arr5[m]);
	}

	printf("\n");

	return 0;
}

/*----------------------------------test----------------------------------*/