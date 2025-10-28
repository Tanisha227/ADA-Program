#include<stdio.h>
#include<stdlib.h>
#include<time.h>
//.clock()--->returns the CPU time your program has used, measured in clock ticks(not seconds)
// > CLOCKS_PER_SEC--? teels us how many ticks corresponding to one second, so you can convert the value from clock()
void merge(int arr[], int left, int mid, int right){
    int i,j,k;
    int n1= mid-left+1;
    int n2= right-mid;
    int *L = (int*)malloc(n1*sizeof(int));
    int *R=(int*)malloc(n2*sizeof(int));
    for(i=0;i<n1;i++){
        L[i]=arr[left+1];
    }
    for(j=0;j<n2;j++){
        R[j]=arr[mid+1+j];
    }
    while(i<n1 && j<n2){
        if(L[i]<=R[j]){
            arr[k]=L[i];
            i++;
        }
        else{
            arr[k]=R[j];
            j++;
            k++;
        }
        free(L);
        free(R);
    }
}
void mergeSort(int arr[],int left, int right){
    if(left<right){
        int mid=left+(right-left)/2;
        mergeSort(arr,left,mid);
        mergeSort(arr,mid+1,right);
        merge(arr,left,mid,right);
    }
}
// function to generate random numebers
void generateRandomArray(int arr[],int n){
    for(int i=0;i<n;i++)
    arr[i]=rand()%100000;// Generate random integers
}

int main(){
    int n;
    printf("Enter the numners of elements: ");
    scanf("%d",&n);
    if(n<=5000){
        printf("Please enter a value greater than 5000\n");
        return 1;
    }
    int *arr=(int *)malloc(n*sizeof(int));
    if(arr==NULL){
        printf("Memory allocation failed\n");
        return 1;// exit if memory allocation fails
    }
    generateRandomArray(arr, n);
    clock_t start= clock();
    for(int i=0;i<1000;i++){
        mergeSort(arr,0,n-1);
    }
    clock_t end=clock();
    double time_taken=((double)(end-start))/CLOCKS_PER_SEC/1000.0;
    printf("Time taken to sort %d elements: %f seconds \n",n,time_taken);
    free(arr);
    return 0;
}


//      [24,34,48,44,45,69]
//         /           \
//  [24,34,48]       [44,45,69]
//     /    \           /   \
// [24,34]  [48]   [44,45]  [69]
//    / \             / \
// [24] [34]        [44] [45]

// left=0
// mid=