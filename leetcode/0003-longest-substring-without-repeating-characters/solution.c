int lengthOfLongestSubstring(char* s) {
    int last_pos[256];
    int i,len,right,left,max,cur;
    len=strlen(s);
    left=0;max=0;
    for(i=0;i<256;i++){
        last_pos[i]=-1;
    }
    for(right=0;right<len;right++){
        unsigned char c=(unsigned char) s[right];
        if(last_pos[c]>=left){
            left=last_pos[c]+1;
        }
        last_pos[c]=right;
        cur=right-left+1;
        if(cur>max){
            max=cur;
        }
    }
    return max;
}
