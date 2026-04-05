#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){
	int n,tmp;
	int i,j;
	scanf("%d", &n);
	
	srand(time(NULL));
	
	
	int** dizi2;
	dizi2=(int**) calloc(sizeof(int*),n);
	for(i=0;i<n;i++){
		*(dizi2+i)=malloc(sizeof(int)*n);
	}
	
	for(i=0;i<n;i++){
		for(j=0;j<n;j++){
			*(*(dizi2+i)+j) = rand() % 10;
		}
		
		
	}
	
	for(i=0;i<n;i++){
		printf("\n");
		for(j=0;j<n;j++){
			printf("%d ",*(*(dizi2+i)+j));
		}	
	}
	
	printf("\n");
	
	for(i=0;i<n;i++){
		for(j=i+1;j<n;j++){
			tmp = *(*(dizi2+i)+j);
			*(*(dizi2+i)+j) = *(*(dizi2+j)+i);
			*(*(dizi2+j)+i) = tmp;
		}
	}
	
	for(i=0;i<n;i++){
		printf("\n");
		for(j=0;j<n;j++){
			printf("%d ",*(*(dizi2+i)+j));
		}	
	}
	
	
	

	
	return 0;
}
