#include <stdio.h>
int main()
{
    int i, j,k, rowsa, columna, rowsb, columnb;
    // rows and column for matrix a
    printf("Enter the rows of a: ");
    scanf("%d", &rowsa);
    printf("Enter the column of a: ");
    scanf("%d", &columna);
    // rows and column focr matrix b
    printf("Enter the rows of b: ");
    scanf("%d", &rowsb);
    printf("Enter the column of b: ");
    scanf("%d", &columnb);
    int a[rowsa][columna], b[rowsa][columnb], result[rowsa][columnb],sum;
    if (columna == rowsb)
    {
        // matrix a
        for (i = 0; i < rowsa; i++)
        {
            for (j = 0; j < columna; j++)
            {
                printf("a[%d][%d]:", i, j);
                scanf("%d", &a[i][j]);
            }
        }
        printf("matrix b\n");
        // matrix b
        for (i = 0; i < rowsb; i++)
        {
            for (j = 0; j < columnb; j++)
            {
                printf("b[%d][%d]:", i, j);
                scanf("%d", &b[i][j]);
            }
        }
        // matrix after multiplication
        for(i=0;i<rowsa;i++){
            for(j=0;j<columnb;j++){
                int sum=0;
               for(k=0;k<columna;k++){
                   sum+=a[i][k]*b[k][j];
                   
               }
               result[i][j]=sum;
               
            }
        
        
        }
    }
    for(i=0;i<rowsa;i++){
        for(j=0;j<columnb;j++){
           // print matrix
           printf("%d\t",result[i][j]);
           }
           printf("\n");
        }
    return 0;
}