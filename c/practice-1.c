#include <stdio.h>

int main(){
int matrix[5][5];
int transpose[5][5];
int i,j;


for(i=0;i<5;i++){
    printf("Enter the elements of now %d: ", i+1);
    for(j=0;j<5;j++){
        scanf( "%d", &matrix[i][j]);
    }
}

for(i=0;i<5;i++){
    for(j=0;j<5;j++){
        transpose[j][i]= matrix[i][j];
    }
}

printf("\n Original array: \n");
for(i=0;i<5;i++){
    for(j=0;j<5;j++){
        printf("%d ", matrix[i][j]);
    }
    printf("\n");
}


printf("\nTransposed array: \n");
for(i=0;i<5; i++){
    for(j=0 ;j < 5;j++){
        printf(" %d ", transpose[i][j]);
    }
    printf("\n");
}
return 0;

}
