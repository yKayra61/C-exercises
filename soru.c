#include <stdio.h>
#include <stdlib.h>

int enbuyuk(int** dizi, int boyut);
int main(){
	int **dizi;
	int n;
	int maxindex = 0;
	
	maxindex = enbuyuk(dizi,n);
	
	printf("%d",maxindex);
	
	return 0;
}

int enbuyuk(int** dizi, int boyut){
		int i;
		int maxtoplam = 0;
		int maxindex = 0;
		int n;
		scanf("%d", &boyut);
		dizi = (int**)malloc(sizeof(int*) * boyut);
		for(i=0;i<boyut;i++){
			
			*(dizi+i) = (int*)malloc(sizeof(int)*2);
			
		}
		
		for(i=0;i<boyut;i++){
			int r, s;
			int toplam = 0;
			
			scanf("%d %d", (*(dizi+i)),(*(dizi+i)+1) );
			r = *(*(dizi+i));
			s = *(*(dizi+i)+1);
			toplam = r*r + s*s;
			
			if(toplam>maxtoplam){
				maxtoplam = toplam;
				
				maxindex = i+1;
			}
			
			
		}
		for(i=0;i<boyut;i++){
			free(*(dizi+i));
		}
		free(dizi);
		return maxindex;
	}


