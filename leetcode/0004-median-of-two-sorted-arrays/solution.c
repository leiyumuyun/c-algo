#include<limits.h>
double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size) {
    if(nums1Size>nums2Size){
        int *temp=nums1;nums1=nums2;nums2=temp;
        int tempsize=nums1Size;nums1Size=nums2Size;nums2Size=tempsize;
    }
    int i,j,left,right;
    int m=nums1Size,n=nums2Size;
    left=0,right=m;
    int k=(n+m+1)/2;
    while(left<=right){
        i=left+(right-left)/2;
        j=k-i;
        int L1=(i==0)?INT_MIN:nums1[i-1];
        int R1=(i==m)?INT_MAX:nums1[i];
        int L2=(j==0)?INT_MIN:nums2[j-1];
        int R2=(j==n)?INT_MAX:nums2[j];
        if(L1<=R2&&L2<=R1){
            int leftmax=(L1>L2)?L1:L2;
            int rightmin=(R1>R2)?R2:R1;
            if((m+n)%2==1){
                return leftmax;
            }else
             return (leftmax+rightmin)/2.0;
        }else if(L1>R2){
            right=i-1;
        }else{
            left=i+1;
        }
    }
    return 0.0;
}
