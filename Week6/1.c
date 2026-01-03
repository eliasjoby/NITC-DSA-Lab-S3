#include<stdio.h>
#include<stdlib.h>  

void heapify(int*arr,int i,int size){
    int maxi=i;
    int l=2*i+1,r=2*i+2;
    if(l<size && arr[l]>arr[maxi])maxi=l;
    if(r<size && arr[r]>arr[maxi])maxi=r;

    if(maxi!=i){
        int temp=arr[maxi];arr[maxi]=arr[i];arr[i]=temp;
        heapify(arr,maxi,size);
    }
}

void HS(int*arr,int n){
    for(int i=(n/2)-1;i>=0;i--)heapify(arr,i,n);

    for(int i=n-1;i>0;i--){
        int temp=arr[0];arr[0]=arr[i];arr[i]=temp;
        heapify(arr,0,i);
    }
}

void InsertKey(int *arr,int *size,int val){
    arr[(*size)]=val;
    int i=(*size);
    (*size)++;
    while(i>0 && arr[(i-1)/2]<arr[i]){
        int temp=arr[(i-1)/2];arr[(i-1)/2]=arr[i];arr[i]=temp;
        i=(i-1)/2;
    }
}

void FindMax(int*arr,int size){
    if(size==0){
        printf("-1\n");
    }
    else{
        printf("%d\n",arr[0]);
    }
}

void ExtractMax(int*arr,int *size){
    if((*size)==0){
        printf("-1\n");
    }
    else{
        printf("%d\n",arr[0]);
        arr[0]=-10000;

        heapify(arr,0,*size);
        (*size)--;

        for(int i=0;i<(*size);i++){
            printf("%d ",arr[i]);
        }
        printf("\n");
    }
}

void KthLargest(int*arr,int*size,int k){
    if(k>(*size)){
        printf("-1\n");
        return;
    }
    int arr2[*size];
    for(int i=0;i<(*size);i++){
        arr2[i]=arr[i];
    }
    HS(arr2,*size);
    printf("%d\n",arr2[(*size)-k]);
}

void DeleteKey(int**arr,int*size,int val){
    int idx=-1;
    for(int i=0;i<(*size);i++){
        if((*arr)[i]==val){
            idx=i;
            break;
        }
    }

    if(idx==-1){
        printf("-1\n");return;
    }

    int newArr[(*size)-1];
    int j=0;
    for(int i=0;i<*size;i++){
        if(i==idx)continue;
        newArr[j++]=(*arr)[i];
    }
    (*size)=j;
    *arr=newArr;

    if((*size)==0){
        printf("0\n");
    }
    else{
        for(int i=0;i<(*size);i++){
            printf("%d ",(*arr)[i]);
        }
        printf("\n");
    }
}

void ReplaceKey(int*arr,int*size,int oldval,int newval){
    int idx=-1;
    for(int i=0;i<*size;i++){
        if(arr[i]==oldval){
            idx=i;break;
        }
    }
    if(idx==-1){
        int absval=newval-oldval;
        if(absval<0){
            absval*=-1;
        }
        printf("%d\n",absval);
        return;
    }
    arr[idx]=newval;
    int i=idx;
    if(newval>oldval){
        while(i>0 && arr[(i-1)/2]<arr[i]){
            int temp=arr[(i-1)/2];arr[(i-1)/2]=arr[i];arr[i]=temp;
            i=(i-1)/2;
        }
    }
    else{
        heapify(arr,i,*size);
    }
    for(int i=0;i<*size;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
}

int main(){
    int *arr=(int*)malloc(1000*sizeof(int));
    int size=0;
    while(1){
        char cmd;scanf("%c",&cmd);
        if(cmd=='a'){
            int val;scanf("%d",&val);
            InsertKey(arr,&size,val);
        }
        else if(cmd=='b'){
            FindMax(arr,size);
        }
        else if(cmd=='c'){
            ExtractMax(arr,&size);
        }
        else if(cmd=='d'){
            int k;scanf("%d",&k);
            KthLargest(arr,&size,k);
        }
        else if(cmd=='e'){
            int x;scanf("%d",&x);
            DeleteKey(&arr,&size,x);
        }
        else if(cmd=='f'){
            int oldval,newval;scanf("%d %d",&oldval,&newval);
            ReplaceKey(arr,&size,oldval,newval);
        }
        else if(cmd=='g')break;
        getchar();
    }
}